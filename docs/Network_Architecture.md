# R-Type Network Architecture Documentation

## Table of Contents
1. [Overview](#overview)
2. [Network Protocol](#network-protocol)
3. [Client-Server Communication](#client-server-communication)
4. [Packet Structure](#packet-structure)
5. [Serialization System](#serialization-system)
6. [Entity Synchronization](#entity-synchronization)
7. [Command Handling](#command-handling)
8. [Connection Lifecycle](#connection-lifecycle)
9. [Error Handling](#error-handling)

---

## Overview

The R-Type multiplayer networking system is built on a **UDP-based client-server architecture** with server authority. The network layer provides:

- **Asynchronous non-blocking I/O** via Boost.Asio
- **Binary packet serialization** for efficient bandwidth usage
- **Server-authoritative entity synchronization**
- **Automatic heartbeat monitoring** for connection health
- **Opcode-based command routing** for extensibility

### Key Characteristics

| Feature | Implementation |
|---------|----------------|
| Protocol | UDP (User Datagram Protocol) |
| Max Clients | 4 simultaneous connections |
| Packet Size | 2048 bytes buffer |
| Serialization | Binary (memcpy-based) |
| Byte Order | Network byte order |
| Threading | Thread-safe packet queue |
| Heartbeat | 20-second ping interval |

---

## Network Protocol

### UDP Socket Layer

The `Network` class provides a thin abstraction over Boost.Asio UDP sockets:

```
┌─────────────────────────────────────┐
│         Network Class               │
├─────────────────────────────────────┤
│ - io_context                        │
│ - udp::socket                       │
│ - packet_queue (thread-safe)       │
│ - receive_buffer[2048]              │
├─────────────────────────────────────┤
│ + send(data, ip, port)              │
│ + pollPackets() → non-blocking      │
│ + receive() → from queue            │
│ + bind(port)                        │
└─────────────────────────────────────┘
```

### Why UDP?

- **Low latency**: No connection handshake overhead
- **Real-time gameplay**: Prioritizes recent data over reliability
- **Simple packet loss handling**: Outdated position updates can be dropped
- **Scalability**: Reduced server-side connection state

### Reliability Mechanisms

Despite UDP's unreliability, the system ensures critical operations:

1. **Connection handshake**: CONNECT → ACCEPT/DENY confirmation
2. **Heartbeat monitoring**: 20-second ping/pong to detect disconnections
3. **Entity state broadcast**: Continuous WORLD_UPDATE packets ensure eventual consistency
4. **Input acknowledgment**: Server processes inputs and reflects in next world update

---

## Client-Server Communication

### Architecture Overview

```
┌──────────────┐                    ┌──────────────┐
│              │                    │              │
│   Client 1   │◄───────────────────┤              │
│              │                    │              │
└──────────────┘                    │              │
                                    │              │
┌──────────────┐                    │    Server    │
│              │                    │              │
│   Client 2   │◄───────────────────┤  (Authority) │
│              │                    │              │
└──────────────┘                    │              │
                                    │              │
┌──────────────┐                    │              │
│              │                    │              │
│   Client 3   │◄───────────────────┤              │
│              │                    │              │
└──────────────┘                    └──────────────┘

Legend:
─────► UDP Packets (bidirectional)
```

### Server Responsibilities

- **Connection Management**: Accept/deny connections, track up to 4 clients
- **Game Simulation**: Authoritative physics, collision detection, AI
- **Entity Lifecycle**: Spawn, update, destroy entities
- **State Broadcasting**: Send WORLD_UPDATE packets to all clients
- **Input Processing**: Receive player inputs, apply to controllable entities
- **Heartbeat Monitoring**: Ping clients, remove inactive connections

### Client Responsibilities

- **Connection Establishment**: Send CONNECT packets, handle ACCEPT/DENY
- **Input Sending**: Transmit player inputs to server
- **State Reconciliation**: Apply WORLD_UPDATE packets to local world
- **Heartbeat Response**: Respond to server pings
- **Rendering**: Visualize synchronized entity states

---

## Packet Structure

### Base Packet Format

All packets follow this structure:

```
 0                   1                   2                   3
 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1 2 3 4 5 6 7 8 9 0 1
┌───────────────┬───────────────────────────────────────────────┐
│    Opcode     │          Payload (variable length)            │
│   (1 byte)    │                                               │
└───────────────┴───────────────────────────────────────────────┘
```

### Opcode Categories

| Range | Category | Opcodes |
|-------|----------|---------|
| `0x00-0x0F` | **Base Instructions** | PING, CONNECT, ACCEPT, DENY, DISCONNECT, KICK |
| `0x10-0x1F` | **Lobby Instructions** | JOIN_LOBBY, ACCEPT_LOBBY, DENY_LOBBY, LOBBY_STATE, READY, START_GAME |
| `0x20-0x2F` | **ECS Management** | ENTITY_DESTROY |
| `0x30-0x3F` | **Game Synchronization** | INPUT, WORLD_UPDATE, ENTITY_UPDATE |
| `0x40-0x4F` | **Game Control** | DEATH, WIN, LOSE |

### Critical Packet Structures

#### Connection Packets

```cpp
// Client → Server
connect_packet_t:
┌──────────┐
│ OPCODE   │ = 0x01 (CONNECT)
└──────────┘

// Server → Client
accept_packet_t:
┌──────────┬───────────┐
│ OPCODE   │ CLIENT_ID │
└──────────┴───────────┘
 1 byte      1 byte

deny_packet_t:
┌──────────┬──────────┐
│ OPCODE   │ REASON   │
└──────────┴──────────┘
 1 byte     1 byte
```

#### Game Synchronization Packets

```cpp
// Client → Server
input_packet_t:
┌──────────┬─────────┐
│ OPCODE   │  INPUT  │
└──────────┴─────────┘
 1 byte     2 bytes

// Server → Client
world_update_packet_t:
┌──────────┬───────────┬──────────────────────────────────┐
│ OPCODE   │ DATA_SIZE │  ENTITY_UPDATE_DATA (repeated)   │
└──────────┴───────────┴──────────────────────────────────┘
 1 byte     2 bytes      variable

entity_update_data_t (nested):
┌───────────┬────────────────┬──────────────────────────┐
│ ENTITY_ID │ ENTITY_DATA_SZ │  COMPONENT_DATA (repeat) │
└───────────┴────────────────┴──────────────────────────┘
  8 bytes     2 bytes          variable

component_data:
┌──────────────┬───────────┬────────────┐
│ COMPONENT_ID │ DATA_SIZE │    DATA    │
└──────────────┴───────────┴────────────┘
  1 byte         2 bytes     variable
```

### Packet Size Considerations

- **Maximum UDP payload**: 2048 bytes (buffer size)
- **Header overhead**: 1 byte (opcode) + 2-8 bytes (metadata)
- **World update optimization**: Batches multiple entities per packet
- **Fragmentation handling**: Large world updates split across multiple packets

---

## Serialization System

### Binary Serialization Strategy

The system uses **template-based binary serialization** for type safety and efficiency:

```cpp
template <typename T>
std::vector<uint8_t> serialize(const T &packet) {
    std::vector<uint8_t> buffer(sizeof(T));
    std::memcpy(buffer.data(), &packet, sizeof(T));
    return buffer;
}

template <typename T>
std::optional<T> deserialize(const std::vector<uint8_t> &buffer) {
    if (buffer.size() < sizeof(T))
        return std::nullopt;
    T packet;
    std::memcpy(&packet, buffer.data(), sizeof(T));
    return packet;
}
```

### Specialized Serialization Functions

#### Entity Update Serialization

```
serialize_entity_update_packet<T1, T2, ...>(entity_id, components...)
│
├─ Serialize entity ID (8 bytes)
├─ Serialize component 1 ID + data
├─ Serialize component 2 ID + data
└─ Return binary buffer
```

#### World Update Serialization

```
serialize_world_update_packet(entities_data)
│
├─ Write opcode: WORLD_UPDATE (0x31)
├─ Calculate total data size
├─ Write data size (2 bytes)
└─ For each entity:
   ├─ Write entity ID (8 bytes)
   ├─ Write entity data size (2 bytes)
   └─ Write component data (variable)
```

### Buffer Utilities

```cpp
// Append typed data to buffer
template <typename T>
void net_buffer_append(std::vector<uint8_t> &buffer, const T &data);

// Read typed data from buffer with bounds checking
template <typename T>
std::optional<T> net_buffer_read(const std::vector<uint8_t> &buffer,
                                  size_t &offset);

// Extract opcode from packet
uint8_t get_opcode(const std::vector<uint8_t> &buffer);
```

### Byte Order Handling

All multi-byte fields use **network byte order** (big-endian):

```cpp
// Conversion functions
uint16_t host_to_network_u16(uint16_t value);
uint16_t network_to_host_u16(uint16_t value);
```

---

## Entity Synchronization

### Server Authority Model

```
┌─────────────────────────────────────────────────────────────┐
│                    SERVER (Authority)                        │
│  ┌─────────────────────────────────────────────────────┐   │
│  │           ECS World (Authoritative State)           │   │
│  │  ┌────────┐  ┌────────┐  ┌────────┐  ┌────────┐   │   │
│  │  │Entity 1│  │Entity 2│  │Entity 3│  │Entity 4│   │   │
│  │  │Position│  │Position│  │Position│  │Position│   │   │
│  │  │Drawable│  │Drawable│  │Drawable│  │Drawable│   │   │
│  │  │Control │  │        │  │        │  │Control │   │   │
│  │  └────────┘  └────────┘  └────────┘  └────────┘   │   │
│  └─────────────────────────────────────────────────────┘   │
│                          │                                  │
│                          ▼                                  │
│                 sendUpdateEntities()                        │
│                          │                                  │
└──────────────────────────┼──────────────────────────────────┘
                           │
           ┌───────────────┼───────────────┐
           ▼               ▼               ▼
    WORLD_UPDATE    WORLD_UPDATE    WORLD_UPDATE
           │               │               │
           ▼               ▼               ▼
      ┌─────────┐     ┌─────────┐     ┌─────────┐
      │Client 1 │     │Client 2 │     │Client 3 │
      │ (Slave) │     │ (Slave) │     │ (Slave) │
      └─────────┘     └─────────┘     └─────────┘
```

### Synchronization Components

Network-synchronized components:

```cpp
enum ComponentID {
    POSITION = 0,      // float x, y
    DRAWABLE = 1,      // Color, uint16_t width, height
    CONTROLLABLE = 2   // Client assignment marker
}
```

### Entity Control Assignment

```
Client Connection Flow:
│
├─ 1. Client sends CONNECT packet
│
├─ 2. Server validates connection (< 4 clients)
│      │
│      ├─ Check: controllable_entities_queue not empty?
│      │    ├─ YES: Assign entity to client
│      │    └─ NO:  Send DENY (NO_MORE_ENTITY_CONTROLLABLE)
│
├─ 3. Server sends ACCEPT packet (client_id)
│
├─ 4. Server sends ENTITY_UPDATE with CONTROLLABLE component
│      Packet structure:
│      ┌──────────┬───────────┬──────────────┬───────────┬──────────┐
│      │  OPCODE  │ ENTITY_ID │ COMPONENT_ID │ DATA_SIZE │   DATA   │
│      │  0x30    │  (8 byte) │    0x02      │  (2 byte) │ (empty)  │
│      └──────────┴───────────┴──────────────┴───────────┴──────────┘
│
├─ 5. Client marks entity as locally controllable
│
└─ 6. Client can now send INPUT packets for this entity
```

### Entity Update Broadcasting

**Server Update Loop** (every frame):

```
sendUpdateEntities():
│
├─ Create entity_update_data list
│
├─ For each entity with POSITION + DRAWABLE:
│  ├─ Extract entity ID
│  ├─ Serialize POSITION component (ID=0, x, y)
│  ├─ Serialize DRAWABLE component (ID=1, color, width, height)
│  └─ Append to entity_update_data list
│
├─ Serialize WORLD_UPDATE packet
│
└─ Broadcast to all connected clients
```

**Client Reception**:

```
handleWorldUpdate(packet):
│
├─ Deserialize WORLD_UPDATE packet
│
├─ For each entity_update_data:
│  ├─ Get or create entity by ID
│  ├─ For each component_data:
│  │  ├─ Read component ID
│  │  ├─ Deserialize component data
│  │  └─ Update entity component
│  └─ Next component
│
└─ Render updated world
```

---

## Command Handling

### Opcode Routing

Both server and client use a **switch-case dispatcher**:

```cpp
void handleCommand(const std::vector<uint8_t> &data,
                   const std::string &ip,
                   uint16_t port) {
    uint8_t opcode = get_opcode(data);

    switch (opcode) {
        case PING:          handlePing(data, ip, port); break;
        case CONNECT:       handleConnect(data, ip, port); break;
        case DISCONNECT:    handleDisconnect(data, ip, port); break;
        case INPUT:         handleInput(data, ip, port); break;
        case WORLD_UPDATE:  handleWorldUpdate(data, ip, port); break;
        // ... more handlers
        default:
            // Unknown opcode, log warning
            break;
    }
}
```

### Server Command Handlers

#### handleConnect

```
handleConnect(data, ip, port):
│
├─ Check: clients.size() < MAX_CLIENTS (4)?
│  └─ NO: Send DENY (FULL)
│
├─ Check: controllable_entities_queue not empty?
│  └─ NO: Send DENY (NO_MORE_ENTITY_CONTROLLABLE)
│
├─ Assign new client_id
│
├─ Register client (ip, port, client_id)
│
├─ Pop entity from controllable_entities_queue
│
├─ Store client → entity mapping
│
├─ Send ACCEPT packet (client_id)
│
└─ Send ENTITY_UPDATE with CONTROLLABLE component
```

#### handleInput

```
handleInput(data, ip, port):
│
├─ Deserialize input_packet_t
│
├─ Find client by (ip, port)
│  └─ NOT FOUND: Ignore packet
│
├─ Get client's controllable entity
│
├─ Get entity's controllable component
│
├─ Append input to component's input queue
│
└─ Return (game logic processes inputs later)
```

### Client Command Handlers

#### handleAccept

```
handleAccept(data):
│
├─ Deserialize accept_packet_t
│
├─ Set connected = true
│
├─ Store assigned client_id
│
└─ Log success
```

#### handleWorldUpdate

```
handleWorldUpdate(data):
│
├─ Deserialize world_update_packet_t
│
├─ For each entity_update_data:
│  │
│  ├─ Extract entity_id
│  │
│  ├─ Find entity in local world
│  │  └─ NOT FOUND: Create new entity
│  │
│  ├─ For each component_data:
│  │  ├─ Extract component_id
│  │  ├─ Extract component data
│  │  ├─ Update entity component
│  │  └─ Next component
│  │
│  └─ Next entity
│
└─ World now synchronized with server
```

---

## Connection Lifecycle

### Complete Connection Flow

```
CLIENT                                SERVER
  │                                     │
  │─────── CONNECT packet ─────────────>│
  │                                     ├─ Validate connection
  │                                     ├─ Assign client_id
  │                                     ├─ Assign controllable entity
  │                                     │
  │<────── ACCEPT packet ───────────────│
  │        (client_id)                  │
  │                                     │
  │<─── ENTITY_UPDATE ─────────────────│
  │     (CONTROLLABLE component)        │
  │                                     │
  ├─ Mark entity as controllable        │
  │                                     │
  │                                     │
┌─┴──────── GAME LOOP ─────────────────┴─┐
│                                         │
│ ┌──── INPUT packet ──────────────────> │
│ │      (player input)                  │
│ │                                       │
│ │                          Process ────┤
│ │                          inputs      │
│ │                                       │
│ │<─── WORLD_UPDATE packet ────────────┐│
│ │     (all entity states)              ││
│ │                                       ││
│ └─ Update local world                  ││
│                                         ││
│ ┌──────────────────────────────────────┘│
│ │                                        │
│ │ Every 20 seconds:                     │
│ │                                        │
│ │<──── PING packet ──────────────────── │
│ │                                        │
│ └───── PING response ─────────────────> │
│                                   Update ┤
│                                   last   │
│                                   ping   │
│                                          │
└──────────────────────────────────────────┘
  │                                     │
  │─────── DISCONNECT packet ──────────>│
  │                                     ├─ Release entity
  │                                     ├─ Remove client
  │                                     │
  │                                     │
```

### Heartbeat Monitoring

**Server-side ping checker** (every frame):

```cpp
For each client:
│
├─ Calculate time_since_last_ping
│
├─ Check: time_since_last_ping > 20 seconds?
│  │
│  └─ YES:
│     ├─ Send KICK packet (INACTIVE)
│     ├─ Release controllable entity
│     └─ Remove client from registry
│
└─ NO: Continue
```

**Client auto-response**:

```cpp
handlePing(data):
│
└─ Send PING packet back to server
```

---

## Error Handling

### Disconnect Reasons

```cpp
enum Reason {
    UNSPECIFIED = 0,
    FULL = 1,                          // Server at max capacity (4 clients)
    CONNECTION_ERROR = 2,              // Network issues
    CHEATER = 3,                       // Anti-cheat detection
    SERVER_CLOSED = 4,                 // Server shutdown
    INACTIVE = 5,                      // No ping response (20s timeout)
    NO_MORE_ENTITY_CONTROLLABLE = 6    // No available player entities
}
```

### Packet Validation

#### Deserialization Safety

```cpp
std::optional<T> deserialize(const std::vector<uint8_t> &buffer) {
    if (buffer.size() < sizeof(T))
        return std::nullopt;  // Malformed packet
    // ... safe deserialization
}
```

#### Buffer Read Safety

```cpp
template <typename T>
std::optional<T> net_buffer_read(const std::vector<uint8_t> &buffer,
                                  size_t &offset) {
    if (offset + sizeof(T) > buffer.size())
        return std::nullopt;  // Out of bounds
    // ... safe read
}
```

### Connection Error Recovery

| Error | Client Behavior | Server Behavior |
|-------|----------------|-----------------|
| **Connection refused** | Show error message, return to menu | Send DENY packet with reason |
| **Inactive timeout** | Detect missing WORLD_UPDATE, reconnect | Send KICK (INACTIVE), remove client |
| **Malformed packet** | Log warning, ignore packet | Log warning, ignore packet |
| **Unknown opcode** | Log warning, ignore packet | Log warning, ignore packet |

---

## Performance Considerations

### Bandwidth Optimization

1. **Binary serialization**: Compact representation (vs JSON/XML)
2. **Component batching**: Multiple entities per WORLD_UPDATE packet
3. **Delta compression** *(future enhancement)*: Only send changed components
4. **Interest management** *(future enhancement)*: Only send visible entities

### Latency Mitigation

1. **Client-side prediction**: Immediately apply local inputs (not yet implemented)
2. **Lag compensation**: Server reconciles delayed inputs (not yet implemented)
3. **Interpolation**: Smooth entity movement between updates (not yet implemented)

### Current Limitations

- **No packet acknowledgment**: UDP packets may be lost without retransmission
- **No delta encoding**: Full entity state sent every update
- **No interest management**: All clients receive all entity updates
- **Fixed tick rate**: Updates sent every frame (variable rate)

---

## Future Enhancements

### Reliability Layer

- Implement selective reliability for critical packets (e.g., entity destruction)
- Add sequence numbers and acknowledgment mechanism
- Retransmit critical packets on timeout

### Advanced Synchronization

- **Client-side prediction**: Apply inputs locally before server confirmation
- **Server reconciliation**: Correct client state when prediction diverges
- **Entity interpolation**: Smooth movement between server updates

### Scalability

- **Interest management**: Partition world, only send nearby entities
- **Delta compression**: Only send changed components
- **Spatial hashing**: Efficiently query entities by region

### Security

- **Input validation**: Sanitize client inputs to prevent cheating
- **Rate limiting**: Prevent packet flooding attacks
- **Encryption**: Protect packet contents (TLS over UDP)

---

## Appendix: File Reference

| File Path | Purpose |
|-----------|---------|
| `engine/network/include/Network.hpp` | UDP socket abstraction |
| `engine/network/src/Network.cpp` | Socket implementation |
| `engine/network/include/Server.hpp` | Server connection management |
| `engine/network/src/Server.cpp` | Server implementation |
| `engine/network/src/Handle_commands_server.cpp` | Server opcode handlers |
| `engine/network/include/Client.hpp` | Client connection state |
| `engine/network/src/Client.cpp` | Client implementation |
| `engine/network/src/Handle_commands_client.cpp` | Client opcode handlers |
| `engine/network/include/Serialization.hpp` | Serialization functions |
| `engine/network/src/Serialization.cpp` | Serialization implementation |
| `engine/network/include/net_data_opcodes.hpp` | Opcode definitions |
| `engine/network/include/net_data_packets.hpp` | Packet structures |
| `engine/network/include/net_data_components.hpp` | Network component IDs |
| `engine/network/include/net_data_reasons.hpp` | Disconnect reasons |
| `engine/network/include/net_data_inputs.hpp` | Player input actions |

---

**Last Updated**: 2025-12-15
**Project**: R-Type Multiplayer Game Engine
**Authors**: Killian Quintin, Eloi Tisserand, Simeon Pétrou, Elias Pujol-Hering, Noé-Daniel Gebert
