/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Standalone network server (no ECS deps)
*/

#include <asio.hpp>
#include <iostream>
#include <vector>
#include <cstring>
#include <chrono>
#include <thread>
#include <memory>

enum class MessageType : uint8_t {
    CONNECT = 0x01,
    STATE_UPDATE = 0x04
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
    float x, y;
    float vx, vy;
};

struct Client {
    std::string ip;
    uint16_t port;
};

class UdpServer {
public:
    UdpServer(asio::io_context& io_context, uint16_t port)
        : io_context_(io_context)
        , socket_(io_context, asio::ip::udp::endpoint(asio::ip::udp::v4(), port))
    {
        socket_.non_blocking(true);
    }

    ssize_t receive(uint8_t* buffer, size_t buffer_size, std::string& sender_ip, uint16_t& sender_port) {
        try {
            asio::ip::udp::endpoint sender_endpoint;
            asio::error_code ec;

            size_t bytes_received = socket_.receive_from(
                asio::buffer(buffer, buffer_size),
                sender_endpoint,
                0,
                ec
            );

            if (ec) {
                if (ec == asio::error::would_block) {
                    return 0;
                }
                return -1;
            }

            if (bytes_received > 0) {
                sender_ip = sender_endpoint.address().to_string();
                sender_port = sender_endpoint.port();
            }

            return static_cast<ssize_t>(bytes_received);
        } catch (const std::exception&) {
            return -1;
        }
    }

    void send_packet(const uint8_t* data, size_t size, const std::string& ip, uint16_t port) {
        try {
            asio::ip::udp::endpoint destination(
                asio::ip::address::from_string(ip),
                port
            );

            asio::error_code ec;
            socket_.send_to(asio::buffer(data, size), destination, 0, ec);
        } catch (const std::exception&) {
            // Ignore send errors
        }
    }

private:
    asio::io_context& io_context_;
    asio::ip::udp::socket socket_;
};

int main(int argc, char* argv[]) {
    uint16_t port = 4242;
    if (argc > 1) port = std::atoi(argv[1]);

    try {
        asio::io_context io_context;
        UdpServer server(io_context, port);

            std::cout << "[Server] Started on port " << port << std::endl;

        // Spawn blocks
        std::vector<Block> blocks = {
            {1000, 100, 100, 50, 30},
            {1001, 200, 300, -40, 60},
            {1002, 400, 200, 70, -50},
            {1003, 600, 400, -60, -40}
        };

        std::vector<Client> clients;
        uint32_t tick = 0;

        auto last_update = std::chrono::steady_clock::now();
        const float TICK_DURATION = 1.0f / 20.0f;  // 20 Hz

        std::cout << "[Server] Spawned " << blocks.size() << " blocks\n";
        std::cout << "[Server] Waiting for clients...\n";

        while (true) {
            auto now = std::chrono::steady_clock::now();
            float delta_time = std::chrono::duration<float>(now - last_update).count();

            // Receive packets
            uint8_t buffer[1024];
            std::string sender_ip;
            uint16_t sender_port;
            ssize_t bytes = server.receive(buffer, sizeof(buffer), sender_ip, sender_port);

            if (bytes > 0) {
                // Check if new client
                bool found = false;
                for (const auto& c : clients) {
                    if (c.ip == sender_ip && c.port == sender_port) {
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    clients.push_back({sender_ip, sender_port});
                    std::cout << "[Server] New client: " << sender_ip << ":" << sender_port << std::endl;
                }
            }

            // Update physics
            if (delta_time >= TICK_DURATION) {
                tick++;

                for (auto& block : blocks) {
                    block.x += block.vx * delta_time;
                    block.y += block.vy * delta_time;

                    if (block.x < 0 || block.x > 800) {
                        block.vx = -block.vx;
                        block.x = std::max(0.0f, std::min(800.0f, block.x));
                    }
                    if (block.y < 0 || block.y > 600) {
                        block.vy = -block.vy;
                        block.y = std::max(0.0f, std::min(600.0f, block.y));
                    }
                }

                // Send updates to all clients
                for (const auto& block : blocks) {
                    StateUpdateMessage msg;
                    msg.type = MessageType::STATE_UPDATE;
                    msg.entity_id = block.id;
                    msg.pos_x = block.x;
                    msg.pos_y = block.y;
                    msg.vel_x = block.vx;
                    msg.vel_y = block.vy;
                    msg.tick = tick;

                    for (const auto& client : clients) {
                        server.send_packet((uint8_t*)&msg, sizeof(msg),
                                  client.ip, client.port);
                    }
                }

                if (tick % 20 == 0) {
                    std::cout << "[Server] Tick " << tick
                             << " (clients: " << clients.size() << ")\n";
                }

                last_update = now;
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    } catch (const std::exception& e) {
        std::cerr << "Failed to create socket: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
