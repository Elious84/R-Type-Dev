/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network server with moving blocks (using Asio)
*/

#include "Registry.hpp"
#include "net_transport.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
#include "net_network_input.hpp"
#include "net_transform.hpp"
#include "net_networkId.hpp"
#include "net_timestamp.hpp"
#include "sim_position.hpp"
#include "sim_velocity.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <cstring>
#include <memory>

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

// Network message types
enum class MessageType : uint8_t {
    CONNECT = 0x01,
    DISCONNECT = 0x02,
    INPUT = 0x03,
    STATE_UPDATE = 0x04,
    SPAWN_ENTITY = 0x05,
    DESTROY_ENTITY = 0x06
};

// Simple message structure
struct StateUpdateMessage {
    MessageType type;
    uint32_t entity_id;
    float pos_x;
    float pos_y;
    float vel_x;
    float vel_y;
    uint32_t tick;
} __attribute__((packed));

class GameServer {
private:
    Registry registry;
    asio::io_context io_context;
    std::unique_ptr<AsioUdpSocket> socket;
    uint32_t next_entity_id;
    uint32_t current_tick;
    std::chrono::steady_clock::time_point last_update;

    const float TICK_RATE = 20.0f; // 20 ticks per second
    const float TICK_DURATION = 1.0f / TICK_RATE;

public:
    GameServer(uint16_t port) : next_entity_id(1000), current_tick(0) {
        // Register components
        registry.register_component<net_packet_queue>();
        registry.register_component<net_connection>();
        registry.register_component<net_transform>();
        registry.register_component<net_network_id>();
        registry.register_component<net_timestamp>();
        registry.register_component<position>();
        registry.register_component<velocity>();

        // Create Asio socket
        try {
            socket = std::make_unique<AsioUdpSocket>(io_context, port);
            std::cout << "[Server] Started on port " << port << " using Asio" << std::endl;
        } catch (const std::exception& e) {
            throw std::runtime_error(std::string("Failed to create server socket: ") + e.what());
        }

        last_update = std::chrono::steady_clock::now();
    }

    ~GameServer() {
        if (socket) {
            socket->close();
        }
    }

    Entity spawn_moving_block(float x, float y, float vx, float vy) {
        Entity entity = registry.spawn_entity();

        // Network ID
        net_network_id net_id;
        net_id.id = next_entity_id++;
        net_id.server_owned = true;
        registry.add_component<net_network_id>(entity, net_id);

        // Position
        position pos = {x, y};
        registry.add_component<position>(entity, pos);

        // Velocity
        velocity vel = {vx, vy};
        registry.add_component<velocity>(entity, vel);

        // Network transform
        net_transform transform;
        transform.pos = pos;
        transform.vel = vel;
        transform.is_dirty = true;
        registry.add_component<net_transform>(entity, transform);

        // Timestamp
        net_timestamp ts;
        ts.tick = current_tick;
        ts.last_update = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
        registry.add_component<net_timestamp>(entity, ts);

        std::cout << "[Server] Spawned block " << net_id.id << " at (" << x << ", " << y << ")" << std::endl;
        return entity;
    }

    void update_physics(float delta_time) {
        auto& positions = registry.get_components<position>();
        auto& velocities = registry.get_components<velocity>();
        auto& transforms = registry.get_components<net_transform>();

        for (size_t i = 0; i < positions.size(); i++) {
            if (!positions[i] || !velocities[i] || !transforms[i])
                continue;

            auto& pos = *positions[i];
            auto& vel = *velocities[i];
            auto& transform = *transforms[i];

            // Update position
            pos.x += vel.x * delta_time;
            pos.y += vel.y * delta_time;

            // Bounce at borders (0-800, 0-600)
            if (pos.x < 0 || pos.x > 800) {
                vel.x = -vel.x;
                pos.x = std::max(0.0f, std::min(800.0f, pos.x));
            }
            if (pos.y < 0 || pos.y > 600) {
                vel.y = -vel.y;
                pos.y = std::max(0.0f, std::min(600.0f, pos.y));
            }

            // Update network transform
            transform.pos = pos;
            transform.vel = vel;
            transform.is_dirty = true;
        }
    }

