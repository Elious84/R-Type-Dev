# Network protocol

## Protocol's structure

3 fields:

- `OpCode` (1x `uInt_8`):
  - Code of an instruction.
- `Data size` (1x `uInt_8`):
  - Number of bytes of the data field. This can be ignored for commands with a constant number of data elements.
- `Data` (1x `uInt_8`):
  - Specific data of the instruction.

## Instructions

Some of the instructions use the UDP protocol, some others use the TCP protocol.

### Base Instructions (0x00 -> 0x1F)

These codes handle connection establishment and maintenance.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x00** | `PING` | Server/Client | Used by the Server or Client to test the connection (the other must respond with PING). | | TCP |
| **0x01** | `CONNECT` | Client | Initial connection request to the server. | | TCP |
| **0x02** | `ACCEPT` | Server | Connection accepted. | `uInt8`: Client ID (1, 2, 3 or 4) | TCP |
| **0x03** | `DENY` | Server | Connection refused. | `uInt8`: Reason (ex: 1 = Full, ...) | TCP |

---

### Lobby Instructions (0x20 -> 0x3F)

These codes manage the waiting room and player readiness.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x20** | `JOIN_LOBBY` | Client | Request to enter the lobby. | | TCP |
| **0x21** | `LOBBY_STATE` | Server | Updates the lobby state and list of connected players. | [{`uInt8`: Client ID, `uInt8`: Is Ready ?}, ...] | TCP |
| **0x22** | `READY` | Client | The player declares themselves ready or not ready (if already ready). | | TCP |
| **0x23** | `START_GAME` | Server | Sends the game start signal to all clients. | | TCP |

---

### ECS Management (0x40 -> 0x6F)

These codes handle Entity lifecycle and critical Component updates (reliability required).

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x40** | `ENTITY_CREATE` | Server | Creates a new Entity on the client. | `uInt64`: Entity ID + ⚠️ `uInt8`: Entity Shape (+ All the informations needed such as the sprite file path, according to the Entity Shape...) + `Float32`: Pos X + `Float32`: Pos Y | TCP |
| **0x41** | `ENTITY_DESTROY` | Server | Destroys an Entity. | `uInt64`: Entity ID | TCP |
| ⚠️ **0x47** | `UPDATE_HEALTH` | Server | Updates an Entity's health points. | `uInt32`: Entity ID + `Int16`: Current Health Points | TCP |
| ⚠️ **0x48** | `UPDATE_POWERUP` | Server | Adds/Modifies a PowerUp Component on an Entity. | `uInt32`: Entity ID + `uInt8`: PowerUp Type + *Specific Data...* | TCP |

---

### Game Sync (0x70 -> 0x9F)

These codes handle player input and fast position updates for low latency.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x70** | `INPUT_MOVE` | Client | The player transmits their current movement intention (Pressed keys mask). | `uInt8`: Movement Mask (ex: 1 = UP, 2 = DOWN, ...) | UDP |
| ⚠️ **0x71** | `INPUT_FIRE` | Client | The player fires a weapon. | `uInt8`: Fire Type (e.g., 1=Standard, 2=Charged) | UDP |
| **0x80** | `UPDATE_POSITION` | Server | Updates an Entity's position (most often players and projectiles). | `uInt64`: Entity ID + `Float32`: Pos X + `Float32`: Pos Y | UDP |
| **0x81** | `UPDATE_VELOCITY` | Server | Updates an Entity's velocity/direction. | `uInt64`: Entity ID + `Float32`: Vel X + `Float32`: Vel Y | UDP |
| ⚠️ **0x82** | `UPDATE_SHAPE` | Server | Updates an Entity's shape. | `uInt64`: Entity ID + `uInt8`: Entity Shape (+ All the informations needed such as the sprite file path, according to the Entity Shape...) | UDP |

---

### Game Control (0xA0 -> 0xBF)

These codes relate to high-level game events.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0xA0** | `GAME_OVER` | Server | Indicates that the game is over for this client (player death, end of level). | `uInt8`: Reason (ex: 1 = Death, 2 = Victory) | TCP |
| ❌ **0xA1** | `LEVEL_START` | Server | Signals the start of a new level. | `uInt8`: Level Number | TCP |
