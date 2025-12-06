/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSys - Server-side network system implementation
*/

#include "net_server_sys.hpp"
#include "net_server_component.hpp"

using namespace rtype::engine;
using namespace rtype::engine::system;
using namespace rtype::engine::component;

void rtype::engine::system::net_server_start(Registry &registry, uint16_t port, uint32_t max_clients) {
    // TODO: Implementation
    // 1. Create server component entity
    // 2. Initialize server on specified port
    // 3. Setup network transport
    // 4. Start listening for connections
}

void rtype::engine::system::net_server_update(Registry &registry, float delta_time) {
    // TODO: Implementation
    // 1. Get server component
    // 2. Process incoming packets from clients
    // 3. Update server tick
    // 4. Handle client timeouts
    // 5. Process heartbeats
}

void rtype::engine::system::net_server_send_to_client(Registry &registry, uint32_t client_id, const std::vector<uint8_t>& data) {
    // TODO: Implementation
    // 1. Get server component
    // 2. Find client by ID
    // 3. Send packet via network transport
}

void rtype::engine::system::net_server_broadcast(Registry &registry, const std::vector<uint8_t>& data) {
    // TODO: Implementation
    // 1. Get server component
    // 2. Iterate through all connected clients
    // 3. Send packet to each client
}

void rtype::engine::system::net_server_disconnect_client(Registry &registry, uint32_t client_id) {
    // TODO: Implementation
    // 1. Get server component
    // 2. Find client by ID
    // 3. Send disconnect notification
    // 4. Remove client from active list
    // 5. Cleanup client resources
}

void rtype::engine::system::net_server_stop(Registry &registry) {
    // TODO: Implementation
    // 1. Get server component
    // 2. Disconnect all clients
    // 3. Stop network transport
    // 4. Cleanup server resources
}
