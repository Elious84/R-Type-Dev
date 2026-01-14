/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyRenderer
*/

#include "LobbyRenderer.hpp"

void rtype::engine::LobbyRenderer::render(const std::vector<rtype::engine::network::player_t>& players)
{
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

Color rtype::engine::LobbyRenderer::getPlayerColor(uint8_t clientId) const
{
    switch (clientId) {
        case 1: return GREEN;   // Player 1: green
        case 2: return RED;     // Player 2: red
        case 3: return BLUE;    // Player 3: blue
        case 4: return YELLOW;  // Player 4: yellow
        default: return WHITE;
    }
}

void rtype::engine::LobbyRenderer::renderPlayer(const rtype::engine::network::player_t& player, int x, int y) const
{
    Color playerColor = getPlayerColor(player.client_id);

    // Draw player square
    DrawRectangle(x, y, 50, 50, playerColor);
    DrawRectangleLines(x, y, 50, 50, WHITE);

    // Draw player ID
    std::string idText = "P" + std::to_string(player.client_id);
    DrawText(idText.data(), x + 15, y + 15, 20, BLACK);

    // Draw ready status
    std::string statusText = player.is_ready ? "READY" : "NOT READY";
    Color statusColor = player.is_ready ? GREEN : RED;
    DrawText(statusText.data(), x - 10, y + 60, 20, statusColor);
}
