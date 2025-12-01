# Network Tests and Examples

Ce dossier contient des tests complets pour les composants et systèmes réseau, ainsi que des exemples de serveur/client avec des blocs qui bougent.

## 📁 Structure

```
test/network/
├── test_net_components.cpp      # Tests unitaires des composants réseau
├── test_net_systems.cpp         # Tests unitaires des systèmes réseau
├── server_moving_blocks.cpp     # Serveur avec blocs en mouvement
├── client_moving_blocks.cpp     # Client avec interpolation
├── CMakeLists.txt              # Configuration de compilation
└── README.md                   # Ce fichier
```

## 🧪 Tests unitaires

### Tests des composants (`test_net_components.cpp`)

Tests de tous les composants réseau :
- `net_network_input` - Input state avec flags et analog
- `net_interpolation_state` - État d'interpolation
- `net_client_owner` - Propriété client
- `net_connection` - État de connexion et timeout
- `net_input_buffer` - Buffer d'inputs
- `net_predicted_state` - État prédit
- `net_network_id` - ID réseau unique
- `net_timestamp` - Timestamp et tick
- `packet` et `net_packet_queue` - Packets et files
- `net_transform` - Transform réseau avec dirty flag

### Tests des systèmes (`test_net_systems.cpp`)

Tests des systèmes réseau :
- Création de sockets UDP
- Gestion des files de packets
- Connexions client/serveur
- Séquençage des inputs
- Synchronisation des transforms
- Flow complet send/receive

## 🎮 Exemples Serveur/Client

### Architecture

Les exemples démontrent :
- **ECS pur** : Tous les composants sont des données, la logique est dans les systèmes
- **Réseau UDP** : Communication non-bloquante
- **Physique simple** : Blocs qui rebondissent sur les bords
- **Interpolation** : Mouvement fluide côté client
- **Synchronisation** : État du serveur envoyé aux clients

### Protocole réseau

#### Types de messages

```cpp
enum class MessageType : uint8_t {
    CONNECT = 0x01,        // Connexion client
    DISCONNECT = 0x02,     // Déconnexion
    INPUT = 0x03,          // Input client
    STATE_UPDATE = 0x04,   // Mise à jour d'état
    SPAWN_ENTITY = 0x05,   // Spawn entité
    DESTROY_ENTITY = 0x06  // Destruction entité
};
```

#### Format StateUpdateMessage

```cpp
struct StateUpdateMessage {
    MessageType type;      // Type de message
    uint32_t entity_id;    // ID réseau de l'entité
    float pos_x, pos_y;    // Position
    float vel_x, vel_y;    // Vélocité
    uint32_t tick;         // Tick de simulation
} __attribute__((packed));
```

### Serveur (`server_moving_blocks.cpp`)

Le serveur gère :
- **Simulation physique** : 20 ticks/sec (configurable)
- **Blocs qui bougent** : Rebondissent aux bords (0-800, 0-600)
- **Envoi d'états** : Broadcast à tous les clients connectés
- **Réception d'inputs** : Traitement des commandes clients

#### Composants utilisés par le serveur

```cpp
Entity block = registry.spawn_entity();

// ID réseau unique
net_network_id net_id = {1000, true};  // server_owned=true

// Position et vélocité (physique)
position pos = {100.0f, 200.0f};
velocity vel = {50.0f, 30.0f};

// Transform réseau (synchronisé)
net_transform transform;
transform.pos = pos;
transform.vel = vel;
transform.is_dirty = true;  // Marque pour envoi

// Timestamp
net_timestamp ts = {current_time, current_tick};
```

#### Boucle principale serveur

```
1. Update physics (delta_time)
   - Mettre à jour positions
   - Détecter collisions avec bords
   - Marquer transforms comme dirty

2. Process incoming packets
   - Recevoir packets UDP
   - Parser messages
   - Traiter inputs clients

3. Send state updates
   - Pour chaque transform dirty
   - Créer StateUpdateMessage
   - Envoyer à tous les clients
   - Marquer comme propre

4. Sleep (éviter busy-wait)
```

