/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Simple network client with Raylib visualization
*/

#include "net_transport.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
#include "sim_position.hpp"
#include "sim_velocity.hpp"
#include <raylib.h>
#include <iostream>
#include <vector>
#include <map>
#include <chrono>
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
    position target_pos;
    velocity vel;
    float interp_time;
    float interp_duration;
    Color color;
};

class SimpleClient {
private:
    int socket_fd;
    net_connection server;
    std::map<uint32_t, Block> blocks;
    const float INTERP_DURATION = 0.1f;

    Color get_color_for_id(uint32_t id) {
        switch (id % 4) {
            case 0: return RED;
            case 1: return BLUE;
            case 2: return GREEN;
            case 3: return YELLOW;
            default: return WHITE;
        }
    }

public:
    SimpleClient(const std::string& server_ip, uint16_t server_port) : socket_fd(-1) {
        socket_fd = create_udp_socket(0, true);
        if (socket_fd < 0) {
            throw std::runtime_error("Failed to create socket");
        }

        server.ip_address = server_ip;
        server.port = server_port;
        server.state = connection_state::CONNECTING;

        std::cout << "[Client] Connecting to " << server_ip << ":" << server_port << std::endl;

        // Send connect message
        uint8_t connect_msg = static_cast<uint8_t>(MessageType::CONNECT);
        send_udp_packet(socket_fd, &connect_msg, 1, server.ip_address, server.port);
    }

    ~SimpleClient() {
        if (socket_fd >= 0) {
            close_udp_socket(socket_fd);
        }
    }

    void process_packets() {
        const size_t BUFFER_SIZE = 4096;
        uint8_t buffer[BUFFER_SIZE];

        while (true) {
            std::string sender_ip;
            uint16_t sender_port;

            ssize_t bytes = receive_udp_packet(socket_fd, buffer, BUFFER_SIZE,
                                               sender_ip, sender_port);

            if (bytes <= 0) break;

            if (bytes >= static_cast<ssize_t>(sizeof(StateUpdateMessage))) {
                StateUpdateMessage msg;
                std::memcpy(&msg, buffer, sizeof(StateUpdateMessage));

                if (msg.type == MessageType::STATE_UPDATE) {
                    auto it = blocks.find(msg.entity_id);
                    if (it == blocks.end()) {
                        Block block;
                        block.id = msg.entity_id;
                        block.pos = {msg.pos_x, msg.pos_y};
                        block.target_pos = {msg.pos_x, msg.pos_y};
                        block.vel = {msg.vel_x, msg.vel_y};
                        block.interp_time = 0.0f;
                        block.interp_duration = INTERP_DURATION;
                        block.color = get_color_for_id(msg.entity_id);
                        blocks[msg.entity_id] = block;
                    } else {
                        Block& block = it->second;
                        block.pos = block.target_pos;  // Snap to last target
                        block.target_pos = {msg.pos_x, msg.pos_y};
                        block.vel = {msg.vel_x, msg.vel_y};
                        block.interp_time = 0.0f;
                    }
                }
            }
        }
    }

    void update_interpolation(float delta_time) {
        for (auto& [id, block] : blocks) {
            if (block.interp_time < block.interp_duration) {
                block.interp_time += delta_time;
                float t = block.interp_time / block.interp_duration;
                t = std::min(1.0f, t);

                // Linear interpolation
                block.pos.x = block.pos.x + (block.target_pos.x - block.pos.x) * t;
                block.pos.y = block.pos.y + (block.target_pos.y - block.pos.y) * t;
            } else {
                block.pos = block.target_pos;
            }
        }
    }

    void draw() {
        BeginDrawing();
        ClearBackground(BLACK);

        // Draw borders
        DrawRectangleLines(0, 0, 800, 600, DARKGRAY);

        // Draw blocks
        for (const auto& [id, block] : blocks) {
            DrawRectangle(block.pos.x - 20, block.pos.y - 20, 40, 40, block.color);

            // Draw ID
            std::string id_str = std::to_string(id);
            DrawText(id_str.c_str(), block.pos.x - 10, block.pos.y - 5, 20, BLACK);

            // Draw velocity vector
            DrawLine(block.pos.x, block.pos.y,
                    block.pos.x + block.vel.x * 0.5f,
                    block.pos.y + block.vel.y * 0.5f,
                    WHITE);
        }

        // Draw info
        DrawText("R-Type Network Client", 10, 10, 20, WHITE);
        std::string count = "Blocks: " + std::to_string(blocks.size());
        DrawText(count.c_str(), 10, 35, 20, WHITE);
        DrawText("ESC to quit", 10, 570, 20, GRAY);

        EndDrawing();
    }

    void run() {
        InitWindow(800, 600, "R-Type Network Client - Raylib");
        SetTargetFPS(60);

        std::cout << "[Client] Running with Raylib..." << std::endl;

        while (!WindowShouldClose()) {
            float delta_time = GetFrameTime();

            process_packets();
            update_interpolation(delta_time);
            draw();
        }

        CloseWindow();
    }
};

int main(int argc, char* argv[]) {
    std::string server_ip = "127.0.0.1";
    uint16_t server_port = 4242;

    if (argc > 1) server_ip = argv[1];
    if (argc > 2) server_port = static_cast<uint16_t>(std::atoi(argv[2]));

    try {
        SimpleClient client(server_ip, server_port);
        client.run();
    } catch (const std::exception& e) {
        std::cerr << "[Client] Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
