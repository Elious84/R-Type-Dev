/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyRenderer
*/

#include "LobbyRenderer.hpp"
#include <iostream>

rtype::engine::LobbyRenderer::LobbyRenderer()
{
    // Initialize with empty texture - will be loaded lazily when needed
    _playerSpriteSheet.id = 0;
    _textureLoaded = false;
}

rtype::engine::LobbyRenderer::~LobbyRenderer()
{
    if (_playerSpriteSheet.id != 0) {
        UnloadTexture(_playerSpriteSheet);
    }
}

void rtype::engine::LobbyRenderer::render(const std::vector<rtype::engine::network::player_t>& players)
{
    // Load texture lazily on first render (after window is initialized)
    if (!_textureLoaded && IsWindowReady()) {
        loadTexture();
    }

    // Don't render if texture not loaded (server side or window not ready)
    if (_playerSpriteSheet.id == 0) {
        return;
    }

    // Lobby title
    std::string title = "LOBBY - Press SPACE to toggle READY";
    DrawText(title.data(), 200, 50, 30, WHITE);

    int x = 200;
    int y = 150;
    constexpr int spacing = 150;

    for (const auto& player : players) {
        renderPlayer(player, x, y);
        x += spacing;
    }

    std::string waitingText = "Waiting for all players to be ready...";
    DrawText(waitingText.data(), 180, 400, 20, GRAY);
}

void rtype::engine::LobbyRenderer::loadTexture()
{
    if (!IsWindowReady()) {
        std::cerr << "[LobbyRenderer] Cannot load texture - window not ready" << std::endl;
        return;
    }

    _playerSpriteSheet = LoadTexture("engine/assets/sprites/sprite-players.gif");

    if (_playerSpriteSheet.id == 0) {
        std::cerr << "[LobbyRenderer] Failed to load player sprite sheet" << std::endl;
        _textureLoaded = false;
    } else {
        _textureLoaded = true;
        std::cout << "[LobbyRenderer] Player sprite sheet loaded successfully" << std::endl;
    }
}

Rectangle rtype::engine::LobbyRenderer::getPlayerSpriteRect(uint8_t clientId) const
{
    // Sprite sheet: 5 rows (players) x 5 columns (animations)
    // For lobby, use column 2 (neutral position, 0-indexed)
    int row = (clientId - 1) % 5;  // Player 1 = row 0, Player 2 = row 1, etc.
    int col = 2;  // Middle column = neutral position

    return Rectangle{
        static_cast<float>(col * SPRITE_WIDTH),
        static_cast<float>(row * SPRITE_HEIGHT),
        static_cast<float>(SPRITE_WIDTH),
        static_cast<float>(SPRITE_HEIGHT)
    };
}

void rtype::engine::LobbyRenderer::renderPlayer(const rtype::engine::network::player_t& player, int x, int y)
{
    // Get sprite rectangle for this player
    Rectangle srcRect = getPlayerSpriteRect(player.client_id);

    // Draw player sprite (scaled up 3x for visibility)
    constexpr float scale = 3.0f;
    Rectangle destRect{
        static_cast<float>(x),
        static_cast<float>(y),
        SPRITE_WIDTH * scale,
        SPRITE_HEIGHT * scale
    };

    DrawTexturePro(_playerSpriteSheet, srcRect, destRect, Vector2{0, 0}, 0.0f, WHITE);

    // Draw player ID below sprite
    std::string idText = "P" + std::to_string(player.client_id);
    DrawText(idText.data(), x + 30, y + static_cast<int>(SPRITE_HEIGHT * scale) + 5, 20, WHITE);

    // Draw ready status
    std::string statusText = player.is_ready ? "READY" : "NOT READY";
    Color statusColor = player.is_ready ? GREEN : RED;
    DrawText(statusText.data(), x, y + static_cast<int>(SPRITE_HEIGHT * scale) + 30, 20, statusColor);
}
