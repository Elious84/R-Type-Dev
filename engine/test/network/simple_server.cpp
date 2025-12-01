/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Simple network server with moving blocks (NO DEPS)
*/

#include "net_transport.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
#include "net_transform.hpp"
#include "phx_position.hpp"
#include "phx_velocity.hpp"
#include <iostream>
#include <vector>
#include <chrono>
#include <thread>
#include <cstring>

using namespace rtype::engine::component;
using namespace rtype::engine::system;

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

struct Block {
    uint32_t id;
    position pos;
    velocity vel;
};

class SimpleServer {
private:
    int socket_fd;
    std::vector<Block> blocks;
    std::vector<net_connection> clients;
    uint32_t current_tick;

    const float TICK_RATE = 20.0f;
    const float TICK_DURATION = 1.0f / TICK_RATE;

public:
    SimpleServer(uint16_t port) : socket_fd(-1), current_tick(0) {
        socket_fd = create_udp_socket(port, true);
        if (socket_fd < 0) {
            throw std::runtime_error("Failed to create socket");
        }
        std::cout << "[Server] Started on port " << port << std::endl;
    }

    ~SimpleServer() {
        if (socket_fd >= 0) {
            close_udp_socket(socket_fd);
        }
    }

    void spawn_blocks() {
        blocks.push_back({1000, {100, 100}, {50, 30}});
        blocks.push_back({1001, {200, 300}, {-40, 60}});
        blocks.push_back({1002, {400, 200}, {70, -50}});
        blocks.push_back({1003, {600, 400}, {-60, -40}});
        std::cout << "[Server] Spawned " << blocks.size() << " blocks" << std::endl;
    }

    void add_client(const std::string& ip, uint16_t port) {
        net_connection conn;
        conn.ip_address = ip;
        conn.port = port;
        conn.state = connection_state::CONNECTED;
        clients.push_back(conn);
        std::cout << "[Server] Added client " << ip << ":" << port << std::endl;
    }

    void update_physics(float delta_time) {
        for (auto& block : blocks) {
            // Update position
            block.pos.x += block.vel.x * delta_time;
            block.pos.y += block.vel.y * delta_time;

            // Bounce at borders
            if (block.pos.x < 0 || block.pos.x > 800) {
                block.vel.x = -block.vel.x;
                block.pos.x = std::max(0.0f, std::min(800.0f, block.pos.x));
            }
            if (block.pos.y < 0 || block.pos.y > 600) {
                block.vel.y = -block.vel.y;
                block.pos.y = std::max(0.0f, std::min(600.0f, block.pos.y));
            }
        }
    }

    void send_state_updates() {
        for (const auto& block : blocks) {
            StateUpdateMessage msg;
            msg.type = MessageType::STATE_UPDATE;
            msg.entity_id = block.id;
            msg.pos_x = block.pos.x;
            msg.pos_y = block.pos.y;
            msg.vel_x = block.vel.x;
            msg.vel_y = block.vel.y;
            msg.tick = current_tick;

            uint8_t buffer[sizeof(StateUpdateMessage)];
            std::memcpy(buffer, &msg, sizeof(StateUpdateMessage));

            for (const auto& client : clients) {
                send_udp_packet(socket_fd, buffer, sizeof(buffer),
                              client.ip_address, client.port);
            }
        }
    }

    void run() {
        std::cout << "[Server] Running..." << std::endl;
        spawn_blocks();
        add_client("127.0.0.1", 4244);

        auto last_update = std::chrono::steady_clock::now();

        while (true) {
            auto now = std::chrono::steady_clock::now();
            float delta_time = std::chrono::duration<float>(now - last_update).count();

            if (delta_time >= TICK_DURATION) {
                current_tick++;
                update_physics(delta_time);
                send_state_updates();

                if (current_tick % 20 == 0) {
                    std::cout << "[Server] Tick " << current_tick << std::endl;
                }

                last_update = now;
            }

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
        SimpleServer server(port);
        server.run();
    } catch (const std::exception& e) {
        std::cerr << "[Server] Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