### Client (`client_moving_blocks.cpp`)

Le client gère :
- **Réception d'états** : Updates du serveur
- **Interpolation** : Lissage du mouvement (100ms)
- **Affichage** : Console toutes les 0.5s
- **Envoi d'inputs** : (prévu pour extension)

#### Composants utilisés par le client

```cpp
Entity entity = registry.spawn_entity();

// ID réseau (match serveur)
net_network_id net_id = {1000, true};

// Position et vélocité locales
position pos = {0.0f, 0.0f};
velocity vel = {0.0f, 0.0f};

// Transform réseau
net_transform transform;

// État d'interpolation
net_interpolation_state interp;
interp.from = current_pos;
interp.to = server_pos;
interp.interpolation_time = 0.1f;  // 100ms
interp.current_time = 0.0f;
```

#### Boucle principale client

```
1. Process incoming packets
   - Recevoir StateUpdateMessage
   - Créer/récupérer entity
   - Setup interpolation
   - Mettre à jour vélocité

2. Update interpolation (delta_time)
   - Calculer progress (0-1)
   - Interpoler position
   - from + (to - from) * progress

3. Display entities (toutes les 0.5s)
   - Afficher position/vélocité
   - Tous les entities visibles

4. Send packets (inputs)
   - Envoyer inputs au serveur
   - (à implémenter)
```

## 🚀 Compilation

### Avec CMake (nécessite GTest)

```bash
cd /home/elias/Bureau/projet_epitech/R-Type-Dev/engine

# Configuration
cmake -B build -S . -DBUILD_ENGINE_TESTS=ON

# Compilation
cmake --build build -j$(nproc)

# Lancer les tests
cd build/test/network
ctest --verbose
```

### Sans CMake (compilation manuelle)

```bash
cd /home/elias/Bureau/projet_epitech/R-Type-Dev/engine/test/network

# Compiler le serveur
g++ -std=c++17 -Wall -Wextra -Werror \
    -I ../../components/include \
    -I ../../entity/include \
    -I ../../global/include \
    -I ../../registry/include \
    -I ../../sparse_array/include \
    -I ../../systems/include \
    server_moving_blocks.cpp \
    ../../entity/src/Entity.cpp \
    ../../global/src/Exceptions.cpp \
    ../../systems/src/net_transport.cpp \
    -o server_moving_blocks

# Compiler le client
g++ -std=c++17 -Wall -Wextra -Werror \
    -I ../../components/include \
    -I ../../entity/include \
    -I ../../global/include \
    -I ../../registry/include \
    -I ../../sparse_array/include \
    -I ../../systems/include \
    client_moving_blocks.cpp \
    ../../entity/src/Entity.cpp \
    ../../global/src/Exceptions.cpp \
    ../../systems/src/net_transport.cpp \
    -o client_moving_blocks
```

## 🎯 Utilisation

### 1. Lancer le serveur

```bash
# Port par défaut: 4242
./server_moving_blocks

# Ou spécifier un port
./server_moving_blocks 5000
```

Sortie attendue :
```
[Server] Started on port 4242
[Server] Spawned block 1000 at (100, 100)
[Server] Spawned block 1001 at (200, 300)
[Server] Spawned block 1002 at (400, 200)
[Server] Spawned block 1003 at (600, 400)
[Server] Added client 127.0.0.1:4244
[Server] Running game loop...
[Server] Tick 1 (dt: 0.05s)
[Server] Tick 2 (dt: 0.05s)
...
```

### 2. Lancer le client

Dans un autre terminal :

```bash
# Par défaut: 127.0.0.1:4242
./client_moving_blocks

# Ou spécifier serveur/port
./client_moving_blocks 192.168.1.10 5000
```

