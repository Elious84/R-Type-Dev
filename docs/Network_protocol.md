# Network protocol

## Protocol's structure

3 fields:

- `OpCode` (1x `uInt8`):
  - Code of an instruction.
- `Data size` (1x `uInt8`):
  - Number of bytes of the data field. This can be ignored for commands with a constant number of data elements.
- `Data` (Xx `uInt8`):
  - Specific data of the instruction.

## Instructions

Some of the instructions use the UDP protocol, some others use the TCP protocol.

### Base Instructions (0x00 -> 0x0F)

These codes handle connection establishment and maintenance.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x00** | `PING` | Server/Client | Used by the Server or Client to test the connection (the other must respond with PING). | | TCP |
| **0x01** | `CONNECT` | Client | Initial connection request to the server. | | TCP |
| **0x02** | `ACCEPT` | Server | Connection accepted. | `uInt8`: Client ID (1, 2, 3 or 4) | TCP |
| **0x03** | `DENY` | Server | Connection refused. | `uInt8`: Reason (ex: 1 = Full, ...) | TCP |
| **0x04** | `DISCONNECT` | Server/Client | Disconnect client. | (`uInt8`: Client ID) | TCP |
| **0x05** | `KICK` | Server | Kick client. | `uInt8`: Client ID, `uInt8`: Reason (ex: 1 = Full, ...) | TCP |

---

### Lobby Instructions (0x10 -> 0x1F)

These codes manage the waiting room and player readiness.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x10** | `JOIN_LOBBY` | Client | Request to enter the lobby. | | TCP |
| **0x11** | `ACCEPT_LOBBY` | Server | Register in lobby | | TCP |
| **0x12** | `DENY_LOBBY` | Server | Sends the game start signal to all clients. | `uInt8`: Reason (ex: 1 = Full, ...) | TCP |
| **0x13** | `LOBBY_STATE` | Server | Updates the lobby state and list of connected players. | [{`uInt8`: Client ID, `uInt8`: Is Ready ?}, ...] | TCP |
| **0x14** | `READY` | Client | The player declares themselves ready or not ready (if already ready). | | TCP |
| **0x15** | `START_GAME` | Server | Sends the game start signal to all clients. | | TCP |

---

### ECS Management (0x20 -> 0x2F)

These codes handle Entity lifecycle and critical Component updates (reliability required).

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x20** | `ENTITY_CREATE` | Server | Creates a new Entity on the client. | `uInt64`: Entity ID, [{`uInt8`: Component ID, ...}] | TCP |
| **0x21** | `ENTITY_DESTROY` | Server | Destroys an Entity. | `uInt64`: Entity ID | TCP |

---

### Game Sync (0x30 -> 0x3F)

These codes handle player input and fast position updates for low latency.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x30** | `INPUT` | Client | The player transmits the key pressed mask. | `uInt8`: Movement Mask (ex: 1 = UP, 2 = DOWN, ...) | UDP |
| **0x31** | `ENTITY_UPDATE` | Server | Updates Entity's components. | `uInt64`: Entity ID, [{`uInt8`: Component ID, ...}] | UDP |

---

### Game Control (0x40 -> 0x4F)

These codes relate to high-level game events.

| OpCode | Name | Sender | Description | Data | Protocol |
| --- | --- | --- | --- | --- | --- |
| **0x40** | `DEATH` | Server | Indicates that the player is dead. | (`uInt8`: Client ID) | TCP |
| **0x41** | `WIN` | Server | Indicates that the game is won. | | TCP |
| **0x42** | `LOSE` | Server | Indicates that the game is lost. | | TCP |
