/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Standalone network server (no ECS deps)
*/

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <iostream>
#include <vector>
#include <cstring>
#include <chrono>
#include <thread>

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

int create_socket(uint16_t port) {
    int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (sockfd < 0) return -1;

    int flags = fcntl(sockfd, F_GETFL, 0);
    fcntl(sockfd, F_SETFL, flags | O_NONBLOCK);

    struct sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        close(sockfd);
        return -1;
    }

    return sockfd;
}

void send_packet(int sockfd, const uint8_t* data, size_t size,
                const std::string& ip, uint16_t port) {
    struct sockaddr_in dest;
    std::memset(&dest, 0, sizeof(dest));
    dest.sin_family = AF_INET;
    dest.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &dest.sin_addr);

    sendto(sockfd, data, size, 0, (struct sockaddr*)&dest, sizeof(dest));
}

int main(int argc, char* argv[]) {
    uint16_t port = 4242;
    if (argc > 1) port = std::atoi(argv[1]);

    int sockfd = create_socket(port);
    if (sockfd < 0) {
        std::cerr << "Failed to create socket\n";
        return 1;
    }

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
        struct sockaddr_in from;
        socklen_t fromlen = sizeof(from);
        ssize_t bytes = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                                (struct sockaddr*)&from, &fromlen);

        if (bytes > 0) {
            char ip_str[INET_ADDRSTRLEN];
            inet_ntop(AF_INET, &from.sin_addr, ip_str, INET_ADDRSTRLEN);
            uint16_t client_port = ntohs(from.sin_port);

            // Check if new client
            bool found = false;
            for (const auto& c : clients) {
                if (c.ip == ip_str && c.port == client_port) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                clients.push_back({ip_str, client_port});
                std::cout << "[Server] New client: " << ip_str << ":" << client_port << std::endl;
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
                    send_packet(sockfd, (uint8_t*)&msg, sizeof(msg),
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

    close(sockfd);
    return 0;
}