Sortie attendue :
```
[Client] Connecting to 127.0.0.1:4242
[Client] Sent connect message
[Client] Running...
[Client] Created entity for network ID 1000
[Client] Created entity for network ID 1001

========== Client View ==========
Entity 1000: pos=(102.5, 101.5) vel=(50, 30)
Entity 1001: pos=(198.0, 303.0) vel=(-40, 60)
Entity 1002: pos=(403.5, 197.5) vel=(70, -50)
Entity 1003: pos=(597.0, 396.0) vel=(-60, -40)
=================================
```

### 3. Observer le comportement

Les blocs :
- Se déplacent selon leur vélocité
- Rebondissent aux bords (0-800 x 0-600)
- Sont synchronisés du serveur vers le client
- S'affichent avec interpolation fluide

## 📊 Diagramme de flux

```
┌─────────────────────┐                    ┌─────────────────────┐
│      SERVEUR        │                    │       CLIENT        │
│   (Authoritative)   │                    │  (Interpolation)    │
└─────────────────────┘                    └─────────────────────┘
         │                                            │
         │                                            │
    [Physics]                                    [Connect]
         │                                            │
    Update blocs ◄────────────────────────────── Envoie CONNECT
         │                                            │
    Mark dirty                                   Attend updates
         │                                            │
    ┌────▼────┐                                      │
    │ State   │                                      │
    │ Update  │──────────STATE_UPDATE──────────►[Receive]
    │ Message │                                      │
    └─────────┘                                  Setup interp
         │                                            │
    Send to all                                 Interpolate
    clients                                      position
         │                                            │
    [Tick 20Hz] ◄───────────────────────────── [Update 60fps]
         │                                            │
    Loop                                         Display
         │                                            │
```

## 🔧 Extension possible

### Ajouter des inputs client

1. **Client** : Capturer input clavier/souris
```cpp
net_network_input input;
input.sequence_number = next_seq++;
input.state.flags |= input_state::UP;
// Envoyer au serveur
```

2. **Serveur** : Traiter les inputs
```cpp
case MessageType::INPUT:
    // Appliquer input à l'entité du client
    // Validation anti-cheat
    break;
```

### Ajouter la prédiction client

```cpp
// Client prédit son propre mouvement
net_predicted_state predicted;
predicted.predicted_position = apply_input(input);

// Serveur confirme ou corrige
if (server_pos != predicted_position) {
    // Réconciliation
}
```

### Ajouter des collisions

```cpp
// Serveur: détecte collisions bloc-bloc
for (auto& a : entities) {
    for (auto& b : entities) {
        if (collides(a, b)) {
            resolve_collision(a, b);
        }
    }
}
```

## 📚 Concepts démontrés

✅ **ECS pur** : Composants = données, systèmes = logique
✅ **Réseau UDP** : Communication non-bloquante
✅ **Client-Server** : Architecture authoritative
✅ **Interpolation** : Mouvement fluide
✅ **Synchronisation** : État partagé
✅ **Physique simple** : Rebonds et collisions
✅ **Tick system** : Simulation déterministe

## 🐛 Debug

### Activer les logs réseau

Compiler avec `-DDEBUG_NETWORK` :

```bash
g++ -std=c++17 -DDEBUG_NETWORK ... server_moving_blocks.cpp ...
```

Sortie avec debug :
```
[Transport] Sent 32 bytes to 127.0.0.1:4244
[Transport] Received 1 bytes from 127.0.0.1:4244
```

### Problèmes courants

**Port déjà utilisé** :
```bash
# Vérifier les ports
netstat -tulpn | grep 4242

# Tuer le processus
kill <PID>
```

**Packets perdus** :
- UDP ne garantit pas la livraison
- Le client doit gérer les pertes
- Ajouter de la fiabilité si nécessaire

**Interpolation saccadée** :
- Augmenter `INTERPOLATION_TIME`
- Vérifier le tick rate serveur
- Réduire la latence réseau

## 📖 Références

- [ECS Architecture](../../../NETWORK_COMPONENTS_FIXES.md)
- [Network Components](../../components/include/)
- [Network Systems](../../systems/src/)

---

**Créé par :** Claude Code
**Date :** 2025-12-01
**Status :** ✅ Prêt à l'emploi
