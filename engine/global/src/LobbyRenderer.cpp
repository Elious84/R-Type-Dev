/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyRenderer
*/

#include "LobbyRenderer.hpp"
#include <iostream>

rtype::engine::LobbyRenderer::LobbyRenderer()
    : _textureLoaded(false), _configured(false)
{
    _playerSpriteSheet.id = 0;
}

rtype::engine::LobbyRenderer::~LobbyRenderer()
{
    if (_playerSpriteSheet.id != 0) {
        UnloadTexture(_playerSpriteSheet);
    }
}

void rtype::engine::LobbyRenderer::configure(const LobbyConfig &config)
{
    _config = config;
    _configured = true;

    // If texture was already loaded, unload it before loading new one
    if (_textureLoaded && _playerSpriteSheet.id != 0) {
        UnloadTexture(_playerSpriteSheet);
        _playerSpriteSheet.id = 0;
        _textureLoaded = false;
    }
}

void rtype::engine::LobbyRenderer::render(const std::vector<rtype::engine::network::player_t>& players)
{
    // Load texture lazily on first render (after window is initialized)
    if (!_textureLoaded && IsWindowReady() && _configured && !_config.spriteSheetPath.empty()) {
        loadTexture();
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

    if (!_configured || _config.spriteSheetPath.empty()) {
        std::cerr << "[LobbyRenderer] Cannot load texture - no sprite path configured" << std::endl;
        return;
    }

    _playerSpriteSheet = LoadTexture(_config.spriteSheetPath.c_str());

    if (_playerSpriteSheet.id == 0) {
        std::cerr << "[LobbyRenderer] Failed to load player sprite sheet: " << _config.spriteSheetPath << std::endl;
        _textureLoaded = false;
    } else {
        _textureLoaded = true;
        std::cout << "[LobbyRenderer] Player sprite sheet loaded: " << _config.spriteSheetPath << std::endl;
    }
}

Rectangle rtype::engine::LobbyRenderer::getPlayerSpriteRect(uint8_t clientId) const
{
    // For lobby, use column 2 (neutral position, 0-indexed)
    int row = (clientId - 1) % _config.spritesPerRow;
    int col = 2;  // Middle column = neutral position

    return Rectangle{
        static_cast<float>(col * _config.spriteWidth),
        static_cast<float>(row * _config.spriteHeight),
        static_cast<float>(_config.spriteWidth),
        static_cast<float>(_config.spriteHeight)
    };
}

void rtype::engine::LobbyRenderer::renderPlayer(const rtype::engine::network::player_t& player, int x, int y)
{
    if (_textureLoaded && _playerSpriteSheet.id != 0) {
        // Get sprite rectangle for this player
        Rectangle srcRect = getPlayerSpriteRect(player.client_id);

        // Draw player sprite (scaled)
        Rectangle destRect{
            static_cast<float>(x),
            static_cast<float>(y),
            _config.spriteWidth * _config.scale,
            _config.spriteHeight * _config.scale
        };

        DrawTexturePro(_playerSpriteSheet, srcRect, destRect, Vector2{0, 0}, 0.0f, WHITE);
    } else {
        // Fallback: draw colored placeholder
        renderPlaceholder(x, y, player.client_id);
    }

    // Draw player ID below sprite
    std::string idText = "P" + std::to_string(player.client_id);
    DrawText(idText.data(), x + 30, y + static_cast<int>(_config.spriteHeight * _config.scale) + 5, 20, WHITE);

    // Draw ready status
    std::string statusText = player.is_ready ? "READY" : "NOT READY";
    Color statusColor = player.is_ready ? GREEN : RED;
    DrawText(statusText.data(), x, y + static_cast<int>(_config.spriteHeight * _config.scale) + 30, 20, statusColor);
}

void rtype::engine::LobbyRenderer::renderPlaceholder(int x, int y, uint8_t clientId)
{
    // Fallback: draw colored rectangle when no texture
    Color colors[] = {RED, BLUE, GREEN, YELLOW};
    Color color = colors[(clientId - 1) % 4];
    DrawRectangle(x, y, static_cast<int>(_config.spriteWidth * _config.scale),
                  static_cast<int>(_config.spriteHeight * _config.scale), color);
}
