/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network client with moving blocks visualization (using Asio)
*/

#include "Registry.hpp"
#include "net_transport.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
#include "net_network_input.hpp"
#include "net_transform.hpp"
#include "net_networkId.hpp"
#include "net_interpolation_state.hpp"
#include "sim_position.hpp"
#include "sim_velocity.hpp"
#include <iostream>
#include <chrono>
#include <thread>
#include <cstring>
#include <map>
#include <memory>

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

// Network message types (must match server)
enum class MessageType : uint8_t {
    CONNECT = 0x01,
    DISCONNECT = 0x02,
    INPUT = 0x03,
    STATE_UPDATE = 0x04,
    SPAWN_ENTITY = 0x05,
    DESTROY_ENTITY = 0x06
};

struct StateUpdateMessage {
    MessageType type;
    uint32_t entity_id;
    float pos_x;
    float pos_y;
    float vel_x;
    float vel_y;
    uint32_t tick;
} __attribute__((packed));

class GameClient {
private:
    Registry registry;
    asio::io_context io_context;
    std::unique_ptr<AsioUdpSocket> socket;
    std::map<uint32_t, Entity> network_entities; // network_id -> entity
    std::chrono::steady_clock::time_point last_update;
    Entity server_connection;

    const float UPDATE_RATE = 60.0f; // 60 fps
    const float UPDATE_DURATION = 1.0f / UPDATE_RATE;
    const float INTERPOLATION_TIME = 0.1f; // 100ms

public:
    GameClient(const std::string& server_ip, uint16_t server_port) {
        // Register components
        registry.register_component<net_packet_queue>();
        registry.register_component<net_connection>();
        registry.register_component<net_transform>();
        registry.register_component<net_network_id>();
        registry.register_component<net_interpolation_state>();
        registry.register_component<position>();
        registry.register_component<velocity>();

        // Create Asio socket (port 0 = any available port)
        try {
            socket = std::make_unique<AsioUdpSocket>(io_context, 0);
            std::cout << "[Client] Socket created using Asio" << std::endl;
        } catch (const std::exception& e) {
            throw std::runtime_error(std::string("Failed to create client socket: ") + e.what());
        }

        // Create server connection entity
        server_connection = registry.spawn_entity();

        net_connection conn;
        conn.ip_address = server_ip;
        conn.port = server_port;
        conn.state = connection_state::CONNECTING;
        registry.add_component<net_connection>(server_connection, conn);

        registry.add_component<net_packet_queue>(server_connection, {});

        std::cout << "[Client] Connecting to " << server_ip << ":" << server_port << std::endl;
        last_update = std::chrono::steady_clock::now();

        // Send connect message
        send_connect_message();
    }

    ~GameClient() {
        if (socket) {
            socket->close();
        }
    }

    void send_connect_message() {
        auto& packet_queues = registry.get_components<net_packet_queue>();

        if (!packet_queues[server_connection])
            return;

        packet pkt;
        pkt.sequence = 1;
        pkt.timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch()
        ).count();
        pkt.data = {static_cast<uint8_t>(MessageType::CONNECT)};

        packet_queues[server_connection]->outgoing.push_back(pkt);

