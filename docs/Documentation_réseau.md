# Documentation Système Réseau R-Type

## Table des Matières

1. [Vue d'ensemble](#vue-densemble)
2. [Architecture Générale](#architecture-générale)
3. [Composants Réseau](#composants-réseau)
4. [Systèmes Réseau](#systèmes-réseau)
5. [Diagrammes](#diagrammes)
6. [Flux de Données](#flux-de-données)

---

## Vue d'ensemble

Le système réseau du R-Type est construit sur une architecture **ECS (Entity Component System)** et utilise la bibliothèque **Asio** pour la communication UDP. Il implémente :

- **Client-side prediction** : Le client prédit les mouvements du joueur
- **Server reconciliation** : Le serveur valide et corrige les prédictions
- **Entity interpolation** : Mouvement fluide des entités distantes
- **Heartbeat & timeout** : Détection des déconnexions

---

## Architecture Générale

### Diagramme de l'Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    ARCHITECTURE ECS RÉSEAU                  │
└─────────────────────────────────────────────────────────────┘

┌───────────────┐         ┌───────────────┐         ┌───────────────┐
│   COMPOSANTS  │────────▶│   SYSTÈMES    │────────▶│   TRANSPORT   │
│   (Données)   │         │   (Logique)   │         │     (I/O)     │
└───────────────┘         └───────────────┘         └───────────────┘
       │                          │                          │
       ├─ net_network_id          ├─ Serialization          ├─ AsioUdpSocket
       ├─ net_connection          ├─ Connection Mgmt        ├─ send()
       ├─ net_packet_queue        ├─ Heartbeat              └─ receive()
       ├─ net_transform           ├─ Timeout Detection
       ├─ net_timestamp           └─ Packet Send/Receive
       ├─ net_client_owner
       ├─ net_input_buffer
       ├─ net_predicted_state
       └─ net_interpolation_state
```

### Hiérarchie des Fichiers

```
engine/
├── components/include/
│   ├── net_network_id.hpp        # Identité réseau
│   ├── net_connection.hpp        # État de connexion
│   ├── net_packet.hpp            # Structures de paquets
│   ├── net_transform.hpp         # Transform synchronisé
│   ├── net_timestamp.hpp         # Synchronisation temporelle
│   ├── net_client_owner.hpp      # Propriété client
│   ├── net_input_buffer.hpp      # Buffer d'inputs
│   ├── net_network_input.hpp     # Structure d'input
│   ├── net_predicted_state.hpp   # État prédit (client)
│   └── net_interpolation_state.hpp # Interpolation
│
└── systems/
    ├── include/
    │   ├── net_serialization.hpp      # Sérialisation binaire
    │   ├── net_connection_management.hpp  # Gestion connexions
    │   └── net_transport.hpp          # Transport UDP (Asio)
    │
    └── src/
        ├── net_serialization.cpp
        ├── net_connection_management.cpp
        └── net_transport.cpp
```

---

## Composants Réseau

Les composants sont des **structures de données pures** qui sont attachées aux entités.

### 1. `net_network_id.hpp` - Identité Réseau

**Rôle** : Identifie une entité sur le réseau (serveur et clients).

**Structure** :
```cpp
struct net_network_id {
    uint32_t id;              // ID unique (0 = invalide, 1-999 = clients, 1000+ = serveur)
    bool server_owned;        // true = serveur, false = client
};
```

**Explication ligne par ligne** :

- **Ligne 46** : `uint32_t id = 0;`
  - ID unique sur le réseau
  - `0` = invalide/non initialisé
  - `1-999` = entités contrôlées par les clients (joueurs)
  - `1000+` = entités contrôlées par le serveur (ennemis, projectiles)

- **Ligne 57** : `bool server_owned = true;`
  - Indique qui a l'autorité sur cette entité
  - `true` = le serveur contrôle (ennemis, power-ups)
  - `false` = un client contrôle (joueur)

**Exemple d'utilisation** :
```cpp
// Créer un joueur (contrôlé par le client)
Entity player = registry.spawn_entity();
registry.add_component<net_network_id>(player, {1, false});

// Créer un ennemi (contrôlé par le serveur)
Entity enemy = registry.spawn_entity();
registry.add_component<net_network_id>(enemy, {1000, true});
```

---

### 2. `net_connection.hpp` - État de Connexion

**Rôle** : Gère l'état d'une connexion réseau (IP, port, timeout, heartbeat).

**Énumération des états** :
```cpp
enum class connection_state {
    DISCONNECTED,   // Pas de connexion
    CONNECTING,     // Connexion en cours
    CONNECTED,      // Connecté et actif
    DISCONNECTING   // Déconnexion en cours
};
```

**Structure** :
```cpp
struct net_connection {
    std::string ip_address;           // Adresse IP distante
    uint16_t port;                    // Port distant
    connection_state state;           // État actuel
    float timeout_timer;              // Timer de timeout (secondes)
    float timeout_threshold;          // Seuil de timeout (10s par défaut)
    float last_heartbeat;             // Temps depuis le dernier heartbeat
    float heartbeat_interval;         // Intervalle entre heartbeats (1s)
};
```

**Explication ligne par ligne** :

- **Ligne 41** : `std::string ip_address = "0.0.0.0";`
  - Adresse IP de la machine distante (exemple: "127.0.0.1" pour localhost)

- **Ligne 46** : `uint16_t port = 0;`
  - Port de communication (exemple: 4242)

- **Ligne 51** : `connection_state state = connection_state::DISCONNECTED;`
  - État initial : déconnecté

- **Ligne 59** : `float timeout_timer = 0.0f;`
  - Timer incrémenté à chaque frame
  - Remis à 0 quand un paquet est reçu
  - Si >= `timeout_threshold`, la connexion est coupée

- **Ligne 64** : `float timeout_threshold = 10.0f;`
  - Temps max sans communication avant déconnexion (10 secondes)

- **Ligne 72** : `float last_heartbeat = 0.0f;`
  - Temps écoulé depuis le dernier heartbeat envoyé

- **Ligne 77** : `float heartbeat_interval = 1.0f;`
  - Envoyer un heartbeat toutes les 1 seconde pour maintenir la connexion

**Diagramme des états** :
```
DISCONNECTED ──connect()──▶ CONNECTING ──handshake──▶ CONNECTED
                                                           │
                                                    timeout │
                                                           ▼
                            DISCONNECTED ◀──cleanup── DISCONNECTING
```

---

### 3. `net_packet.hpp` - Structures de Paquets

**Rôle** : Représente un paquet réseau avec métadonnées.

**Structure d'un paquet** :
```cpp
struct packet {
    uint32_t sequence;        // Numéro de séquence (ordre)
    uint64_t timestamp;       // Horodatage (ms)
    std::vector<uint8_t> data; // Données brutes
    bool reliable;            // Nécessite un ACK ?
    uint8_t retry_count;      // Nombre de tentatives
};
```

**Explication ligne par ligne** :

- **Ligne 26** : `uint32_t sequence = 0;`
  - Numéro de séquence pour ordonner les paquets
  - Incrémenté pour chaque nouveau paquet
  - Permet de détecter les paquets perdus ou en désordre

- **Ligne 31** : `uint64_t timestamp = 0;`
  - Horodatage en millisecondes
  - Utilisé pour calculer le RTT (Round Trip Time)

- **Ligne 36** : `std::vector<uint8_t> data;`
  - Données binaires du paquet (payload)

- **Ligne 41** : `bool reliable = false;`
  - `true` = nécessite un accusé de réception (ACK)
  - `false` = UDP non fiable standard

- **Ligne 46** : `uint8_t retry_count = 0;`
  - Compteur de retransmissions pour paquets fiables

**File d'attente de paquets** :
```cpp
struct net_packet_queue {
    std::vector<packet> outgoing;    // Paquets à envoyer
    std::vector<packet> incoming;    // Paquets reçus
    size_t max_queue_size = 256;     // Taille maximale
};
```

**Diagramme du flux de paquets** :
```
┌─────────────┐         ┌──────────────┐         ┌─────────────┐
│  Outgoing   │────▶    │   NETWORK    │    ────▶│  Incoming   │
│   Queue     │  send() │   (UDP)      │ receive()│   Queue     │
└─────────────┘         └──────────────┘         └─────────────┘
```

---

### 4. `net_transform.hpp` - Transform Réseau

**Rôle** : Synchronise la position, vélocité et rotation d'une entité sur le réseau.

**Structure** :
```cpp
struct net_transform {
    position pos;         // Position (x, y)
    velocity vel;         // Vélocité (x, y)
    float rotation;       // Rotation en degrés
    bool is_dirty;        // Besoin de synchronisation ?
};
```

**Explication ligne par ligne** :

- **Ligne 33** : `position pos = {0.0f, 0.0f};`
  - Position actuelle de l'entité (coordonnées x, y)

- **Ligne 38** : `velocity vel = {0.0f, 0.0f};`
  - Vélocité actuelle (vitesse en x et y)

- **Ligne 43** : `float rotation = 0.0f;`
  - Rotation en degrés (0-360)

- **Ligne 51** : `bool is_dirty = false;`
  - Flag indiquant si le transform a changé
  - `true` = doit être envoyé sur le réseau
  - `false` = pas de changement, pas besoin d'envoi

**Utilisation** :
```cpp
// Quand on modifie la position
transform.pos.x += 10.0f;
transform.is_dirty = true;  // Marquer pour synchronisation

// Le système de réplication envoie l'update et nettoie le flag
send_transform_update(transform);
transform.is_dirty = false;
```

---

### 5. `net_timestamp.hpp` - Horodatage

**Rôle** : Synchronisation temporelle entre client et serveur.

**Structure** :
```cpp
struct net_timestamp {
    uint64_t last_update;    // Dernier update (ms)
    uint32_t tick;           // Numéro de tick de simulation
};
```

**Explication ligne par ligne** :

- **Ligne 34** : `uint64_t last_update = 0;`
  - Timestamp UNIX en millisecondes du dernier update
  - Utilisé pour détecter les updates périmés

- **Ligne 43** : `uint32_t tick = 0;`
  - Numéro de tick de la simulation
  - Incrémenté à chaque étape de simulation
  - Utilisé pour la réconciliation déterministe

**Exemple** :
```cpp
// Serveur tick 100, envoie un update
timestamp.tick = 100;
timestamp.last_update = current_time_ms();

// Client reçoit l'update du tick 100
if (received_tick < client_tick) {
    // Update périmé, ignorer
}
```

---

### 6. `net_client_owner.hpp` - Propriété Client

**Rôle** : Marque une entité comme appartenant à un client spécifique.

**Structure** :
```cpp
struct net_client_owner {
    uint32_t client_id;         // ID du client propriétaire
    bool has_authority;         // Peut prédire les mouvements ?
    bool input_enabled;         // Peut recevoir des inputs ?
};
```

**Explication ligne par ligne** :

- **Ligne 52** : `uint32_t client_id = 0;`
  - ID du client qui possède cette entité
  - `0` = invalide (pas de propriétaire)
  - `1-999` = ID valide du client

- **Ligne 68** : `bool has_authority = false;`
  - `true` = le client peut prédire le mouvement (client-side prediction)
  - `false` = doit attendre les updates du serveur (authoritative)

- **Ligne 79** : `bool input_enabled = true;`
  - `true` = peut recevoir et traiter les inputs
  - `false` = inputs désactivés (cutscene, mort, stun)

**Comparaison avec `net_network_id`** :
- `net_network_id` : Identité de base (requis pour toutes les entités réseau)
- `net_client_owner` : Info de propriété client (optionnel, seulement pour les joueurs)

```cpp
// Joueur - a les deux composants
registry.add_component<net_network_id>(player, {1, false});
registry.add_component<net_client_owner>(player, {42, true, true});

// Ennemi - seulement net_network_id
registry.add_component<net_network_id>(enemy, {1000, true});
```

---

### 7. `net_input_buffer.hpp` - Buffer d'Inputs

**Rôle** : Stocke les inputs du client pour envoi et réconciliation.

**Structure** :
```cpp
struct net_input_buffer {
    std::queue<net_network_input> pending_inputs;  // À envoyer
    std::vector<net_network_input> history;        // Historique
    size_t max_history_size = 128;                 // Taille max
};
```

**Explication ligne par ligne** :

- **Ligne 35** : `std::queue<net_network_input> pending_inputs;`
  - File d'attente des inputs pas encore envoyés au serveur
  - FIFO (First In First Out)

- **Ligne 43** : `std::vector<net_network_input> history;`
  - Historique des inputs envoyés (pas encore confirmés)
  - Utilisé pour la **réconciliation serveur**
  - Permet de re-simuler depuis le dernier état confirmé

- **Ligne 51** : `size_t max_history_size = 128;`
  - Limite la taille de l'historique (éviter la croissance infinie)
  - Les entrées les plus anciennes sont supprimées

**Flux d'utilisation** :
```
1. Input capturé ──▶ pending_inputs.push()
2. Envoi au serveur ──▶ history.push_back()
3. ACK du serveur ──▶ Nettoyer l'historique jusqu'à l'input confirmé
4. Si mismatch ──▶ Re-simuler depuis history
```

---

### 8. `net_network_input.hpp` - Structure d'Input

**Rôle** : Représente une commande d'input avec métadonnées.

**Structure de l'état d'input** :
```cpp
struct input_state {
    uint8_t flags;        // Flags de bits (UP, DOWN, LEFT, RIGHT, FIRE, SPECIAL)
    float analog_x;       // Axe analogique X (-1.0 à 1.0)
    float analog_y;       // Axe analogique Y (-1.0 à 1.0)

    // Masques de bits
    static constexpr uint8_t UP    = 1 << 0;  // 0b00000001
    static constexpr uint8_t DOWN  = 1 << 1;  // 0b00000010
    static constexpr uint8_t LEFT  = 1 << 2;  // 0b00000100
    static constexpr uint8_t RIGHT = 1 << 3;  // 0b00001000
    static constexpr uint8_t FIRE  = 1 << 4;  // 0b00010000
    static constexpr uint8_t SPECIAL = 1 << 5; // 0b00100000
};
```

**Explication des flags de bits** :
```
Bit 7  Bit 6  Bit 5    Bit 4  Bit 3   Bit 2  Bit 1  Bit 0
 |      |      |        |      |       |      |      |
 X      X    SPECIAL   FIRE   RIGHT   LEFT   DOWN    UP

Exemple : flags = 0b00010001 = 17
          -> UP (bit 0) et FIRE (bit 4) sont actifs
```

**Structure de l'input réseau** :
```cpp
struct net_network_input {
    uint32_t sequence_number;    // Numéro de séquence
    uint64_t timestamp;          // Horodatage (ms)
    input_state state;           // État des inputs
    bool acknowledged;           // Confirmé par le serveur ?
};
```

**Explication ligne par ligne** :

- **Ligne 77** : `uint32_t sequence_number = 0;`
  - Numéro unique croissant pour chaque input
  - Permet d'ordonner et de détecter les inputs perdus

- **Ligne 82** : `uint64_t timestamp = 0;`
  - Moment où l'input a été généré (millisecondes)
  - Utilisé pour calculer le lag input

- **Ligne 87** : `input_state state;`
  - État des boutons et axes analogiques

- **Ligne 95** : `bool acknowledged = false;`
  - `false` = en attente de confirmation serveur
  - `true` = serveur a confirmé la réception

**Exemple d'utilisation** :
```cpp
// Créer un input : déplacement vers le haut + tir
net_network_input input;
input.sequence_number = next_seq++;
input.timestamp = current_time_ms();
input.state.flags = input_state::UP | input_state::FIRE;  // Combinaison avec OR
input.state.analog_x = 0.0f;
input.state.analog_y = 0.0f;
input.acknowledged = false;

// Vérifier si une touche est pressée
if (input.state.flags & input_state::UP) {
    // La touche UP est pressée
}
```

---

### 9. `net_predicted_state.hpp` - État Prédit

**Rôle** : Stocke l'état prédit par le client (client-side prediction).

**Structure** :
```cpp
struct net_predicted_state {
    position predicted_position;     // Position prédite
    velocity predicted_velocity;     // Vélocité prédite
    uint32_t prediction_tick;        // Tick de la prédiction
};
```

**Explication ligne par ligne** :

- **Ligne 35** : `position predicted_position = {0.0f, 0.0f};`
  - Position calculée par le client (avant confirmation serveur)

- **Ligne 40** : `velocity predicted_velocity = {0.0f, 0.0f};`
  - Vélocité calculée par le client

- **Ligne 49** : `uint32_t prediction_tick = 0;`
  - Tick auquel cette prédiction a été faite
  - Utilisé pour comparer avec l'état serveur

**Flux de prédiction** :
```
1. Client reçoit input ──▶ Prédit nouvelle position immédiatement
2. Client envoie input au serveur
3. Serveur traite et renvoie état autoritaire
4. Client compare : si différence ──▶ Réconciliation
```

**Exemple** :
```cpp
// Client prédit le mouvement (tick 105)
predicted_state.predicted_position = {100.0f, 200.0f};
predicted_state.prediction_tick = 105;

// Serveur renvoie état (tick 105)
server_position = {99.5f, 200.2f};  // Légère différence

// Réconciliation
if (distance(predicted, server) > threshold) {
    // Corriger la position client
    position = server_position;
    // Re-simuler les inputs depuis tick 105
}
```

---

### 10. `net_interpolation_state.hpp` - Interpolation

**Rôle** : Interpole la position d'une entité pour un mouvement fluide.

**Structure** :
```cpp
struct net_interpolation_state {
    position from;                  // Position de départ
    position to;                    // Position cible
    float interpolation_time;       // Durée totale (s)
    float current_time;             // Temps écoulé (s)
};
```

**Explication ligne par ligne** :

- **Ligne 35** : `position from = {0.0f, 0.0f};`
  - Position de départ de l'interpolation

- **Ligne 40** : `position to = {0.0f, 0.0f};`
  - Position cible (reçue du serveur)

- **Ligne 47** : `float interpolation_time = 0.0f;`
  - Durée totale de l'interpolation (ex: 0.05s pour 20Hz)
  - Généralement = intervalle entre deux updates réseau

- **Ligne 55** : `float current_time = 0.0f;`
  - Temps écoulé depuis le début de l'interpolation
  - Incrémenté chaque frame par `delta_time`

**Formule d'interpolation linéaire** :
```cpp
float t = current_time / interpolation_time;  // 0.0 à 1.0
t = clamp(t, 0.0f, 1.0f);

position current;
current.x = from.x + (to.x - from.x) * t;
current.y = from.y + (to.y - from.y) * t;
```

**Diagramme de l'interpolation** :
```
Position
  ▲
  │         to (100, 200)
  │          ●
  │         ╱│
  │        ╱ │
  │       ╱  │
  │      ╱   │
  │     ●    │  current (t=0.5)
  │    ╱     │
  │   ╱      │
  │  ╱       │
  │ ●        │
from (0, 0)  │
  └──────────┴─────────▶ Time
     0.0s   0.025s  0.05s
            (t=0.5)
```

**Utilisation** :
```cpp
// Recevoir nouvelle position du serveur
interp.from = current_position;
interp.to = received_position;
interp.interpolation_time = 0.05f;  // 50ms
interp.current_time = 0.0f;

// Chaque frame
interp.current_time += delta_time;
float t = interp.current_time / interp.interpolation_time;
position = lerp(interp.from, interp.to, t);
```

---

## Systèmes Réseau

Les systèmes sont des **fonctions qui traitent les composants**.

### 1. `net_serialization.hpp/cpp` - Sérialisation Binaire

**Rôle** : Convertir des données en format binaire pour transmission réseau.

#### Classe `PacketSerializer`

**Méthodes principales** :

##### `write_uint8(uint8_t value)` - Ligne 17-19
```cpp
void PacketSerializer::write_uint8(uint8_t value) {
    buffer_.push_back(value);  // Ajoute 1 octet au buffer
}
```
- Écrit un entier non signé 8 bits (0-255)
- Ajoute directement l'octet au buffer

##### `write_uint16(uint16_t value)` - Ligne 21-24
```cpp
void PacketSerializer::write_uint16(uint16_t value) {
    buffer_.push_back(static_cast<uint8_t>(value & 0xFF));        // Octet de poids faible
    buffer_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF)); // Octet de poids fort
}
```
- Écrit un entier 16 bits en **little-endian** (octet faible d'abord)
- Exemple : `value = 0x1234` → buffer = `[0x34, 0x12]`

##### `write_uint32(uint32_t value)` - Ligne 26-31
```cpp
void PacketSerializer::write_uint32(uint32_t value) {
    buffer_.push_back(static_cast<uint8_t>(value & 0xFF));         // Octet 0
    buffer_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));  // Octet 1
    buffer_.push_back(static_cast<uint8_t>((value >> 16) & 0xFF)); // Octet 2
    buffer_.push_back(static_cast<uint8_t>((value >> 24) & 0xFF)); // Octet 3
}
```
- Écrit un entier 32 bits en little-endian (4 octets)
- `& 0xFF` : masque pour extraire l'octet
- `>> 8` : décalage de 8 bits vers la droite

##### `write_uint64(uint64_t value)` - Ligne 33-37
```cpp
void PacketSerializer::write_uint64(uint64_t value) {
    for (int i = 0; i < 8; i++) {
        buffer_.push_back(static_cast<uint8_t>((value >> (i * 8)) & 0xFF));
    }
}
```
- Écrit un entier 64 bits (8 octets)
- Boucle sur 8 octets, décalage de `i * 8` bits

##### `write_float(float value)` - Ligne 39-43
```cpp
void PacketSerializer::write_float(float value) {
    uint32_t int_value;
    std::memcpy(&int_value, &value, sizeof(float));  // Réinterprétation binaire
    write_uint32(int_value);  // Écrit comme uint32
}
```
- Convertit un float en représentation binaire (IEEE 754)
- `memcpy` copie les bits sans conversion
- Écrit comme un `uint32_t`

##### `write_string(const std::string& value)` - Ligne 45-50
```cpp
void PacketSerializer::write_string(const std::string& value) {
    write_uint16(static_cast<uint16_t>(value.size()));  // Longueur (2 octets)
    for (char c : value) {
        buffer_.push_back(static_cast<uint8_t>(c));     // Chaque caractère
    }
}
```
- Format : `[longueur (16 bits)][caractères...]`
- Exemple : `"Hello"` → `[0x05, 0x00, 'H', 'e', 'l', 'l', 'o']`

##### `write_position(const component::position& pos)` - Ligne 52-55
```cpp
void PacketSerializer::write_position(const component::position& pos) {
    write_float(pos.x);  // 4 octets
    write_float(pos.y);  // 4 octets
}
```
- Écrit une position (8 octets total)
- Format : `[x (float)][y (float)]`

##### `write_bytes(const uint8_t* data, size_t size)` - Ligne 66-68
```cpp
void PacketSerializer::write_bytes(const uint8_t* data, size_t size) {
    buffer_.insert(buffer_.end(), data, data + size);
}
```
- Copie un bloc de données brutes dans le buffer

#### Classe `PacketDeserializer`

##### Constructeurs - Ligne 84-88
```cpp
PacketDeserializer::PacketDeserializer(const std::vector<uint8_t>& data)
    : buffer_(data), offset_(0) {}

PacketDeserializer::PacketDeserializer(const uint8_t* data, size_t size)
    : buffer_(data, data + size), offset_(0) {}
```
- Initialise le buffer et l'offset de lecture à 0
- Deux constructeurs : depuis `vector` ou depuis pointeur brut

##### `read_uint8()` - Ligne 90-94
```cpp
uint8_t PacketDeserializer::read_uint8() {
    if (offset_ + 1 > buffer_.size())  // Vérification des limites
        return 0;
    return buffer_[offset_++];  // Lit et incrémente l'offset
}
```
- Vérifie qu'il reste au moins 1 octet
- Retourne l'octet et avance l'offset

##### `read_uint16()` - Ligne 96-102
```cpp
uint16_t PacketDeserializer::read_uint16() {
    if (offset_ + 2 > buffer_.size())
        return 0;
    uint16_t value = buffer_[offset_] | (buffer_[offset_ + 1] << 8);  // Little-endian
    offset_ += 2;
    return value;
}
```
- Combine 2 octets en little-endian
- Exemple : buffer = `[0x34, 0x12]` → value = `0x1234`

##### `read_uint32()` - Ligne 104-113
```cpp
uint32_t PacketDeserializer::read_uint32() {
    if (offset_ + 4 > buffer_.size())
        return 0;
    uint32_t value = buffer_[offset_]              // Octet 0
                   | (buffer_[offset_ + 1] << 8)   // Octet 1
                   | (buffer_[offset_ + 2] << 16)  // Octet 2
                   | (buffer_[offset_ + 3] << 24); // Octet 3
    offset_ += 4;
    return value;
}
```
- Reconstruit un `uint32_t` depuis 4 octets

##### `read_float()` - Ligne 126-131
```cpp
float PacketDeserializer::read_float() {
    uint32_t int_value = read_uint32();
    float float_value;
    std::memcpy(&float_value, &int_value, sizeof(float));  // Réinterprétation
    return float_value;
}
```
- Lit 4 octets comme `uint32_t`
- Réinterprète comme `float`

##### `read_string()` - Ligne 133-141
```cpp
std::string PacketDeserializer::read_string() {
    uint16_t length = read_uint16();  // Lit la longueur
    if (offset_ + length > buffer_.size())
        return "";

    std::string value(reinterpret_cast<const char*>(&buffer_[offset_]), length);
    offset_ += length;
    return value;
}
```
- Lit la longueur (2 octets)
- Lit `length` caractères
- Construit et retourne la string

**Diagramme de sérialisation** :
```
PacketSerializer                         Buffer binaire
┌─────────────────┐                    ┌──────────────┐
│ write_uint32(5) │ ──────────────▶    │ 05 00 00 00  │
│ write_float(1.5)│ ──────────────▶    │ 00 00 C0 3F  │
│ write_string("Hi")│ ─────────────▶   │ 02 00 48 69  │
└─────────────────┘                    └──────────────┘
                                        │←─ uint32 ─→│
                                        │←─ float  ─→│
                                        │len│ "Hi"   │
```

---

### 2. `net_connection_management.hpp/cpp` - Gestion des Connexions

**Rôle** : Gère le cycle de vie des connexions (timeout, heartbeat, états).

#### `connection_management_system()` - Ligne 15-51

```cpp
void connection_management_system(
    Registry& registry,
    sparse_array<component::net_connection>& connections,
    sparse_array<component::net_timestamp>& timestamps,
    float delta_time
) {
```

**Ligne 21-25** : Itération sur toutes les connexions
```cpp
for (size_t i = 0; i < connections.size(); i++) {
    auto& conn_opt = connections[i];

    if (!conn_opt)  // Si pas de composant, passer au suivant
        continue;
```

**Ligne 30-31** : Mise à jour du timer de timeout
```cpp
if (conn.state == component::connection_state::CONNECTED) {
    conn.timeout_timer += delta_time;  // Incrémente chaque frame
```
- `delta_time` = temps écoulé depuis la dernière frame (ex: 0.016s pour 60 FPS)
- `timeout_timer` augmente continuellement jusqu'à la réception d'un paquet

**Ligne 34-39** : Détection de timeout
```cpp
if (conn.timeout_timer >= conn.timeout_threshold) {
    std::cerr << "[Connection] Timeout detected for "
              << conn.ip_address << ":" << conn.port << std::endl;
    conn.state = component::connection_state::DISCONNECTED;
    continue;
}
```
- Si pas de paquet reçu pendant `timeout_threshold` secondes (10s)
- Marque la connexion comme déconnectée

**Ligne 42-48** : Gestion des heartbeats
```cpp
conn.last_heartbeat += delta_time;

if (conn.last_heartbeat >= conn.heartbeat_interval) {
    // TODO: Send heartbeat packet via NetworkTransportSystem
    conn.last_heartbeat = 0.0f;  // Reset le timer
}
```
- Envoie un heartbeat toutes les `heartbeat_interval` secondes (1s)
- Maintient la connexion active même sans trafic de données

#### `heartbeat_system()` - Ligne 53-85

**Rôle** : Système dédié à l'envoi de heartbeats.

**Ligne 67-68** : Filtre uniquement les connexions actives
```cpp
if (conn.state != component::connection_state::CONNECTED)
    continue;
```

**Ligne 70-77** : Envoi périodique
```cpp
conn.last_heartbeat += delta_time;

if (conn.last_heartbeat >= conn.heartbeat_interval) {
    // TODO: Create and send heartbeat packet
    conn.last_heartbeat = 0.0f;

    #ifdef DEBUG_HEARTBEAT
    std::cout << "[Heartbeat] Sent to " << conn.ip_address << std::endl;
    #endif
}
```
- Condition de compilation `#ifdef DEBUG_HEARTBEAT` pour logs conditionnels

#### `timeout_detection_system()` - Ligne 87-118

**Rôle** : Détecte et gère les timeouts de connexion.

**Ligne 101-103** : Filtre les états actifs
```cpp
if (conn.state != component::connection_state::CONNECTED &&
    conn.state != component::connection_state::CONNECTING)
    continue;
```
- Vérifie les timeouts pour `CONNECTED` et `CONNECTING`

**Ligne 105-116** : Détection et action
```cpp
conn.timeout_timer += delta_time;

if (conn.timeout_timer >= conn.timeout_threshold) {
    std::cerr << "[Timeout] Connection timed out: "
              << conn.ip_address << ":" << conn.port << std::endl;

    conn.state = component::connection_state::DISCONNECTED;

    // TODO: Notify game logic of disconnection
    // Could trigger an event or callback here
}
```
- Marque la connexion comme déconnectée
- Possibilité d'envoyer un événement au reste du jeu

#### `connection_state_system()` - Ligne 120-163

**Rôle** : Gère les transitions d'état et le nettoyage.

**Ligne 124** : Vecteur pour entités à détruire
```cpp
std::vector<Entity> to_destroy;
```

**Ligne 135-155** : Machine à états
```cpp
switch (conn.state) {
    case component::connection_state::CONNECTING:
        // TODO: Check if connection handshake is complete
        break;

    case component::connection_state::CONNECTED:
        // Connection is active, nothing to do
        break;

    case component::connection_state::DISCONNECTING:
        // TODO: Send final disconnect message
        conn.state = component::connection_state::DISCONNECTED;
        break;

    case component::connection_state::DISCONNECTED:
        to_destroy.push_back(Entity(i));  // Marquer pour destruction
        break;
}
```
- Gère les transitions entre états
- Collecte les entités déconnectées

**Ligne 158-161** : Destruction des entités
```cpp
for (Entity entity : to_destroy) {
    registry.kill_entity(entity);  // Supprime l'entité du registre ECS
}
```
- Nettoie les entités déconnectées

**Diagramme de la gestion de connexion** :
```
┌──────────────────────────────────────────────────────────┐
│          GESTION DE CONNEXION (60 FPS)                   │
└──────────────────────────────────────────────────────────┘

Frame N:
  timeout_timer = 0.0s
  last_heartbeat = 0.0s
        │
        ▼
Frame N+1 (delta = 0.016s):
  timeout_timer = 0.016s
  last_heartbeat = 0.016s
        │
        ▼
Frame N+60 (delta = 0.016s, total = 1.0s):
  timeout_timer = 1.0s
  last_heartbeat = 1.0s  ──▶ SEND HEARTBEAT ──▶ Reset to 0.0s
        │
        ▼
Frame N+600 (total = 10.0s, no packet received):
  timeout_timer = 10.0s  ──▶ TIMEOUT ──▶ DISCONNECTED
```

---

### 3. `net_transport.hpp/cpp` - Transport UDP avec Asio

**Rôle** : Couche de transport réseau (envoi/réception UDP).

#### Classe `AsioUdpSocket`

##### Constructeur - Ligne 17-27

```cpp
AsioUdpSocket::AsioUdpSocket(asio::io_context& io_context, uint16_t port)
    : io_context_(io_context)
    , socket_(io_context, asio::ip::udp::endpoint(asio::ip::udp::v4(), port))
{
    socket_.non_blocking(true);  // Mode non-bloquant

    if (port > 0) {
        std::cout << "[Transport] Asio socket bound to port " << port << std::endl;
    }
}
```

**Explication ligne par ligne** :

- **Ligne 17** : Prend un `io_context` (gestionnaire Asio) et un port
- **Ligne 18** : Stocke la référence au `io_context`
- **Ligne 19** : Crée le socket UDP
  - `asio::ip::udp::endpoint(asio::ip::udp::v4(), port)` : endpoint IPv4 sur le port spécifié
  - `port = 0` : le système choisit un port libre (client)
  - `port > 0` : bind explicite (serveur)
- **Ligne 22** : Mode non-bloquant
  - Les opérations retournent immédiatement (pas d'attente)
  - `send()` et `receive()` retournent 0 si aucune donnée disponible

##### `send()` - Ligne 33-62

```cpp
ssize_t AsioUdpSocket::send(const uint8_t* data, size_t size,
                             const std::string& ip_address, uint16_t port) {
    try {
        asio::ip::udp::endpoint destination(
            asio::ip::address::from_string(ip_address),
            port
        );
```

**Ligne 35-38** : Création de l'endpoint destination
- `asio::ip::address::from_string(ip_address)` : Convertit "127.0.0.1" en objet adresse
- `port` : Port de destination

**Ligne 40-46** : Envoi du paquet
```cpp
asio::error_code ec;
size_t bytes_sent = socket_.send_to(
    asio::buffer(data, size),  // Buffer de données
    destination,               // Destination
    0,                         // Flags (0 = aucun)
    ec                         // Code d'erreur
);
```
- `asio::buffer(data, size)` : Crée un buffer Asio depuis les données brutes
- `send_to()` : Envoi UDP vers la destination
- `ec` : Capture l'erreur éventuelle

**Ligne 48-55** : Gestion des erreurs
```cpp
if (ec) {
    if (ec == asio::error::would_block) {
        // Non-blocking socket would block, try again later
        return 0;  // Pas d'erreur, juste pas prêt
    }
    std::cerr << "[Transport] Asio send error: " << ec.message() << std::endl;
    return -1;  // Erreur réelle
}
```
- `would_block` : Socket non-bloquant n'est pas prêt → retourne 0 (réessayer plus tard)
- Autre erreur → retourne -1

**Ligne 57** : Succès
```cpp
return static_cast<ssize_t>(bytes_sent);
```

**Ligne 58-61** : Gestion des exceptions
```cpp
} catch (const std::exception& e) {
    std::cerr << "[Transport] Asio send exception: " << e.what() << std::endl;
    return -1;
}
```

##### `receive()` - Ligne 64-95

```cpp
ssize_t AsioUdpSocket::receive(uint8_t* buffer, size_t buffer_size,
                                std::string& sender_ip, uint16_t& sender_port) {
    try {
        asio::ip::udp::endpoint sender_endpoint;
        asio::error_code ec;
```

**Ligne 66** : Endpoint pour stocker l'adresse de l'expéditeur

**Ligne 69-74** : Réception du paquet
```cpp
size_t bytes_received = socket_.receive_from(
    asio::buffer(buffer, buffer_size),  // Buffer de réception
    sender_endpoint,                    // Output: adresse de l'expéditeur
    0,                                  // Flags
    ec                                  // Code d'erreur
);
```
- `receive_from()` : Reçoit un paquet UDP
- `sender_endpoint` : Rempli avec l'adresse de l'expéditeur

**Ligne 76-83** : Gestion des erreurs
```cpp
if (ec) {
    if (ec == asio::error::would_block) {
        // No data available (non-blocking)
        return 0;
    }
    std::cerr << "[Transport] Asio receive error: " << ec.message() << std::endl;
    return -1;
}
```

**Ligne 85-88** : Extraction des infos de l'expéditeur
```cpp
if (bytes_received > 0) {
    sender_ip = sender_endpoint.address().to_string();  // IP en string
    sender_port = sender_endpoint.port();               // Port
}
```

##### `close()` - Ligne 101-111

```cpp
void AsioUdpSocket::close() {
    if (socket_.is_open()) {
        asio::error_code ec;
        socket_.close(ec);
        if (ec) {
            std::cerr << "[Transport] Error closing socket: " << ec.message() << std::endl;
        } else {
            std::cout << "[Transport] Asio socket closed" << std::endl;
        }
    }
}
```
- Vérifie si le socket est ouvert
- Ferme avec gestion d'erreur

#### `packet_send_system()` - Ligne 131-185

**Rôle** : Traite la file d'envoi et envoie les paquets via UDP.

**Ligne 141-147** : Itération sur les files de paquets
```cpp
for (size_t i = 0; i < packet_queues.size(); i++) {
    auto& queue_opt = packet_queues[i];

    if (!queue_opt || queue_opt->outgoing.empty())  // Pas de file ou vide
        continue;

    auto& queue = *queue_opt;
```

**Ligne 149-153** : Récupération de la connexion
```cpp
if (i >= connections.size() || !connections[i]) {
    std::cerr << "[Transport] No connection for entity " << i << std::endl;
    continue;
}

auto& conn = *connections[i];
```
- Vérifie que l'entité a un composant `net_connection`
- Nécessaire pour connaître l'IP et le port de destination

**Ligne 158-171** : Envoi de tous les paquets sortants
```cpp
while (!queue.outgoing.empty()) {
    component::packet pkt = queue.outgoing.front();  // Premier paquet FIFO
    queue.outgoing.erase(queue.outgoing.begin());    // Supprime de la file

    if (pkt.data.empty())  // Paquet vide, ignorer
        continue;

    ssize_t bytes_sent = socket.send(
        pkt.data.data(),    // Pointeur vers les données
        pkt.data.size(),    // Taille
        conn.ip_address,    // IP destination
        conn.port           // Port destination
    );
```
- Traite tous les paquets en attente
- FIFO : First In, First Out

**Ligne 173-182** : Logging
```cpp
if (bytes_sent > 0) {
    #ifdef DEBUG_NETWORK
    std::cout << "[Transport] Sent " << bytes_sent << " bytes to "
              << conn.ip_address << ":" << conn.port << std::endl;
    #endif
} else if (bytes_sent < 0) {
    std::cerr << "[Transport] Failed to send packet to "
              << conn.ip_address << ":" << conn.port << std::endl;
}
```

#### `packet_receive_system()` - Ligne 187-256

**Rôle** : Reçoit les paquets UDP et les ajoute aux files d'entrée.

**Ligne 197-198** : Buffer de réception
```cpp
const size_t BUFFER_SIZE = 4096;  // 4 Ko
uint8_t buffer[BUFFER_SIZE];
```
- Taille maximale d'un paquet UDP

**Ligne 201-213** : Boucle de réception
```cpp
while (true) {
    std::string sender_ip;
    uint16_t sender_port;

    ssize_t bytes_received = socket.receive(
        buffer,
        BUFFER_SIZE,
        sender_ip,
        sender_port
    );

    if (bytes_received <= 0)
        break;  // Plus de paquets disponibles
```
- Boucle jusqu'à ce qu'il n'y ait plus de paquets
- Mode non-bloquant : `receive()` retourne 0 si rien disponible

**Ligne 216-223** : Recherche de la connexion correspondante
```cpp
size_t connection_index = static_cast<size_t>(-1);  // Invalide
for (size_t i = 0; i < connections.size(); i++) {
    auto& conn_opt = connections[i];
    if (conn_opt &&
        conn_opt->ip_address == sender_ip &&
        conn_opt->port == sender_port) {
        connection_index = i;
        break;
    }
}
```
- Cherche l'entité correspondant à l'expéditeur (IP + port)
- `static_cast<size_t>(-1)` : Valeur invalide (max de `size_t`)

**Ligne 225-231** : Source inconnue
```cpp
if (connection_index == static_cast<size_t>(-1)) {
    #ifdef DEBUG_NETWORK
    std::cout << "[Transport] Received packet from unknown source: "
              << sender_ip << ":" << sender_port << std::endl;
    #endif
    continue;  // Ignorer le paquet
}
```
- Paquet d'une source non enregistrée → ignoré

**Ligne 234-236** : Création du paquet
```cpp
component::packet pkt;
pkt.data.assign(buffer, buffer + bytes_received);  // Copie les données
pkt.timestamp = 0; // TODO: Get actual timestamp
```
- `assign()` : Copie les octets du buffer vers `vector<uint8_t>`

**Ligne 238-247** : Ajout à la file d'entrée
```cpp
if (packet_queues[connection_index]) {
    // Add to incoming queue
    if (packet_queues[connection_index]->incoming.size() <
        packet_queues[connection_index]->max_queue_size) {
        packet_queues[connection_index]->incoming.push_back(pkt);
    }

    // Reset connection timeout timer
    if (connections[connection_index]) {
        connections[connection_index]->timeout_timer = 0.0f;  // Reset timeout
    }
```
- Vérifie que la file n'est pas pleine (`max_queue_size`)
- **Important** : Reset le timer de timeout (paquet reçu = connexion active)

**Diagramme du flux de transport** :
```
┌─────────────────────────────────────────────────────────────┐
│                  FLUX DE TRANSPORT UDP                      │
└─────────────────────────────────────────────────────────────┘

ENVOI (packet_send_system):
┌──────────────┐      ┌──────────────┐      ┌──────────────┐
│ Outgoing     │─────▶│ AsioUdpSocket│─────▶│   NETWORK    │
│ Queue        │ send()│  .send()     │ UDP  │   (Internet) │
│ [pkt1, pkt2] │      │              │      │              │
└──────────────┘      └──────────────┘      └──────────────┘

RÉCEPTION (packet_receive_system):
┌──────────────┐      ┌──────────────┐      ┌──────────────┐
│   NETWORK    │─────▶│ AsioUdpSocket│─────▶│ Incoming     │
│   (Internet) │ UDP  │  .receive()  │ push()│ Queue        │
│              │      │              │      │ [pkt3, pkt4] │
└──────────────┘      └──────────────┘      └──────────────┘
                             │
                             ▼
                    Reset timeout_timer = 0.0f
```

---

## Diagrammes

### Diagramme de Séquence : Client-Server Communication

```
CLIENT                    NETWORK                    SERVER
  │                          │                          │
  │ 1. Capture Input         │                          │
  │──────────────▶           │                          │
  │                          │                          │
  │ 2. Client Prediction     │                          │
  │   (immediate movement)   │                          │
  │                          │                          │
  │ 3. Send Input Packet     │                          │
  │─────────────────────────▶│──────────────────────────▶│
  │                          │                          │
  │                          │    4. Process Input      │
  │                          │    5. Update Simulation  │
  │                          │    6. Validate State     │
  │                          │                          │
  │◀─────────────────────────│◀──────────────────────────│
  │ 7. Receive State Update  │                          │
  │                          │                          │
  │ 8. Server Reconciliation │                          │
  │    (compare predicted    │                          │
  │     vs authoritative)    │                          │
  │                          │                          │
  │ 9. Apply Correction      │                          │
  │    (if needed)           │                          │
  │                          │                          │
```

### Diagramme de Classe : Composants Réseau

```
┌─────────────────────┐
│  net_network_id     │
├─────────────────────┤
│ + id: uint32_t      │
│ + server_owned: bool│
└─────────────────────┘
          │
          │ HAS-A
          ▼
┌─────────────────────┐         ┌─────────────────────┐
│  net_connection     │         │ net_client_owner    │
├─────────────────────┤         ├─────────────────────┤
│ + ip_address: str   │         │ + client_id: uint32 │
│ + port: uint16      │         │ + has_authority:bool│
│ + state: enum       │         │ + input_enabled:bool│
│ + timeout_timer     │         └─────────────────────┘
│ + last_heartbeat    │                   │
└─────────────────────┘                   │ OPTIONAL
          │                               ▼
          │                     ┌─────────────────────┐
          │                     │ net_input_buffer    │
          ▼                     ├─────────────────────┤
┌─────────────────────┐         │ + pending_inputs    │
│ net_packet_queue    │         │ + history           │
├─────────────────────┤         │ + max_history_size  │
│ + outgoing: vector  │         └─────────────────────┘
│ + incoming: vector  │
│ + max_queue_size    │
└─────────────────────┘
          │
          │ CONTAINS
          ▼
┌─────────────────────┐
│      packet         │
├─────────────────────┤
│ + sequence: uint32  │
│ + timestamp: uint64 │
│ + data: vector<u8>  │
│ + reliable: bool    │
│ + retry_count: u8   │
└─────────────────────┘
```

### Diagramme de Flux : Client-Side Prediction

```
┌───────────────────────────────────────────────────────────┐
│             CLIENT-SIDE PREDICTION FLOW                   │
└───────────────────────────────────────────────────────────┘

TICK 100: Input Captured
│
├─▶ Predict Movement Locally
│   predicted_position = current_pos + velocity * dt
│   predicted_state.prediction_tick = 100
│
├─▶ Apply Immediately (no lag)
│   visual_position = predicted_position
│
└─▶ Send Input to Server
    ┌───────────────────┐
    │ seq: 100          │
    │ input: UP + FIRE  │
    │ timestamp: 12345  │
    └───────────────────┘
            │
            │ NETWORK LATENCY (50ms)
            ▼
    SERVER receives at TICK 103
    │
    ├─▶ Process Input
    │   server_position = simulate(input)
    │
    └─▶ Send State Update
        ┌───────────────────┐
        │ tick: 103         │
        │ position: (x, y)  │
        │ ack_seq: 100      │
        └───────────────────┘
                │
                │ NETWORK LATENCY (50ms)
                ▼
        CLIENT receives at TICK 106
        │
        └─▶ Server Reconciliation
            │
            ├─ Compare: predicted_pos (tick 100) vs server_pos (tick 103)
            │
            ├─ IF mismatch > threshold:
            │   │
            │   ├─ Rewind to server state (tick 103)
            │   ├─ Re-simulate inputs 101, 102, 103, 104, 105, 106
            │   └─ Apply corrected position
            │
            └─ ELSE:
                └─ Keep predicted position (correct prediction!)
```

### Diagramme d'Architecture : Systèmes ECS

```
┌────────────────────────────────────────────────────────────┐
│                   GAME LOOP (60 FPS)                       │
└────────────────────────────────────────────────────────────┘
                          │
                          ▼
      ┌──────────────────────────────────────┐
      │   1. Input Capture System            │
      │      (keyboard, mouse)               │
      └──────────────────┬───────────────────┘
                         │
                         ▼
      ┌──────────────────────────────────────┐
      │   2. Client Prediction System        │
      │      (if has_authority)              │
      └──────────────────┬───────────────────┘
                         │
                         ▼
      ┌──────────────────────────────────────┐
      │   3. Packet Serialization System     │
      │      (encode data)                   │
      └──────────────────┬───────────────────┘
                         │
                         ▼
      ┌──────────────────────────────────────┐
      │   4. Packet Send System              │
      │      (outgoing queue → UDP)          │
      └──────────────────┬───────────────────┘
                         │
                ┌────────┴────────┐
                │                 │
                ▼                 ▼
    ┌─────────────────┐   ┌─────────────────┐
    │ Heartbeat System│   │ Packet Receive  │
    │ (keep-alive)    │   │ System (UDP→in) │
    └─────────────────┘   └────────┬────────┘
                                   │
                                   ▼
                ┌──────────────────────────────────────┐
                │   5. Packet Deserialization System   │
                │      (decode data)                   │
                └──────────────────┬───────────────────┘
                                   │
                                   ▼
                ┌──────────────────────────────────────┐
                │   6. Server Reconciliation System    │
                │      (compare predicted vs actual)   │
                └──────────────────┬───────────────────┘
                                   │
                                   ▼
                ┌──────────────────────────────────────┐
                │   7. Interpolation System            │
                │      (smooth movement)               │
                └──────────────────┬───────────────────┘
                                   │
                                   ▼
                ┌──────────────────────────────────────┐
                │   8. Timeout Detection System        │
                │      (check disconnections)          │
                └──────────────────┬───────────────────┘
                                   │
                                   ▼
                ┌──────────────────────────────────────┐
                │   9. Connection State System         │
                │      (state transitions, cleanup)    │
                └──────────────────────────────────────┘
```

---

## Flux de Données

### Exemple Complet : Envoi d'une Position

#### Étape 1 : Préparation des Données (Client)

```cpp
// 1. Joueur bouge (input system)
player_position.x += 5.0f;
player_position.y += 3.0f;

// 2. Marquer le transform comme dirty
auto& transform = registry.get_component<net_transform>(player);
transform.pos = player_position;
transform.is_dirty = true;

// 3. Prédiction client
auto& predicted = registry.get_component<net_predicted_state>(player);
predicted.predicted_position = player_position;
predicted.prediction_tick = current_tick;
```

#### Étape 2 : Sérialisation

```cpp
// 4. Créer un sérialiseur
PacketSerializer serializer;

// 5. Écrire l'en-tête
serializer.write_uint8(MSG_PLAYER_MOVE);  // Type de message
serializer.write_uint32(player_network_id); // ID du joueur
serializer.write_uint32(current_tick);      // Tick

// 6. Écrire la position
serializer.write_position(transform.pos);   // 8 octets (2 floats)

// 7. Écrire la vélocité
serializer.write_velocity(transform.vel);   // 8 octets

// 8. Récupérer les données binaires
std::vector<uint8_t> data = serializer.get_data();

// Résultat binaire (exemple) :
// [0x01, 0x01, 0x00, 0x00, 0x00, 0x64, 0x00, 0x00, 0x00,
//  0x00, 0x00, 0xA0, 0x40, 0x00, 0x00, 0x40, 0x40, ...]
//  ↑      ↑─────ID────────↑  ↑─────TICK───────↑  ↑──POS X──↑
//  Type
```

#### Étape 3 : Création du Paquet

```cpp
// 9. Créer un paquet
component::packet pkt;
pkt.sequence = next_sequence++;
pkt.timestamp = current_time_ms();
pkt.data = serializer.get_data();
pkt.reliable = false;  // UDP non fiable
pkt.retry_count = 0;

// 10. Ajouter à la file d'envoi
auto& queue = registry.get_component<net_packet_queue>(connection_entity);
queue.outgoing.push_back(pkt);
```

#### Étape 4 : Envoi UDP (Packet Send System)

```cpp
// 11. Le système packet_send_system() traite la file
auto& conn = registry.get_component<net_connection>(connection_entity);

ssize_t bytes_sent = socket.send(
    pkt.data.data(),    // Pointeur vers données binaires
    pkt.data.size(),    // Taille : 17 octets
    conn.ip_address,    // "127.0.0.1"
    conn.port           // 4242
);

// 12. Paquet envoyé sur le réseau !
```

#### Étape 5 : Réception UDP (Serveur)

```cpp
// 13. Le serveur reçoit via packet_receive_system()
uint8_t buffer[4096];
std::string sender_ip;
uint16_t sender_port;

ssize_t bytes = socket.receive(buffer, 4096, sender_ip, sender_port);

// 14. Créer un paquet
component::packet received_pkt;
received_pkt.data.assign(buffer, buffer + bytes);
received_pkt.timestamp = current_time_ms();

// 15. Ajouter à la file d'entrée
server_queue.incoming.push_back(received_pkt);
```

#### Étape 6 : Désérialisation (Serveur)

```cpp
// 16. Créer un désérialiseur
PacketDeserializer deserializer(received_pkt.data);

// 17. Lire l'en-tête
uint8_t msg_type = deserializer.read_uint8();
uint32_t player_id = deserializer.read_uint32();
uint32_t tick = deserializer.read_uint32();

// 18. Lire la position
position pos = deserializer.read_position();

// 19. Lire la vélocité
velocity vel = deserializer.read_velocity();

// Résultat :
// msg_type = 0x01 (MSG_PLAYER_MOVE)
// player_id = 1
// tick = 100
// pos = {5.0f, 3.0f}
// vel = {1.0f, 0.5f}
```

#### Étape 7 : Traitement (Serveur)

```cpp
// 20. Trouver l'entité joueur
Entity player = find_entity_by_network_id(player_id);

// 21. Mettre à jour la position
auto& server_transform = registry.get_component<net_transform>(player);
server_transform.pos = pos;
server_transform.vel = vel;

// 22. Valider le mouvement (anti-cheat)
if (!is_valid_move(pos, vel, delta_time)) {
    // Position invalide, rejeter
    return;
}

// 23. Envoyer la confirmation aux autres clients
broadcast_player_state(player, pos, vel, tick);
```

#### Étape 8 : Réconciliation (Client)

```cpp
// 24. Le client reçoit la confirmation du serveur
position server_pos = deserializer.read_position();
uint32_t server_tick = deserializer.read_uint32();

// 25. Comparer avec la prédiction
auto& predicted = registry.get_component<net_predicted_state>(player);

float error = distance(predicted.predicted_position, server_pos);

// 26. Si erreur > seuil, corriger
if (error > 0.5f) {
    // Réinitialiser à la position serveur
    transform.pos = server_pos;

    // Re-simuler les inputs depuis server_tick
    for (auto& input : input_buffer.history) {
        if (input.sequence_number > server_tick) {
            simulate_input(input, transform);
        }
    }
}

// 27. Nettoyer l'historique
input_buffer.history.erase(
    std::remove_if(input_buffer.history.begin(),
                   input_buffer.history.end(),
                   [server_tick](const auto& input) {
                       return input.sequence_number <= server_tick;
                   }),
    input_buffer.history.end()
);
```

---

## Résumé des Responsabilités

### Composants (Données)
- `net_network_id` : Identité réseau unique
- `net_connection` : État de connexion (IP, port, timeouts)
- `net_packet_queue` : Files d'entrée/sortie de paquets
- `net_transform` : Transform synchronisé (position, vélocité, rotation)
- `net_timestamp` : Synchronisation temporelle (tick, last_update)
- `net_client_owner` : Propriété client (client_id, authority)
- `net_input_buffer` : Buffer et historique d'inputs
- `net_network_input` : Structure d'input (sequence, state, timestamp)
- `net_predicted_state` : État prédit par le client
- `net_interpolation_state` : Interpolation de mouvement

### Systèmes (Logique)

#### Sérialisation (`net_serialization.cpp`)
- `PacketSerializer` : Encode les données en binaire
- `PacketDeserializer` : Décode les données binaires

#### Gestion de Connexion (`net_connection_management.cpp`)
- `connection_management_system()` : Orchestrateur principal
- `heartbeat_system()` : Envoi de heartbeats périodiques
- `timeout_detection_system()` : Détection de timeouts
- `connection_state_system()` : Transitions d'état et nettoyage

#### Transport (`net_transport.cpp`)
- `AsioUdpSocket` : Wrapper UDP Asio
- `packet_send_system()` : Envoi de paquets UDP
- `packet_receive_system()` : Réception de paquets UDP

---

## Conventions de Codage

### Nommage
- **Composants** : `net_*` (ex: `net_connection`)
- **Systèmes** : `*_system` (ex: `heartbeat_system`)
- **Classes utilitaires** : PascalCase (ex: `PacketSerializer`)
- **Variables** : snake_case (ex: `timeout_timer`)
- **Constantes** : UPPER_CASE (ex: `MAX_QUEUE_SIZE`)

### Organisation
- **Composants** : `engine/components/include/net_*.hpp`
- **Systèmes headers** : `engine/systems/include/net_*.hpp`
- **Systèmes implémentation** : `engine/systems/src/net_*.cpp`

### Patterns
- **ECS** : Séparation stricte données (composants) / logique (systèmes)
- **Sparse Array** : Stockage efficace des composants
- **Non-blocking I/O** : Asio en mode non-bloquant
- **Little-endian** : Format de sérialisation uniforme

---

## Glossary / Glossaire

- **ECS** : Entity Component System (architecture de données)
- **UDP** : User Datagram Protocol (protocole non fiable, rapide)
- **TCP** : Transmission Control Protocol (protocole fiable, plus lent)
- **RTT** : Round Trip Time (temps aller-retour)
- **Tick** : Unité de simulation (généralement 1/60s ou 1/20s)
- **Heartbeat** : Paquet keep-alive pour maintenir la connexion
- **Timeout** : Délai max sans communication avant déconnexion
- **Client-side prediction** : Prédiction locale du mouvement
- **Server reconciliation** : Correction de la prédiction par le serveur
- **Interpolation** : Lissage du mouvement entre deux positions
- **Serialization** : Conversion données → binaire
- **Deserialization** : Conversion binaire → données
- **Little-endian** : Octet de poids faible en premier
- **Sparse array** : Tableau avec indices non contigus
- **Authority** : Qui a le contrôle d'une entité
- **Authoritative** : Version serveur faisant autorité
- **ACK** : Acknowledgement (accusé de réception)
- **Sequence number** : Numéro d'ordre des paquets

---

## Pour Aller Plus Loin

### Optimisations Possibles
1. **Delta compression** : Envoyer seulement les changements
2. **Packet bundling** : Regrouper plusieurs messages par paquet
3. **Interest management** : Filtrer les entités par distance
4. **Priority system** : Ordonner les updates par importance
5. **Lag compensation** : Rewinding pour hit detection

### Fonctionnalités à Implémenter
1. **Reliable UDP** : Système d'ACK et retransmission
2. **Packet encryption** : Sécurité (TLS/DTLS)
3. **Connection handshake** : Authentification
4. **Network metrics** : Latency, packet loss, bandwidth
5. **Replay system** : Enregistrement et lecture

---

**Auteur** : Système ECS R-Type
**Dernière mise à jour** : 2025-12-02
**Version** : 1.0
