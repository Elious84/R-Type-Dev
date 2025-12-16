# 🎮 Guide Client-Serveur R-Type : EXPLIQUÉ SIMPLEMENT

> **Pour comprendre une fois pour toutes comment ça marche !**

---

## 📚 Table des Matières

1. [C'est quoi un Client et un Serveur ?](#cest-quoi-un-client-et-un-serveur-)
2. [Les Composants Réseau : Les LEGO du Réseau](#les-composants-réseau--les-lego-du-réseau)
3. [Les Systèmes Réseau : Les Ouvriers qui Travaillent](#les-systèmes-réseau--les-ouvriers-qui-travaillent)
4. [Qui Utilise Quoi : Client vs Serveur](#qui-utilise-quoi--client-vs-serveur)
5. [Comment Configurer le Serveur](#comment-configurer-le-serveur)
6. [Comment Configurer le Client](#comment-configurer-le-client)
7. [Communication Client-Serveur : Pas à Pas](#communication-client-serveur--pas-à-pas)
8. [Exemples de Code Complets](#exemples-de-code-complets)
9. [Schémas Récapitulatifs](#schémas-récapitulatifs)
10. [FAQ : Questions/Réponses](#faq--questionsréponses)

---

## C'est quoi un Client et un Serveur ? 🤔

### Imagine un Restaurant 🍕

- **Le SERVEUR** = La cuisine du restaurant
  - Il prépare TOUS les plats
  - Il décide ce qui est autorisé ou pas
  - Il connaît TOUTE la vérité (où sont les ennemis, les scores, etc.)
  - Il envoie les plats (les données) aux clients

- **Le CLIENT** = Les personnes assises à table
  - Ils commandent ce qu'ils veulent (envoient leurs inputs)
  - Ils reçoivent leurs plats (reçoivent les données du serveur)
  - Ils peuvent avoir PLUSIEURS clients à différentes tables
  - Chaque client voit son propre écran de jeu

### Dans R-Type

```
┌─────────────────────────────────────────────────────────────┐
│                         SERVEUR                             │
│  (1 seul, il gère TOUT le jeu)                             │
│                                                             │
│  • Simule TOUS les ennemis                                  │
│  • Vérifie les collisions                                   │
│  • Décide qui gagne/perd                                    │
│  • Envoie les positions à tout le monde                     │
└──────────────┬──────────────────────────────┬───────────────┘
               │                              │
               ▼                              ▼
    ┌──────────────────┐          ┌──────────────────┐
    │   CLIENT 1       │          │   CLIENT 2       │
    │  (Joueur 1)      │          │  (Joueur 2)      │
    │                  │          │                  │
    │  • Affiche le jeu│          │  • Affiche le jeu│
    │  • Envoie inputs │          │  • Envoie inputs │
    │  • Prédit mouvmt │          │  • Prédit mouvmt │
    └──────────────────┘          └──────────────────┘
```

---

## Les Composants Réseau : Les LEGO du Réseau 🧱

### Qu'est-ce qu'un Composant ?

Un **composant** = une **pièce de LEGO** qu'on attache à une entité (un objet du jeu).

C'est juste des **données** (pas de logique). Comme des étiquettes sur des boîtes.

---

### 🔑 Composant 1 : `net_network_id`

**Fichier** : `engine/components/include/net_networkId.hpp`

**C'est quoi ?** = Une **carte d'identité** pour chaque objet du jeu.

```cpp
struct net_network_id {
    uint32_t id = 0;              // Numéro unique (comme un numéro de téléphone)
    bool server_owned = true;     // true = serveur contrôle, false = client contrôle
};
```

**Exemple concret** :
```cpp
// Créer un joueur (contrôlé par le client)
Entity player = registry.spawn_entity();
registry.add_component<net_network_id>(player, {1, false});
// ↑ ID = 1, server_owned = false (le client contrôle)

// Créer un ennemi (contrôlé par le serveur)
Entity enemy = registry.spawn_entity();
registry.add_component<net_network_id>(enemy, {1000, true});
// ↑ ID = 1000, server_owned = true (le serveur contrôle)
```

**Règles des ID** :
- `0` = invalide (pas d'ID)
- `1 à 999` = entités contrôlées par les clients (joueurs)
- `1000+` = entités contrôlées par le serveur (ennemis, projectiles)

---

### 🔌 Composant 2 : `net_connection`

**Fichier** : `engine/components/include/net_connection.hpp`

**C'est quoi ?** = Les **informations de connexion** (IP, port, état).

```cpp
struct net_connection {
    std::string ip_address = "0.0.0.0";   // Adresse IP (ex: "127.0.0.1")
    uint16_t port = 0;                     // Port (ex: 4242)
    connection_state state = DISCONNECTED; // État de la connexion
    float timeout_timer = 0.0f;            // Temps sans réponse
    float timeout_threshold = 10.0f;       // Temps max avant déco (10 secondes)
    float last_heartbeat = 0.0f;           // Dernier "je suis vivant"
    float heartbeat_interval = 1.0f;       // Fréquence des "je suis vivant" (1 sec)
};
```

**États possibles** :
```cpp
enum class connection_state {
    DISCONNECTED,   // Pas connecté
    CONNECTING,     // En train de se connecter
    CONNECTED,      // Connecté !
    DISCONNECTING   // En train de se déconnecter
};
```

**Exemple** :
```cpp
// Le client crée une connexion vers le serveur
Entity server_connection = registry.spawn_entity();
registry.add_component<net_connection>(server_connection, {
    "127.0.0.1",                      // IP du serveur
    4242,                             // Port du serveur
    connection_state::CONNECTING      // En cours de connexion
});
```

---

### 📦 Composant 3 : `net_packet_queue`

**Fichier** : `engine/components/include/net_packet.hpp`

**C'est quoi ?** = Deux **files d'attente** pour les paquets (un paquet = un message réseau).

```cpp
struct net_packet_queue {
    std::vector<packet> outgoing;    // Paquets à ENVOYER
    std::vector<packet> incoming;    // Paquets REÇUS
    size_t max_queue_size = 256;     // Taille max de la file
};

struct packet {
    uint32_t sequence = 0;              // Numéro d'ordre
    uint64_t timestamp = 0;             // Horodatage (quand envoyé)
    std::vector<uint8_t> data;          // Les données (en binaire)
    bool reliable = false;              // Besoin de confirmation ?
    uint8_t retry_count = 0;            // Nombre de tentatives
};
```

**Analogie** :
- `outgoing` = La boîte aux lettres de l'expéditeur (ce que je veux envoyer)
- `incoming` = La boîte aux lettres du destinataire (ce que j'ai reçu)

**Exemple** :
```cpp
// Ajouter une file de paquets à la connexion
registry.add_component<net_packet_queue>(server_connection);
```

---

### 📍 Composant 4 : `net_transform`

**Fichier** : `engine/components/include/net_transform.hpp`

**C'est quoi ?** = La **position et mouvement** d'un objet, synchronisée sur le réseau.

```cpp
struct net_transform {
    position pos = {0.0f, 0.0f};    // Position (x, y)
    velocity vel = {0.0f, 0.0f};    // Vitesse (x, y)
    float rotation = 0.0f;          // Rotation en degrés
    bool is_dirty = false;          // true = a changé, faut l'envoyer
};
```

**Exemple** :
```cpp
// Le joueur bouge
auto& transform = registry.get_component<net_transform>(player);
transform.pos.x += 10.0f;
transform.is_dirty = true;  // Marquer comme "à synchroniser"
```

---

### ⏱️ Composant 5 : `net_timestamp`

**Fichier** : `engine/components/include/net_timestamp.hpp`

**C'est quoi ?** = L'**horloge** pour synchroniser client et serveur.

```cpp
struct net_timestamp {
    uint64_t last_update = 0;    // Dernière mise à jour (millisecondes)
    uint32_t tick = 0;           // Numéro de tick (étape de simulation)
};
```

**Exemple** :
```cpp
registry.add_component<net_timestamp>(player);
```

---

### 👤 Composant 6 : `net_client_owner`

**Fichier** : `engine/components/include/net_clientowner.hpp`

**C'est quoi ?** = Indique **quel client possède** cette entité.

**⚠️ IMPORTANT** : Seulement pour les entités **contrôlées par un joueur** (pas les ennemis) !

```cpp
struct net_client_owner {
    uint32_t client_id = 0;          // ID du client propriétaire
    bool has_authority = false;      // Peut prédire les mouvements ?
    bool input_enabled = true;       // Peut recevoir des inputs ?
};
```

**Exemple** :
```cpp
// Le serveur dit : "Cette entité appartient au client 42"
registry.add_component<net_client_owner>(player, {
    42,      // client_id = 42
    true,    // has_authority = true (client peut prédire)
    true     // input_enabled = true (peut bouger)
});
```

---

### 🎮 Composant 7 : `net_input_buffer`

**Fichier** : `engine/components/include/net_input_buffer.hpp`

**C'est quoi ?** = Stocke les **actions du joueur** (haut, bas, tir, etc.).

```cpp
struct net_input_buffer {
    std::queue<net_network_input> pending_inputs;  // Inputs pas encore envoyés
    std::vector<net_network_input> history;        // Historique des inputs envoyés
    size_t max_history_size = 128;                 // Taille max de l'historique
};
```

**Exemple** :
```cpp
registry.add_component<net_input_buffer>(player);
```

---

### 🕹️ Composant 8 : `net_network_input`

**Fichier** : `engine/components/include/net_network_input.hpp`

**C'est quoi ?** = Un **input précis** (une action du joueur).

```cpp
struct input_state {
    uint8_t flags = 0;       // Bits pour chaque touche
    float analog_x = 0.0f;   // Axe X du joystick
    float analog_y = 0.0f;   // Axe Y du joystick

    // Masques de bits
    static constexpr uint8_t UP     = 1 << 0;  // 0b00000001
    static constexpr uint8_t DOWN   = 1 << 1;  // 0b00000010
    static constexpr uint8_t LEFT   = 1 << 2;  // 0b00000100
    static constexpr uint8_t RIGHT  = 1 << 3;  // 0b00001000
    static constexpr uint8_t FIRE   = 1 << 4;  // 0b00010000
    static constexpr uint8_t SPECIAL = 1 << 5; // 0b00100000
};

struct net_network_input {
    uint32_t sequence_number = 0;   // Numéro d'ordre
    uint64_t timestamp = 0;         // Quand l'input a été fait
    input_state state;              // L'état des touches
    bool acknowledged = false;      // Le serveur a confirmé ?
};
```

**Exemple** :
```cpp
// Créer un input : joueur appuie sur HAUT + TIR
net_network_input input;
input.sequence_number = 100;
input.timestamp = get_current_time_ms();
input.state.flags = input_state::UP | input_state::FIRE;  // Combinaison
input.acknowledged = false;
```

---

### 🔮 Composant 9 : `net_predicted_state`

**Fichier** : `engine/components/include/net_predicted_state.hpp`

**C'est quoi ?** = La **prédiction** du client (où il pense être avant que le serveur confirme).

```cpp
struct net_predicted_state {
    position predicted_position = {0.0f, 0.0f};  // Position prédite
    velocity predicted_velocity = {0.0f, 0.0f};  // Vitesse prédite
    uint32_t prediction_tick = 0;                // À quel tick ?
};
```

**Pourquoi ?** Pour que le jeu soit fluide ! Le client ne veut pas attendre 50ms pour bouger.

**Exemple** :
```cpp
registry.add_component<net_predicted_state>(player);
```

---

### 🎞️ Composant 10 : `net_interpolation_state`

**Fichier** : `engine/components/include/net_interpolation_state.hpp`

**C'est quoi ?** = Pour **lisser les mouvements** des autres joueurs.

```cpp
struct net_interpolation_state {
    position from = {0.0f, 0.0f};        // Position de départ
    position to = {0.0f, 0.0f};          // Position d'arrivée
    float interpolation_time = 0.0f;     // Durée totale
    float current_time = 0.0f;           // Temps écoulé
};
```

**Exemple** :
```cpp
registry.add_component<net_interpolation_state>(other_player);
```

---

## Les Systèmes Réseau : Les Ouvriers qui Travaillent 👷

### Qu'est-ce qu'un Système ?

Un **système** = un **ouvrier** qui fait un travail sur les composants.

Les systèmes **lisent** et **modifient** les composants.

---

### 📤 Système 1 : `packet_send_system`

**Fichier** : `engine/systems/src/net_transport.cpp`

**Ce qu'il fait** : Prend tous les paquets de la file `outgoing` et les **ENVOIE** sur le réseau.

```cpp
void packet_send_system(
    Registry &registry,
    AsioUdpSocket& socket,
    sparse_array<net_connection>& connections,
    sparse_array<net_packet_queue>& packet_queues
);
```

**Étapes** :
1. Pour chaque entité avec une `net_packet_queue`
2. Prend les paquets de `outgoing`
3. Les envoie via UDP vers l'IP et le port de `net_connection`
4. Vide la file `outgoing`

---

### 📥 Système 2 : `packet_receive_system`

**Fichier** : `engine/systems/src/net_transport.cpp`

**Ce qu'il fait** : **REÇOIT** les paquets du réseau et les met dans la file `incoming`.

```cpp
void packet_receive_system(
    Registry &registry,
    AsioUdpSocket& socket,
    sparse_array<net_connection>& connections,
    sparse_array<net_packet_queue>& packet_queues
);
```

**Étapes** :
1. Écoute le réseau pour voir si un paquet arrive
2. Quand un paquet arrive, trouve quelle entité correspond à l'IP/port
3. Met le paquet dans la file `incoming` de cette entité
4. **IMPORTANT** : Reset le `timeout_timer` à 0 (connexion active !)

---

### 💓 Système 3 : `heartbeat_system`

**Fichier** : `engine/systems/src/net_connection_management.cpp`

**Ce qu'il fait** : Envoie des **"je suis vivant"** toutes les secondes.

```cpp
void heartbeat_system(
    Registry &registry,
    sparse_array<net_connection>& connections,
    sparse_array<net_timestamp>& timestamps,
    float delta_time
);
```

**Étapes** :
1. Incrémente `last_heartbeat` avec `delta_time`
2. Si `last_heartbeat >= heartbeat_interval` (1 seconde)
3. Envoie un petit paquet "PING" (heartbeat)
4. Reset `last_heartbeat` à 0

**Pourquoi ?** Pour que la connexion ne timeout pas quand il n'y a pas de données.

---

### ⏰ Système 4 : `timeout_detection_system`

**Fichier** : `engine/systems/src/net_connection_management.cpp`

**Ce qu'il fait** : Vérifie si une connexion est **morte** (pas de réponse depuis 10 secondes).

```cpp
void timeout_detection_system(
    Registry &registry,
    sparse_array<net_connection>& connections,
    float delta_time
);
```

**Étapes** :
1. Incrémente `timeout_timer` avec `delta_time`
2. Si `timeout_timer >= timeout_threshold` (10 secondes)
3. Marque la connexion comme `DISCONNECTED`
4. Affiche un message d'erreur

---

### 🔄 Système 5 : `connection_state_system`

**Fichier** : `engine/systems/src/net_connection_management.cpp`

**Ce qu'il fait** : Gère les **transitions d'état** (CONNECTING → CONNECTED → DISCONNECTED).

```cpp
void connection_state_system(
    Registry &registry,
    sparse_array<net_connection>& connections
);
```

**Étapes** :
1. Pour chaque connexion
2. Regarde son état (`state`)
3. Si `DISCONNECTED`, détruit l'entité
4. Si `DISCONNECTING`, passe à `DISCONNECTED`

---

### 📝 Système 6 : `PacketSerializer` et `PacketDeserializer`

**Fichier** : `engine/systems/src/net_serialization.cpp`

**Ce qu'ils font** : Convertissent les données en binaire (et vice-versa).

**Sérialisation** = Transformer des données en suite d'octets :
```cpp
PacketSerializer serializer;
serializer.write_uint32(player_id);    // Écrit 4 octets
serializer.write_float(pos_x);         // Écrit 4 octets
serializer.write_float(pos_y);         // Écrit 4 octets
std::vector<uint8_t> data = serializer.get_data();  // Récupère tout
```

**Désérialisation** = Lire les octets et reconstruire les données :
```cpp
PacketDeserializer deserializer(data);
uint32_t player_id = deserializer.read_uint32();
float pos_x = deserializer.read_float();
float pos_y = deserializer.read_float();
```

---

## Qui Utilise Quoi : Client vs Serveur 🎯

### 🖥️ SERVEUR : Ce qu'il utilise

Le serveur gère **TOUS les clients connectés**. Pour chaque client, il crée une **entité de connexion**.

#### Composants utilisés par le SERVEUR :

| Composant | Pour quoi ? | Exemple |
|-----------|-------------|---------|
| `net_connection` | Stocker IP/port de CHAQUE client | Une entité par client connecté |
| `net_packet_queue` | File de paquets pour CHAQUE client | Envoyer/recevoir par client |
| `net_timestamp` | Horloge du serveur | Une seule pour le serveur |
| `net_network_id` | ID pour tous les objets du jeu | Joueurs (1-999), ennemis (1000+) |
| `net_transform` | Position des ennemis/joueurs | Tous les objets mobiles |
| `net_client_owner` | Savoir quel client possède quel joueur | Pour les entités joueurs uniquement |

#### Systèmes utilisés par le SERVEUR :

| Système | Fréquence | Rôle |
|---------|-----------|------|
| `packet_send_system` | Chaque frame (60 FPS) | Envoyer les updates à tous les clients |
| `packet_receive_system` | Chaque frame | Recevoir les inputs des clients |
| `heartbeat_system` | Toutes les 1 seconde | Envoyer "je suis là" aux clients |
| `timeout_detection_system` | Chaque frame | Détecter les clients déconnectés |
| `connection_state_system` | Chaque frame | Nettoyer les connexions mortes |

---

### 💻 CLIENT : Ce qu'il utilise

Le client a **UNE SEULE connexion** : vers le serveur.

#### Composants utilisés par le CLIENT :

| Composant | Pour quoi ? | Exemple |
|-----------|-------------|---------|
| `net_connection` | Connexion vers le serveur | IP/port du serveur |
| `net_packet_queue` | File pour envoyer/recevoir | Une seule file |
| `net_timestamp` | Horloge du client | Synchronisation avec serveur |
| `net_network_id` | ID du joueur local | ID donné par le serveur |
| `net_transform` | Position du joueur local | Mon joueur |
| `net_client_owner` | Indique que c'est MON joueur | `has_authority = true` |
| `net_input_buffer` | Mes inputs (haut, bas, tir) | Historique des actions |
| `net_predicted_state` | Ma prédiction de position | Client-side prediction |
| `net_interpolation_state` | Lisser les autres joueurs | Pour les autres entités |

#### Systèmes utilisés par le CLIENT :

| Système | Fréquence | Rôle |
|---------|-----------|------|
| `packet_send_system` | Chaque frame | Envoyer mes inputs au serveur |
| `packet_receive_system` | Chaque frame | Recevoir les updates du serveur |
| `heartbeat_system` | Toutes les 1 seconde | Dire au serveur "je suis là" |
| `timeout_detection_system` | Chaque frame | Détecter si serveur est mort |
| `connection_state_system` | Chaque frame | Gérer déconnexion |

---

### 📊 Tableau Récapitulatif

```
┌────────────────────────┬─────────────┬─────────────┐
│      COMPOSANT         │   SERVEUR   │   CLIENT    │
├────────────────────────┼─────────────┼─────────────┤
│ net_connection         │     ✅ x N  │     ✅ x 1  │
│ net_packet_queue       │     ✅ x N  │     ✅ x 1  │
│ net_timestamp          │     ✅      │     ✅      │
│ net_network_id         │     ✅      │     ✅      │
│ net_transform          │     ✅      │     ✅      │
│ net_client_owner       │     ✅      │     ✅      │
│ net_input_buffer       │     ❌      │     ✅      │
│ net_predicted_state    │     ❌      │     ✅      │
│ net_interpolation_state│     ❌      │     ✅      │
└────────────────────────┴─────────────┴─────────────┘

Légende :
✅ x N = Le serveur en a N (un par client)
✅ x 1 = Le client en a 1 (vers le serveur)
✅     = Utilisé
❌     = Pas utilisé
```

---

## Comment Configurer le Serveur 🖥️

### Étape 1 : Créer le Serveur

```cpp
#include "registry.hpp"
#include "net_connection.hpp"
#include "net_packet.hpp"
#include "net_timestamp.hpp"
#include "net_transport.hpp"

using namespace rtype::engine;

int main() {
    // Créer le registre ECS
    Registry registry;

    // Créer le contexte Asio (moteur réseau)
    asio::io_context io_context;

    // Créer le socket UDP sur le port 4242
    system::AsioUdpSocket server_socket(io_context, 4242);

    std::cout << "🖥️  Serveur démarré sur le port 4242" << std::endl;

    // ... (suite ci-dessous)
}
```

---

### Étape 2 : Créer les Entités du Jeu

```cpp
// Créer des ennemis (contrôlés par le serveur)
std::vector<Entity> enemies;

for (int i = 0; i < 5; i++) {
    Entity enemy = registry.spawn_entity();

    // Donner une identité réseau
    registry.add_component<component::net_network_id>(enemy, {
        1000 + i,  // ID unique (1000, 1001, 1002, ...)
        true       // server_owned = true (serveur contrôle)
    });

    // Donner une position
    registry.add_component<component::net_transform>(enemy, {
        {100.0f * i, 200.0f},  // position
        {50.0f, 0.0f},         // vélocité
        0.0f,                  // rotation
        false                  // is_dirty
    });

    enemies.push_back(enemy);
}

std::cout << "👾 Créé " << enemies.size() << " ennemis" << std::endl;
```

---

### Étape 3 : Gérer les Connexions Clients

```cpp
// Liste des entités de connexion (une par client)
std::vector<Entity> client_connections;

// Fonction pour ajouter un nouveau client
auto add_client = [&](const std::string& ip, uint16_t port) {
    Entity client_entity = registry.spawn_entity();

    // Composant de connexion
    registry.add_component<component::net_connection>(client_entity, {
        ip,                                // IP du client
        port,                              // Port du client
        component::connection_state::CONNECTED,
        0.0f,                              // timeout_timer
        10.0f,                             // timeout_threshold
        0.0f,                              // last_heartbeat
        1.0f                               // heartbeat_interval
    });

    // File de paquets
    registry.add_component<component::net_packet_queue>(client_entity);

    // Timestamp
    registry.add_component<component::net_timestamp>(client_entity, {
        get_current_time_ms(),
        0
    });

    client_connections.push_back(client_entity);

    std::cout << "✅ Client connecté : " << ip << ":" << port << std::endl;
};
```

---

### Étape 4 : Boucle Principale du Serveur

```cpp
// Récupérer les sparse_arrays
auto& connections = registry.get_components<component::net_connection>();
auto& packet_queues = registry.get_components<component::net_packet_queue>();
auto& timestamps = registry.get_components<component::net_timestamp>();
auto& transforms = registry.get_components<component::net_transform>();

// Variables de temps
auto last_update = std::chrono::steady_clock::now();
const float TICK_RATE = 1.0f / 20.0f;  // 20 Hz (20 updates par seconde)
uint32_t tick = 0;

while (true) {
    auto now = std::chrono::steady_clock::now();
    float delta_time = std::chrono::duration<float>(now - last_update).count();

    // ========================================
    // ÉTAPE 1 : RECEVOIR LES PAQUETS
    // ========================================
    system::packet_receive_system(
        registry,
        server_socket,
        connections,
        packet_queues
    );

    // ========================================
    // ÉTAPE 2 : TRAITER LES NOUVEAUX CLIENTS
    // ========================================
    // (Vérifier les paquets "CONNECT" dans incoming)
    // TODO: Implémenter la logique de connexion

    // ========================================
    // ÉTAPE 3 : METTRE À JOUR LA SIMULATION
    // ========================================
    if (delta_time >= TICK_RATE) {
        tick++;

        // Bouger les ennemis
        for (Entity enemy : enemies) {
            auto& transform = *transforms[enemy];

            transform.pos.x += transform.vel.x * delta_time;
            transform.pos.y += transform.vel.y * delta_time;

            // Rebondir sur les bords
            if (transform.pos.x < 0 || transform.pos.x > 800) {
                transform.vel.x = -transform.vel.x;
            }

            transform.is_dirty = true;  // Marquer comme changé
        }

        last_update = now;
    }

    // ========================================
    // ÉTAPE 4 : ENVOYER LES UPDATES AUX CLIENTS
    // ========================================
    // Pour chaque ennemi qui a bougé
    for (Entity enemy : enemies) {
        auto& transform = *transforms[enemy];
        auto& network_id = *registry.get_components<component::net_network_id>()[enemy];

        if (!transform.is_dirty) continue;

        // Sérialiser la position
        system::PacketSerializer serializer;
        serializer.write_uint8(0x04);  // TYPE: STATE_UPDATE
        serializer.write_uint32(network_id.id);
        serializer.write_float(transform.pos.x);
        serializer.write_float(transform.pos.y);
        serializer.write_float(transform.vel.x);
        serializer.write_float(transform.vel.y);
        serializer.write_uint32(tick);

        // Créer le paquet
        component::packet pkt;
        pkt.data = serializer.get_data();
        pkt.timestamp = get_current_time_ms();

        // Envoyer à TOUS les clients
        for (Entity client : client_connections) {
            if (packet_queues[client]) {
                packet_queues[client]->outgoing.push_back(pkt);
            }
        }

        transform.is_dirty = false;  // Nettoyer le flag
    }

    // Envoyer tous les paquets
    system::packet_send_system(
        registry,
        server_socket,
        connections,
        packet_queues
    );

    // ========================================
    // ÉTAPE 5 : HEARTBEAT ET TIMEOUT
    // ========================================
    system::heartbeat_system(registry, connections, timestamps, delta_time);
    system::timeout_detection_system(registry, connections, delta_time);
    system::connection_state_system(registry, connections);

    // Dormir 1ms pour ne pas bouffer le CPU
    std::this_thread::sleep_for(std::chrono::milliseconds(1));
}
```

---

## Comment Configurer le Client 💻

### Étape 1 : Créer le Client

```cpp
#include "registry.hpp"
#include "net_connection.hpp"
#include "net_packet.hpp"
#include "net_timestamp.hpp"
#include "net_input_buffer.hpp"
#include "net_predicted_state.hpp"
#include "net_transport.hpp"

using namespace rtype::engine;

int main() {
    // Créer le registre ECS
    Registry registry;

    // Créer le contexte Asio
    asio::io_context io_context;

    // Créer le socket UDP (port 0 = automatique)
    system::AsioUdpSocket client_socket(io_context, 0);

    std::cout << "💻 Client démarré" << std::endl;

    // ... (suite ci-dessous)
}
```

---

### Étape 2 : Se Connecter au Serveur

```cpp
// Créer l'entité de connexion vers le serveur
Entity server_connection = registry.spawn_entity();

// Composant de connexion
registry.add_component<component::net_connection>(server_connection, {
    "127.0.0.1",                          // IP du serveur
    4242,                                 // Port du serveur
    component::connection_state::CONNECTING,
    0.0f,
    10.0f,
    0.0f,
    1.0f
});

// File de paquets
registry.add_component<component::net_packet_queue>(server_connection);

// Timestamp
registry.add_component<component::net_timestamp>(server_connection, {
    get_current_time_ms(),
    0
});

std::cout << "🔌 Connexion au serveur 127.0.0.1:4242..." << std::endl;

// Envoyer un paquet de connexion
system::PacketSerializer serializer;
serializer.write_uint8(0x01);  // TYPE: CONNECT
std::vector<uint8_t> connect_data = serializer.get_data();

component::packet connect_pkt;
connect_pkt.data = connect_data;
connect_pkt.timestamp = get_current_time_ms();

auto& queue = *registry.get_components<component::net_packet_queue>()[server_connection];
queue.outgoing.push_back(connect_pkt);
```

---

### Étape 3 : Créer le Joueur Local

```cpp
// Créer l'entité joueur
Entity my_player = registry.spawn_entity();

// Identité réseau (sera mise à jour par le serveur)
registry.add_component<component::net_network_id>(my_player, {
    0,      // ID (sera assigné par le serveur)
    false   // server_owned = false (je contrôle)
});

// Transform
registry.add_component<component::net_transform>(my_player, {
    {400.0f, 300.0f},  // Centre de l'écran
    {0.0f, 0.0f},
    0.0f,
    false
});

// Propriété client
registry.add_component<component::net_client_owner>(my_player, {
    0,      // client_id (sera assigné)
    true,   // has_authority = true (je peux prédire)
    true    // input_enabled = true
});

// Buffer d'inputs
registry.add_component<component::net_input_buffer>(my_player);

// État prédit
registry.add_component<component::net_predicted_state>(my_player);

std::cout << "🎮 Joueur créé" << std::endl;
```

---

### Étape 4 : Boucle Principale du Client

```cpp
// Récupérer les sparse_arrays
auto& connections = registry.get_components<component::net_connection>();
auto& packet_queues = registry.get_components<component::net_packet_queue>();
auto& timestamps = registry.get_components<component::net_timestamp>();
auto& transforms = registry.get_components<component::net_transform>();
auto& input_buffers = registry.get_components<component::net_input_buffer>();
auto& predicted_states = registry.get_components<component::net_predicted_state>();

auto last_update = std::chrono::steady_clock::now();
uint32_t input_sequence = 0;

while (true) {
    auto now = std::chrono::steady_clock::now();
    float delta_time = std::chrono::duration<float>(now - last_update).count();

    // ========================================
    // ÉTAPE 1 : CAPTURER LES INPUTS
    // ========================================
    component::net_network_input input;
    input.sequence_number = input_sequence++;
    input.timestamp = get_current_time_ms();
    input.state.flags = 0;

    // Exemple : lire le clavier (pseudo-code)
    if (is_key_down(KEY_UP))    input.state.flags |= component::input_state::UP;
    if (is_key_down(KEY_DOWN))  input.state.flags |= component::input_state::DOWN;
    if (is_key_down(KEY_LEFT))  input.state.flags |= component::input_state::LEFT;
    if (is_key_down(KEY_RIGHT)) input.state.flags |= component::input_state::RIGHT;
    if (is_key_down(KEY_SPACE)) input.state.flags |= component::input_state::FIRE;

    // Ajouter au buffer
    auto& input_buffer = *input_buffers[my_player];
    input_buffer.pending_inputs.push(input);
    input_buffer.history.push_back(input);

    // ========================================
    // ÉTAPE 2 : CLIENT-SIDE PREDICTION
    // ========================================
    auto& transform = *transforms[my_player];
    auto& predicted = *predicted_states[my_player];

    // Calculer la nouvelle position immédiatement
    float speed = 200.0f;  // pixels par seconde

    if (input.state.flags & component::input_state::UP)
        transform.pos.y -= speed * delta_time;
    if (input.state.flags & component::input_state::DOWN)
        transform.pos.y += speed * delta_time;
    if (input.state.flags & component::input_state::LEFT)
        transform.pos.x -= speed * delta_time;
    if (input.state.flags & component::input_state::RIGHT)
        transform.pos.x += speed * delta_time;

    // Sauvegarder la prédiction
    predicted.predicted_position = transform.pos;
    predicted.prediction_tick = input.sequence_number;

    // ========================================
    // ÉTAPE 3 : ENVOYER LES INPUTS AU SERVEUR
    // ========================================
    system::PacketSerializer serializer;
    serializer.write_uint8(0x02);  // TYPE: INPUT
    serializer.write_uint32(input.sequence_number);
    serializer.write_uint8(input.state.flags);
    serializer.write_uint64(input.timestamp);

    component::packet input_pkt;
    input_pkt.data = serializer.get_data();
    input_pkt.timestamp = get_current_time_ms();

    auto& queue = *packet_queues[server_connection];
    queue.outgoing.push_back(input_pkt);

    // Envoyer
    system::packet_send_system(
        registry,
        client_socket,
        connections,
        packet_queues
    );

    // ========================================
    // ÉTAPE 4 : RECEVOIR LES UPDATES DU SERVEUR
    // ========================================
    system::packet_receive_system(
        registry,
        client_socket,
        connections,
        packet_queues
    );

    // Traiter les paquets reçus
    while (!queue.incoming.empty()) {
        component::packet received_pkt = queue.incoming.front();
        queue.incoming.erase(queue.incoming.begin());

        // Désérialiser
        system::PacketDeserializer deserializer(received_pkt.data);
        uint8_t msg_type = deserializer.read_uint8();

        if (msg_type == 0x04) {  // STATE_UPDATE
            uint32_t entity_id = deserializer.read_uint32();
            float pos_x = deserializer.read_float();
            float pos_y = deserializer.read_float();
            float vel_x = deserializer.read_float();
            float vel_y = deserializer.read_float();
            uint32_t server_tick = deserializer.read_uint32();

            // Si c'est MON joueur, faire la réconciliation
            auto& my_network_id = *registry.get_components<component::net_network_id>()[my_player];

            if (entity_id == my_network_id.id) {
                // Comparer avec ma prédiction
                component::position server_pos = {pos_x, pos_y};
                float error = distance(predicted.predicted_position, server_pos);

                if (error > 0.5f) {  // Seuil d'erreur
                    std::cout << "❌ Erreur de prédiction : " << error << std::endl;

                    // Corriger la position
                    transform.pos = server_pos;

                    // Re-simuler les inputs depuis server_tick
                    // (pour simplifier, on saute cette partie)
                }
            } else {
                // C'est un autre objet (ennemi, autre joueur)
                // TODO: Créer/mettre à jour l'entité
            }
        }
    }

    // ========================================
    // ÉTAPE 5 : HEARTBEAT ET TIMEOUT
    // ========================================
    system::heartbeat_system(registry, connections, timestamps, delta_time);
    system::timeout_detection_system(registry, connections, delta_time);

    // ========================================
    // ÉTAPE 6 : RENDU
    // ========================================
    // Dessiner le joueur à transform.pos
    draw_player(transform.pos.x, transform.pos.y);

    last_update = now;
    std::this_thread::sleep_for(std::chrono::milliseconds(16));  // ~60 FPS
}
```

---

## Communication Client-Serveur : Pas à Pas 📡

### Scénario : Le Joueur Appuie sur "HAUT"

```
┌─────────────────────────────────────────────────────────────────┐
│                    TIMELINE COMPLÈTE                            │
└─────────────────────────────────────────────────────────────────┘

TEMPS: T=0ms
CLIENT:
  1. Le joueur appuie sur la touche HAUT ⬆️
  2. Créer un input:
     input.sequence = 100
     input.state.flags = UP (0b00000001)
     input.timestamp = 1000ms

  3. CLIENT-SIDE PREDICTION:
     - Calculer immédiatement: pos.y -= 200 * 0.016 = pos.y -= 3.2
     - Afficher le joueur à la NOUVELLE position (pas de lag ressenti!)
     - Sauvegarder: predicted_position = pos

  4. Ajouter input au buffer:
     input_buffer.pending_inputs.push(input)
     input_buffer.history.push_back(input)

  5. Sérialiser et envoyer:
     packet = [TYPE: 0x02, SEQ: 100, FLAGS: 0x01, TIME: 1000]
     socket.send(packet, "127.0.0.1", 4242)

  ✉️  PAQUET ENVOYÉ SUR LE RÉSEAU

───────────────────────────────────────────────────────────────────

TEMPS: T=25ms (latence réseau)
SERVEUR:
  1. packet_receive_system() reçoit le paquet

  2. Trouver l'entité correspondant au client (par IP/port)

  3. Ajouter à la file incoming:
     client_queue.incoming.push_back(packet)

  4. Reset le timeout:
     client_connection.timeout_timer = 0.0f

  5. Traiter le paquet:
     - Désérialiser: type=0x02, seq=100, flags=UP
     - Trouver l'entité joueur du client
     - Appliquer le mouvement:
       player_transform.pos.y -= 200 * 0.016

  6. VALIDATION (anti-cheat):
     - Vérifier que le mouvement est légal
     - Vérifier la vitesse (pas de téléportation)
     - ✅ OK, mouvement valide

  7. Marquer pour synchronisation:
     player_transform.is_dirty = true

  8. Créer un STATE_UPDATE:
     packet = [TYPE: 0x04, ID: 1, POS_X: 400, POS_Y: 296.8, TICK: 50]

  9. Envoyer à TOUS les clients:
     for each client:
       client_queue.outgoing.push_back(packet)
     packet_send_system()

  ✉️  PAQUET ENVOYÉ À TOUS LES CLIENTS

───────────────────────────────────────────────────────────────────

TEMPS: T=50ms (retour)
CLIENT:
  1. packet_receive_system() reçoit le paquet

  2. Ajouter à incoming:
     server_queue.incoming.push_back(packet)

  3. Désérialiser:
     type = 0x04 (STATE_UPDATE)
     entity_id = 1
     pos_x = 400.0
     pos_y = 296.8
     tick = 50

  4. Vérifier: c'est MON joueur ? OUI (entity_id == my_player.id)

  5. SERVER RECONCILIATION:
     - Ma prédiction: pos_y = 296.8
     - Position serveur: pos_y = 296.8
     - Erreur = |296.8 - 296.8| = 0.0
     - ✅ PARFAIT ! Ma prédiction était correcte
     - Pas de correction nécessaire

  6. Nettoyer l'historique:
     - Supprimer tous les inputs <= tick 50
     - input_buffer.history.erase(...)

───────────────────────────────────────────────────────────────────

RÉSULTAT:
✅ Le joueur a vu son personnage bouger IMMÉDIATEMENT (T=0ms)
✅ Le serveur a validé le mouvement (T=25ms)
✅ Le client a confirmé que sa prédiction était bonne (T=50ms)
✅ Latence perçue: 0ms (grâce à la prédiction)
✅ Latence réelle: 50ms (aller-retour)
```

---

### Scénario : Prédiction INCORRECTE (triche détectée)

```
TEMPS: T=0ms
CLIENT (TRICHÉ):
  1. Le joueur modifie le code pour se téléporter:
     pos.y = 0  // TÉLÉPORTATION!

  2. Envoyer input au serveur:
     packet = [TYPE: 0x02, SEQ: 101, FLAGS: UP]

───────────────────────────────────────────────────────────────────

TEMPS: T=25ms
SERVEUR:
  1. Recevoir l'input

  2. Calculer le mouvement normal:
     expected_pos.y = old_pos.y - 200 * 0.016 = 296.8 - 3.2 = 293.6

  3. VALIDATION:
     - Mouvement max autorisé: 3.2 pixels
     - Mouvement demandé: 296.8 pixels
     - ❌ INVALID! Triche détectée!

  4. REJETER le mouvement:
     player_transform.pos.y = 293.6  // Position correcte

  5. Envoyer STATE_UPDATE avec la VRAIE position:
     packet = [TYPE: 0x04, POS_Y: 293.6, TICK: 51]

───────────────────────────────────────────────────────────────────

TEMPS: T=50ms
CLIENT:
  1. Recevoir STATE_UPDATE

  2. SERVER RECONCILIATION:
     - Ma prédiction (trichée): pos_y = 0
     - Position serveur (correcte): pos_y = 293.6
     - Erreur = |0 - 293.6| = 293.6
     - ❌ GROSSE ERREUR!

  3. CORRECTION FORCÉE:
     pos.y = 293.6  // Le serveur a le dernier mot!
     // Le joueur est "téléporté" à la vraie position

  4. Affichage:
     - Le joueur voit son personnage "sauter" vers la vraie position
     - C'est moche, mais c'est la punition pour avoir triché!

───────────────────────────────────────────────────────────────────

RÉSULTAT:
✅ Le serveur a REJETÉ la triche
✅ Le client a été forcé à la position correcte
✅ Le serveur est TOUJOURS autoritaire
```

---

## Exemples de Code Complets 📝

### Exemple 1 : Serveur Minimal

```cpp
// server.cpp
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include "registry.hpp"
#include "net_connection.hpp"
#include "net_packet.hpp"
#include "net_transport.hpp"
#include "net_connection_management.hpp"

using namespace rtype::engine;

int main() {
    // ========== INITIALISATION ==========
    Registry registry;
    asio::io_context io_context;
    system::AsioUdpSocket socket(io_context, 4242);

    std::cout << "🖥️  Serveur démarré sur le port 4242" << std::endl;

    // ========== VARIABLES ==========
    std::vector<Entity> clients;
    auto last_tick = std::chrono::steady_clock::now();
    uint32_t tick = 0;

    // ========== BOUCLE PRINCIPALE ==========
    while (true) {
        auto now = std::chrono::steady_clock::now();
        float delta = std::chrono::duration<float>(now - last_tick).count();

        // Récupérer les composants
        auto& connections = registry.get_components<component::net_connection>();
        auto& queues = registry.get_components<component::net_packet_queue>();
        auto& timestamps = registry.get_components<component::net_timestamp>();

        // RECEVOIR
        system::packet_receive_system(registry, socket, connections, queues);

        // TRAITER (logique du jeu ici)
        // ...

        // ENVOYER
        system::packet_send_system(registry, socket, connections, queues);

        // HEARTBEAT + TIMEOUT
        system::heartbeat_system(registry, connections, timestamps, delta);
        system::timeout_detection_system(registry, connections, delta);
        system::connection_state_system(registry, connections);

        last_tick = now;
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    return 0;
}
```

---

### Exemple 2 : Client Minimal

```cpp
// client.cpp
#include <iostream>
#include <chrono>
#include <thread>
#include "registry.hpp"
#include "net_connection.hpp"
#include "net_packet.hpp"
#include "net_transport.hpp"
#include "net_connection_management.hpp"

using namespace rtype::engine;

int main() {
    // ========== INITIALISATION ==========
    Registry registry;
    asio::io_context io_context;
    system::AsioUdpSocket socket(io_context, 0);

    std::cout << "💻 Client démarré" << std::endl;

    // ========== CONNEXION AU SERVEUR ==========
    Entity server_conn = registry.spawn_entity();
    registry.add_component<component::net_connection>(server_conn, {
        "127.0.0.1", 4242, component::connection_state::CONNECTING
    });
    registry.add_component<component::net_packet_queue>(server_conn);
    registry.add_component<component::net_timestamp>(server_conn);

    std::cout << "🔌 Connexion à 127.0.0.1:4242..." << std::endl;

    // ========== BOUCLE PRINCIPALE ==========
    auto last_tick = std::chrono::steady_clock::now();

    while (true) {
        auto now = std::chrono::steady_clock::now();
        float delta = std::chrono::duration<float>(now - last_tick).count();

        // Récupérer les composants
        auto& connections = registry.get_components<component::net_connection>();
        auto& queues = registry.get_components<component::net_packet_queue>();
        auto& timestamps = registry.get_components<component::net_timestamp>();

        // ENVOYER (inputs du joueur)
        // ...
        system::packet_send_system(registry, socket, connections, queues);

        // RECEVOIR
        system::packet_receive_system(registry, socket, connections, queues);

        // TRAITER (affichage, inputs, etc.)
        // ...

        // HEARTBEAT + TIMEOUT
        system::heartbeat_system(registry, connections, timestamps, delta);
        system::timeout_detection_system(registry, connections, delta);

        last_tick = now;
        std::this_thread::sleep_for(std::chrono::milliseconds(16));  // 60 FPS
    }

    return 0;
}
```

---

## Schémas Récapitulatifs 📊

### Schéma 1 : Architecture Complète

```
┌─────────────────────────────────────────────────────────────────┐
│                         ARCHITECTURE                            │
└─────────────────────────────────────────────────────────────────┘

                            SERVEUR
         ┌──────────────────────────────────────────┐
         │         Registry (ECS)                   │
         ├──────────────────────────────────────────┤
         │                                          │
         │  Entité: Client 1                        │
         │  ├─ net_connection {IP, Port}            │
         │  ├─ net_packet_queue {in, out}           │
         │  └─ net_timestamp                        │
         │                                          │
         │  Entité: Client 2                        │
         │  ├─ net_connection                       │
         │  ├─ net_packet_queue                     │
         │  └─ net_timestamp                        │
         │                                          │
         │  Entité: Enemy 1                         │
         │  ├─ net_network_id {1000, true}          │
         │  └─ net_transform {pos, vel}             │
         │                                          │
         │  Entité: Player 1 (du Client 1)          │
         │  ├─ net_network_id {1, false}            │
         │  ├─ net_client_owner {client_id: 1}      │
         │  └─ net_transform                        │
         └──────────────┬───────────────────────────┘
                        │
                        │ UDP (Internet)
                        │
         ┌──────────────┴───────────────────────────┐
         │                                          │
         ▼                                          ▼
   ┌──────────┐                              ┌──────────┐
   │ CLIENT 1 │                              │ CLIENT 2 │
   ├──────────┤                              ├──────────┤
   │ Registry │                              │ Registry │
   │          │                              │          │
   │ Entité:  │                              │ Entité:  │
   │ Server   │                              │ Server   │
   │ ├─conn   │                              │ ├─conn   │
   │ └─queue  │                              │ └─queue  │
   │          │                              │          │
   │ Entité:  │                              │ Entité:  │
   │ MyPlayer │                              │ MyPlayer │
   │ ├─net_id │                              │ ├─net_id │
   │ ├─owner  │                              │ ├─owner  │
   │ ├─input  │                              │ ├─input  │
   │ └─predict│                              │ └─predict│
   └──────────┘                              └──────────┘
```

---

### Schéma 2 : Flux des Systèmes

```
┌─────────────────────────────────────────────────────────────────┐
│                   ORDRE D'EXÉCUTION                             │
└─────────────────────────────────────────────────────────────────┘

CHAQUE FRAME (60 FPS) :

1. 📥 packet_receive_system()
   ↓
   Lire tous les paquets UDP qui arrivent
   ↓
   Les mettre dans les files "incoming"
   ↓

2. 🧠 LOGIQUE DU JEU
   ↓
   Traiter les inputs des joueurs
   ↓
   Bouger les ennemis
   ↓
   Détecter les collisions
   ↓
   Marquer les objets changés (is_dirty = true)
   ↓

3. 📤 packet_send_system()
   ↓
   Prendre tous les paquets "outgoing"
   ↓
   Les envoyer via UDP
   ↓

4. 💓 heartbeat_system() (toutes les 1 seconde)
   ↓
   Envoyer un "PING" pour dire "je suis vivant"
   ↓

5. ⏰ timeout_detection_system()
   ↓
   Vérifier si timeout_timer >= 10 secondes
   ↓
   Si oui, marquer comme DISCONNECTED
   ↓

6. 🔄 connection_state_system()
   ↓
   Nettoyer les connexions mortes
   ↓
   Détruire les entités DISCONNECTED
   ↓

RECOMMENCER
```

---

### Schéma 3 : Types de Paquets

```
┌─────────────────────────────────────────────────────────────────┐
│                     TYPES DE PAQUETS                            │
└─────────────────────────────────────────────────────────────────┘

TYPE 0x01: CONNECT (Client → Serveur)
┌────────────────┐
│ TYPE: 0x01     │
│ (1 octet)      │
└────────────────┘
→ Le client demande à se connecter


TYPE 0x02: INPUT (Client → Serveur)
┌────────────────┬──────────────┬──────────────┬──────────────┐
│ TYPE: 0x02     │ SEQUENCE     │ FLAGS        │ TIMESTAMP    │
│ (1 octet)      │ (4 octets)   │ (1 octet)    │ (8 octets)   │
└────────────────┴──────────────┴──────────────┴──────────────┘
→ Le client envoie ses actions (haut, bas, tir, etc.)


TYPE 0x03: HEARTBEAT (Bidirectionnel)
┌────────────────┐
│ TYPE: 0x03     │
│ (1 octet)      │
└────────────────┘
→ "Je suis vivant"


TYPE 0x04: STATE_UPDATE (Serveur → Client)
┌──────┬──────┬──────┬──────┬──────┬──────┬──────┐
│ TYPE │ ID   │POS_X │POS_Y │VEL_X │VEL_Y │ TICK │
│ 0x04 │(4B)  │(4B)  │(4B)  │(4B)  │(4B)  │ (4B) │
└──────┴──────┴──────┴──────┴──────┴──────┴──────┘
→ Le serveur envoie la position d'un objet


TYPE 0x05: DISCONNECT (Bidirectionnel)
┌────────────────┐
│ TYPE: 0x05     │
│ (1 octet)      │
└────────────────┘
→ "Je me déconnecte proprement"
```

---

## FAQ : Questions/Réponses ❓

### Q1 : Le serveur doit avoir combien d'entités `net_connection` ?

**R** : **UNE par client connecté**.

Si vous avez 4 joueurs, le serveur a 4 entités avec `net_connection`.

```cpp
// Serveur avec 4 clients
Entity client1 = registry.spawn_entity();
registry.add_component<net_connection>(client1, {"192.168.1.10", 5000});

Entity client2 = registry.spawn_entity();
registry.add_component<net_connection>(client2, {"192.168.1.11", 5001});

// ... etc.
```

---

### Q2 : Le client doit avoir combien d'entités `net_connection` ?

**R** : **UNE seule** : vers le serveur.

```cpp
// Client
Entity server = registry.spawn_entity();
registry.add_component<net_connection>(server, {"127.0.0.1", 4242});
```

---

### Q3 : Qui crée les entités des joueurs ?

**R** : **LE SERVEUR**.

Quand un client se connecte, le serveur crée une entité joueur pour lui et lui envoie son ID.

```cpp
// SERVEUR reçoit un paquet CONNECT du client
auto new_player = registry.spawn_entity();
registry.add_component<net_network_id>(new_player, {next_player_id++, false});
registry.add_component<net_client_owner>(new_player, {client_id, true, true});

// Envoyer au client : "Ton ID est 1"
send_player_id_to_client(client_id, 1);
```

---

### Q4 : Comment le client sait quel joueur est le sien ?

**R** : Le serveur lui envoie son **`net_network_id`**.

```cpp
// CLIENT reçoit un paquet "YOUR_PLAYER_ID"
uint32_t my_id = deserializer.read_uint32();

// Chercher l'entité avec cet ID
for (Entity e : all_entities) {
    auto& net_id = registry.get_component<net_network_id>(e);
    if (net_id.id == my_id) {
        my_player = e;  // C'est MOI !
        break;
    }
}
```

---

### Q5 : Pourquoi `net_client_owner` est séparé de `net_network_id` ?

**R** : Parce que les ennemis ont `net_network_id` mais PAS `net_client_owner`.

- `net_network_id` = Identité réseau de BASE (tous les objets synchronisés)
- `net_client_owner` = Info OPTIONNELLE (seulement pour les joueurs)

```cpp
// Joueur : les deux
registry.add_component<net_network_id>(player, {1, false});
registry.add_component<net_client_owner>(player, {42, true, true});

// Ennemi : seulement net_network_id
registry.add_component<net_network_id>(enemy, {1000, true});
```

---

### Q6 : Quand utiliser `is_dirty` ?

**R** : Quand un objet **CHANGE** et doit être synchronisé.

```cpp
// Le joueur bouge
transform.pos.x += 10.0f;
transform.is_dirty = true;  // ← Marquer comme changé

// Le système d'envoi vérifie
if (transform.is_dirty) {
    send_update_to_clients(transform);
    transform.is_dirty = false;  // ← Nettoyer
}
```

---

### Q7 : C'est quoi `timeout_timer` et `timeout_threshold` ?

**R** :
- `timeout_timer` = Compteur qui augmente chaque frame
- `timeout_threshold` = Limite (10 secondes par défaut)

**Si `timeout_timer >= timeout_threshold`** → La connexion est morte !

```cpp
// Chaque frame
conn.timeout_timer += delta_time;  // +0.016s

// Quand un paquet arrive
conn.timeout_timer = 0.0f;  // ← RESET !

// Vérification
if (conn.timeout_timer >= 10.0f) {
    std::cout << "💀 Connexion morte !" << std::endl;
    conn.state = connection_state::DISCONNECTED;
}
```

---

### Q8 : Pourquoi envoyer des heartbeats ?

**R** : Pour **maintenir la connexion vivante** même sans trafic.

Imagine : le joueur ne bouge pas pendant 15 secondes. Sans heartbeat, le serveur penserait qu'il est déconnecté !

```
Sans heartbeat:
0s ───── 5s ───── 10s ───── 15s
          (pas de paquet)
                    ↑
                TIMEOUT ! ❌

Avec heartbeat:
0s ───── 1s ───── 2s ───── 3s ───── ...
       PING    PING    PING    PING
          (connexion active) ✅
```

---

### Q9 : C'est quoi la différence entre `outgoing` et `incoming` ?

**R** :
- `outgoing` = Paquets à **ENVOYER** (ma boîte d'envoi)
- `incoming` = Paquets **REÇUS** (ma boîte de réception)

```cpp
// Je veux envoyer un message
packet pkt;
pkt.data = ...;
queue.outgoing.push_back(pkt);  // ← Ajouter à la file d'envoi

// packet_send_system() va l'envoyer via UDP

// Quand je reçois un message
// packet_receive_system() le met dans "incoming"
while (!queue.incoming.empty()) {
    packet received = queue.incoming.front();
    queue.incoming.erase(queue.incoming.begin());
    // Traiter le paquet
}
```

---

### Q10 : Comment tester mon serveur/client ?

**R** : **Étape par étape** :

1. **Compiler** :
```bash
mkdir build && cd build
cmake ..
make
```

2. **Lancer le serveur** dans un terminal :
```bash
./server
```

Tu devrais voir :
```
🖥️  Serveur démarré sur le port 4242
```

3. **Lancer le client** dans un autre terminal :
```bash
./client
```

Tu devrais voir :
```
💻 Client démarré
🔌 Connexion à 127.0.0.1:4242...
```

4. **Vérifier les logs** :
- Serveur : "✅ Client connecté : 127.0.0.1:XXXXX"
- Client : "✅ Connecté au serveur"

5. **Tester le heartbeat** :
- Attendre 1 seconde
- Le client et le serveur s'envoient des PING

6. **Tester le timeout** :
- Fermer le client (Ctrl+C)
- Attendre 10 secondes
- Le serveur affiche : "💀 Connexion morte !"

---

## 🎉 CONCLUSION

**MAINTENANT TU SAIS TOUT !**

Tu comprends :
- ✅ Ce que sont le client et le serveur
- ✅ Tous les 10 composants réseau et leur rôle
- ✅ Tous les 6 systèmes et ce qu'ils font
- ✅ Qui utilise quoi (client vs serveur)
- ✅ Comment configurer le serveur et le client
- ✅ Comment ils communiquent entre eux
- ✅ Le rôle de chaque partie dans le game engine

**RÈGLES D'OR** :
1. Le **SERVEUR** est la vérité absolue
2. Le **CLIENT** prédit pour réduire le lag
3. Le **SERVEUR** valide tout (anti-cheat)
4. Les **heartbeats** maintiennent la connexion
5. Les **timeouts** détectent les déconnexions
6. Les **composants** = données
7. Les **systèmes** = logique

**Si tu as encore une question, relis cette doc ! Tout y est ! 📖**

---

**Créé avec ❤️ pour l'équipe R-Type**
**Dernière mise à jour : 2025-12-03**
