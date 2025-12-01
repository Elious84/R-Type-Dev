/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Standalone client with Raylib (no ECS deps)
*/

#include <raylib.h>
#include <asio.hpp>
#include <iostream>
#include <map>
#include <cstring>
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
    float x, y;
    float target_x, target_y;
    float vx, vy;
    float interp_time;
    Color color;
};

class UdpClient {
public:
    UdpClient(asio::io_context& io_context)
        : io_context_(io_context)
        , socket_(io_context, asio::ip::udp::endpoint(asio::ip::udp::v4(), 0))
    {
        socket_.non_blocking(true);
    }

    void send_connect(const std::string& ip, uint16_t port) {
        try {
            server_endpoint_ = asio::ip::udp::endpoint(
                asio::ip::address::from_string(ip),
                port
            );

            uint8_t msg = static_cast<uint8_t>(MessageType::CONNECT);
            asio::error_code ec;
            socket_.send_to(asio::buffer(&msg, 1), server_endpoint_, 0, ec);
        } catch (const std::exception&) {
            // Ignore send errors
        }
    }

    ssize_t receive(uint8_t* buffer, size_t buffer_size) {
        try {
            asio::error_code ec;
            size_t bytes_received = socket_.receive(asio::buffer(buffer, buffer_size), 0, ec);

            if (ec) {
                if (ec == asio::error::would_block) {
                    return 0;
                }
                return -1;
            }

            return static_cast<ssize_t>(bytes_received);
        } catch (const std::exception&) {
            return -1;
        }
    }

private:
    asio::io_context& io_context_;
    asio::ip::udp::socket socket_;
    asio::ip::udp::endpoint server_endpoint_;
};

Color get_color(uint32_t id) {
    switch (id % 4) {
        case 0: return RED;
        case 1: return BLUE;
        case 2: return GREEN;
        case 3: return YELLOW;
        default: return WHITE;
    }
}

int main(int argc, char* argv[]) {
    std::string server_ip = "127.0.0.1";
    uint16_t server_port = 4242;

    if (argc > 1) server_ip = argv[1];
    if (argc > 2) server_port = std::atoi(argv[2]);

    try {
        asio::io_context io_context;
        UdpClient client(io_context);

        std::cout << "[Client] Connecting to " << server_ip << ":" << server_port << std::endl;

        // Send connect
        client.send_connect(server_ip, server_port);

        InitWindow(800, 600, "R-Type Network Client - Raylib");
        SetTargetFPS(60);

        std::map<uint32_t, Block> blocks;
        const float INTERP_DURATION = 0.1f;

        std::cout << "[Client] Running with Raylib...\n";

        while (!WindowShouldClose()) {
            float delta_time = GetFrameTime();

            // Receive packets
            uint8_t buffer[1024];
            ssize_t bytes = client.receive(buffer, sizeof(buffer));

            if (bytes >= static_cast<ssize_t>(sizeof(StateUpdateMessage))) {
                StateUpdateMessage msg;
                std::memcpy(&msg, buffer, sizeof(msg));

                if (msg.type == MessageType::STATE_UPDATE) {
                    auto it = blocks.find(msg.entity_id);
                    if (it == blocks.end()) {
                        Block block;
                        block.x = block.target_x = msg.pos_x;
                        block.y = block.target_y = msg.pos_y;
                        block.vx = msg.vel_x;
                        block.vy = msg.vel_y;
                        block.interp_time = 0.0f;
                        block.color = get_color(msg.entity_id);
                        blocks[msg.entity_id] = block;
                    } else {
                        Block& block = it->second;
                        block.x = block.target_x;
                        block.y = block.target_y;
                        block.target_x = msg.pos_x;
                        block.target_y = msg.pos_y;
                        block.vx = msg.vel_x;
                        block.vy = msg.vel_y;
                        block.interp_time = 0.0f;
                    }
                }
            }

            // Update interpolation
            for (auto& [id, block] : blocks) {
                if (block.interp_time < INTERP_DURATION) {
                    block.interp_time += delta_time;
                    float t = std::min(1.0f, block.interp_time / INTERP_DURATION);
                    block.x += (block.target_x - block.x) * t;
                    block.y += (block.target_y - block.y) * t;
                }
            }

            // Draw
            BeginDrawing();
            ClearBackground(BLACK);

            DrawRectangleLines(0, 0, 800, 600, DARKGRAY);

            for (const auto& [id, block] : blocks) {
                DrawRectangle(block.x - 20, block.y - 20, 40, 40, block.color);
                DrawLine(block.x, block.y,
                        block.x + block.vx * 0.5f,
                        block.y + block.vy * 0.5f,
                        WHITE);
                std::string id_str = std::to_string(id);
                DrawText(id_str.c_str(), block.x - 10, block.y - 5, 20, BLACK);
            }

            DrawText("R-Type Network Client", 10, 10, 20, WHITE);
            std::string count = "Blocks: " + std::to_string(blocks.size());
            DrawText(count.c_str(), 10, 35, 20, WHITE);
            DrawText("ESC to quit", 10, 570, 20, GRAY);

            EndDrawing();
        }

        CloseWindow();
    } catch (const std::exception& e) {
        std::cerr << "Failed to create socket: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
