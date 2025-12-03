/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientSys - Client-side network system implementation
*/

#include "net_client_sys.hpp"
#include "net_client_component.hpp"

using namespace rtype::engine;
using namespace rtype::engine::system;
using namespace rtype::engine::component;

void rtype::engine::system::net_client_init(Registry& registry, const std::string& server_ip, uint16_t server_port) {
    // TODO: Implementation
    // 1. Create client component entity
    // 2. Initialize connection to server
    // 3. Setup network transport
}

void rtype::engine::system::net_client_update(Registry& registry, float delta_time) {
    // TODO: Implementation
    // 1. Get client component
    // 2. Process incoming packets
    // 3. Update connection state
    // 4. Handle heartbeat
}

void rtype::engine::system::net_client_send(Registry& registry, const std::vector<uint8_t>& data) {
    // TODO: Implementation
    // 1. Get client component
    // 2. Send packet via network transport
}

void rtype::engine::system::net_client_disconnect(Registry& registry) {
    // TODO: Implementation
    // 1. Get client component
    // 2. Send disconnect packet
    // 3. Cleanup connection
}
