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
     * @brief Configuration for LobbyRenderer sprites
     */
    struct LobbyConfig {
        std::string spriteSheetPath = "";
        int spriteWidth = 33;
        int spriteHeight = 17;
        int spritesPerRow = 5;
        float scale = 3.0f;
    };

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
             * @brief Configure the lobby renderer with game-specific assets
             *
             * @param config Configuration for lobby visuals
             */
            void configure(const LobbyConfig &config);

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
             * @brief Render a placeholder when no texture is available
             *
             * @param x X position
             * @param y Y position
             * @param clientId Client ID for color variation
             */
            void renderPlaceholder(int x, int y, uint8_t clientId);

            /**
             * @brief Lobby configuration
             */
            LobbyConfig _config;

            /**
             * @brief Player sprite sheet texture
             */
            Texture2D _playerSpriteSheet;

            /**
             * @brief Whether texture has been loaded
             */
            bool _textureLoaded;

            /**
             * @brief Whether lobby has been configured
             */
            bool _configured;
    };
}

#endif /* !LOBBYRENDERER_HPP_ */
