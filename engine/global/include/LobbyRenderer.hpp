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
            LobbyRenderer();

            /**
             * @brief Destroy the LobbyRenderer object
             */
            ~LobbyRenderer();

            /**
             * @brief Render the lobby UI
             *
             * @param players List of players in the lobby
             */
            void render(const std::vector<rtype::engine::network::player_t>& players);

        private:
            /**
             * @brief Load sprite sheet texture (lazy loading)
             */
            void loadTexture();

            /**
             * @brief Get player sprite rectangle from sprite sheet
             *
             * @param clientId Client ID (1-4)
             * @return Rectangle Source rectangle for the sprite
             */
            Rectangle getPlayerSpriteRect(uint8_t clientId) const;

            /**
             * @brief Render a single player in the lobby
             *
             * @param player Player data
             * @param x X position
             * @param y Y position
             */
            void renderPlayer(const rtype::engine::network::player_t& player, int x, int y);

            /**
             * @brief Player sprite sheet texture
             */
            Texture2D _playerSpriteSheet;

            /**
             * @brief Whether texture has been loaded
             */
            bool _textureLoaded;

            /**
             * @brief Sprite dimensions
             */
            static constexpr int SPRITE_WIDTH = 33;
            static constexpr int SPRITE_HEIGHT = 17;
    };
}

#endif /* !LOBBYRENDERER_HPP_ */