    void send_state_updates() {
        auto& transforms = registry.get_components<net_transform>();
        auto& net_ids = registry.get_components<net_network_id>();
        auto& connections = registry.get_components<net_connection>();
        auto& packet_queues = registry.get_components<net_packet_queue>();

        // For each dirty transform
        for (size_t i = 0; i < transforms.size(); i++) {
            if (!transforms[i] || !net_ids[i] || !transforms[i]->is_dirty)
                continue;

            auto& transform = *transforms[i];
            auto& net_id = *net_ids[i];

            // Create state update message
            StateUpdateMessage msg;
            msg.type = MessageType::STATE_UPDATE;
            msg.entity_id = net_id.id;
            msg.pos_x = transform.pos.x;
            msg.pos_y = transform.pos.y;
            msg.vel_x = transform.vel.x;
            msg.vel_y = transform.vel.y;
            msg.tick = current_tick;

            // Send to all connected clients
            for (size_t c = 0; c < connections.size(); c++) {
                if (!connections[c] || !packet_queues[c])
                    continue;

                if (connections[c]->state != connection_state::CONNECTED)
                    continue;

                // Create packet
                packet pkt;
                pkt.sequence = current_tick;
                pkt.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
                    std::chrono::system_clock::now().time_since_epoch()
                ).count();
                pkt.data.resize(sizeof(StateUpdateMessage));
                std::memcpy(pkt.data.data(), &msg, sizeof(StateUpdateMessage));

                packet_queues[c]->outgoing.push_back(pkt);
            }

            transform.is_dirty = false;
        }

        // Send packets using Asio
        auto dummy_stats = registry.get_components<net_packet_stats>();
        packet_send_system(registry, packet_queues, connections, dummy_stats, *socket);
    }

    void process_incoming_packets() {
        auto& connections = registry.get_components<net_connection>();
        auto& packet_queues = registry.get_components<net_packet_queue>();
        auto dummy_stats = registry.get_components<net_packet_stats>();

        packet_receive_system(registry, packet_queues, connections, dummy_stats, *socket);

        // Process received packets
        for (size_t i = 0; i < packet_queues.size(); i++) {
            if (!packet_queues[i])
                continue;

            auto& queue = *packet_queues[i];

            while (!queue.incoming.empty()) {
                packet pkt = queue.incoming.front();
                queue.incoming.erase(queue.incoming.begin());

                if (pkt.data.empty())
                    continue;

                MessageType type = static_cast<MessageType>(pkt.data[0]);

                switch (type) {
                    case MessageType::CONNECT:
                        std::cout << "[Server] Client connected" << std::endl;
                        break;
                    case MessageType::INPUT:
                        // Handle client input
                        break;
                    default:
                        break;
                }
            }
        }
    }

    void add_client(const std::string& ip, uint16_t port) {
        Entity client_entity = registry.spawn_entity();

        net_connection conn;
        conn.ip_address = ip;
        conn.port = port;
        conn.state = connection_state::CONNECTED;
        registry.add_component<net_connection>(client_entity, conn);

        registry.add_component<net_packet_queue>(client_entity, {});

        std::cout << "[Server] Added client " << ip << ":" << port << std::endl;
    }

    void run() {
        std::cout << "[Server] Running game loop..." << std::endl;

        // Spawn some test blocks
        spawn_moving_block(100, 100, 50, 30);
        spawn_moving_block(200, 300, -40, 60);
        spawn_moving_block(400, 200, 70, -50);
        spawn_moving_block(600, 400, -60, -40);

        // Add a test client (localhost)
        add_client("127.0.0.1", 4244);

        while (true) {
            auto now = std::chrono::steady_clock::now();
            float delta_time = std::chrono::duration<float>(now - last_update).count();

            if (delta_time >= TICK_DURATION) {
                current_tick++;

                // Update game state
                update_physics(delta_time);

                // Process network
                process_incoming_packets();
                send_state_updates();

                std::cout << "[Server] Tick " << current_tick
                          << " (dt: " << delta_time << "s)" << std::endl;

                last_update = now;
            }

            // Small sleep to avoid busy-waiting
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
};

int main(int argc, char* argv[]) {
    uint16_t port = 4242;

    if (argc > 1) {
        port = static_cast<uint16_t>(std::atoi(argv[1]));
    }

    try {
        GameServer server(port);
        server.run();
    } catch (const std::exception& e) {
        std::cerr << "[Server] Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