        std::cout << "[Client] Sent connect message" << std::endl;
    }

    Entity get_or_create_entity(uint32_t network_id) {
        auto it = network_entities.find(network_id);
        if (it != network_entities.end()) {
            return it->second;
        }

        // Create new entity
        Entity entity = registry.spawn_entity();

        // Network ID
        net_network_id net_id;
        net_id.id = network_id;
        net_id.server_owned = true;
        registry.add_component<net_network_id>(entity, net_id);

        // Position
        registry.add_component<position>(entity, {0.0f, 0.0f});

        // Velocity
        registry.add_component<velocity>(entity, {0.0f, 0.0f});

        // Network transform
        registry.add_component<net_transform>(entity, {});

        // Interpolation state
        registry.add_component<net_interpolation_state>(entity, {});

        network_entities[network_id] = entity;

        std::cout << "[Client] Created entity for network ID " << network_id << std::endl;
        return entity;
    }

    void process_incoming_packets() {
        auto& connections = registry.get_components<net_connection>();
        auto& packet_queues = registry.get_components<net_packet_queue>();
        auto dummy_stats = registry.get_components<net_packet_stats>();

        packet_receive_system(registry, packet_queues, connections, dummy_stats, *socket);

        if (!packet_queues[server_connection])
            return;

        auto& queue = *packet_queues[server_connection];

        while (!queue.incoming.empty()) {
            packet pkt = queue.incoming.front();
            queue.incoming.erase(queue.incoming.begin());

            if (pkt.data.empty() || pkt.data.size() < sizeof(StateUpdateMessage))
                continue;

            MessageType type = static_cast<MessageType>(pkt.data[0]);

            if (type == MessageType::STATE_UPDATE) {
                StateUpdateMessage msg;
                std::memcpy(&msg, pkt.data.data(), sizeof(StateUpdateMessage));

                handle_state_update(msg);
            }
        }
    }

    void handle_state_update(const StateUpdateMessage& msg) {
        Entity entity = get_or_create_entity(msg.entity_id);

        auto& positions = registry.get_components<position>();
        auto& velocities = registry.get_components<velocity>();
        auto& transforms = registry.get_components<net_transform>();
        auto& interp_states = registry.get_components<net_interpolation_state>();

        if (!positions[entity] || !velocities[entity] || !transforms[entity] || !interp_states[entity])
            return;

        auto& pos = *positions[entity];
        auto& vel = *velocities[entity];
        auto& transform = *transforms[entity];
        auto& interp = *interp_states[entity];

        // Setup interpolation from current position to new position
        interp.from = pos;
        interp.to = {msg.pos_x, msg.pos_y};
        interp.interpolation_time = INTERPOLATION_TIME;
        interp.current_time = 0.0f;

        // Update velocity
        vel = {msg.vel_x, msg.vel_y};

        // Update transform
        transform.pos = {msg.pos_x, msg.pos_y};
        transform.vel = vel;
    }

    void update_interpolation(float delta_time) {
        auto& positions = registry.get_components<position>();
        auto& interp_states = registry.get_components<net_interpolation_state>();

        for (size_t i = 0; i < positions.size(); i++) {
            if (!positions[i] || !interp_states[i])
                continue;

            auto& pos = *positions[i];
            auto& interp = *interp_states[i];

            // Update interpolation time
            interp.current_time += delta_time;

            // Calculate interpolation progress (0.0 to 1.0)
            float progress = 1.0f;
            if (interp.interpolation_time > 0.0f) {
                progress = std::min(1.0f, interp.current_time / interp.interpolation_time);
            }

            // Interpolate position
            if (progress < 1.0f) {
                pos.x = interp.from.x + (interp.to.x - interp.from.x) * progress;
                pos.y = interp.from.y + (interp.to.y - interp.from.y) * progress;
            } else {
                pos = interp.to;
            }
        }
    }

    void send_packets() {
        auto& connections = registry.get_components<net_connection>();
        auto& packet_queues = registry.get_components<net_packet_queue>();
        auto dummy_stats = registry.get_components<net_packet_stats>();

        packet_send_system(registry, packet_queues, connections, dummy_stats, *socket);
    }

    void display_entities() {
        auto& positions = registry.get_components<position>();
        auto& velocities = registry.get_components<velocity>();
        auto& net_ids = registry.get_components<net_network_id>();

        std::cout << "\n========== Client View ==========\n";
        for (size_t i = 0; i < positions.size(); i++) {
            if (!positions[i] || !velocities[i] || !net_ids[i])
                continue;

            auto& pos = *positions[i];
            auto& vel = *velocities[i];
            auto& net_id = *net_ids[i];

            std::cout << "Entity " << net_id.id << ": "
                      << "pos=(" << pos.x << ", " << pos.y << ") "
                      << "vel=(" << vel.x << ", " << vel.y << ")\n";
        }
        std::cout << "=================================\n\n";
    }

    void run() {
        std::cout << "[Client] Running..." << std::endl;

        int frame_count = 0;

        while (true) {
            auto now = std::chrono::steady_clock::now();
            float delta_time = std::chrono::duration<float>(now - last_update).count();

            if (delta_time >= UPDATE_DURATION) {
                // Process network
                process_incoming_packets();
                send_packets();

                // Update interpolation
                update_interpolation(delta_time);

                // Display every 30 frames (~0.5 seconds at 60fps)
                if (++frame_count % 30 == 0) {
                    display_entities();
                }

                last_update = now;
            }

            // Small sleep to avoid busy-waiting
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    }
};

int main(int argc, char* argv[]) {
    std::string server_ip = "127.0.0.1";
    uint16_t server_port = 4242;

    if (argc > 1) {
        server_ip = argv[1];
    }
    if (argc > 2) {
        server_port = static_cast<uint16_t>(std::atoi(argv[2]));
    }

    try {
        GameClient client(server_ip, server_port);
        client.run();
    } catch (const std::exception& e) {
        std::cerr << "[Client] Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
