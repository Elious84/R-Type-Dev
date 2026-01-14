/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyRenderer
*/

#ifndef LOBBYRENDERER_HPP_
#define LOBBYRENDERER_HPP_

#include <raylib.h>
#include <vector>
#include <string>
#include "net_data_packets.hpp"

namespace rtype::engine {
    /**
     * @brief Handles rendering of the lobby UI
     */
    class LobbyRenderer {
        public:
            /**
             * @brief Construct a new LobbyRenderer object
             */
            LobbyRenderer() = default;

            /**
             * @brief Destroy the LobbyRenderer object
             */
            ~LobbyRenderer() = default;

            /**
             * @brief Render the lobby UI
             *
             * @param players List of players in the lobby
             */
            void render(const std::vector<rtype::engine::network::player_t>& players);

        private:
            /**
             * @brief Get player color based on ID
             *
             * @param clientId Client ID
             * @return Color Player's color
             */
            Color getPlayerColor(uint8_t clientId) const;

            /**
             * @brief Render a single player in the lobby
             *
             * @param player Player data
             * @param x X position
             * @param y Y position
             */
            void renderPlayer(const rtype::engine::network::player_t& player, int x, int y) const;
    };
}

#endif /* !LOBBYRENDERER_HPP_ */
