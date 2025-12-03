# Network Utilities (Fonctions Utilitaires)

Ce dossier contient les fonctions utilitaires partagées entre le client et le serveur pour le réseau.

## Fichiers

### `net_serialization.hpp`
Classes pour la sérialisation/désérialisation binaire des packets :
- `PacketSerializer` : Sérialise les données en format binaire
- `PacketDeserializer` : Désérialise les données binaires

**Utilisé par :** Client ET Serveur

### `net_packet_types.hpp`
Définitions des types de packets du protocole réseau.

**Utilisé par :** Client ET Serveur

### `net_protocol_helpers.hpp`
Fonctions helper pour créer et parser les packets du protocole.

**Utilisé par :** Client ET Serveur

## Utilisation

Ces utilitaires sont partagés et peuvent être utilisés librement par :
- Les systèmes client (`net_client_sys`)
- Les systèmes serveur (`net_server_sys`)
- Tout autre code nécessitant de la sérialisation réseau

## Exemple

```cpp
#include "network_utils/net_serialization.hpp"
#include "network_utils/net_protocol_helpers.hpp"

// Client : créer un packet de connexion
auto packet = rtype::engine::network_utils::create_connect_request("Player1");

// Server : parser le packet
auto type = rtype::engine::network_utils::get_packet_type(packet);
```
