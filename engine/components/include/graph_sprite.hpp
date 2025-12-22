/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Sprite Components
*/

#ifndef GRAPH_SPRITE_HPP_
#define GRAPH_SPRITE_HPP_

#include <raylib.h>
#include <string>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Sprite component for rendering textures
             */
            struct sprite {
                Texture2D texture;              ///< Raylib texture
                Rectangle source{0, 0, 0, 0};  ///< Source rectangle in texture
                Color tint{WHITE};              ///< Color tint/modulation
                bool loaded{false};             ///< Whether texture is loaded

                /**
                 * @brief Default constructor
                 */
                sprite() = default;

                /**
                 * @brief Constructor with texture path
                 * @param texturePath Path to the texture file
                 */
                sprite(const std::string& texturePath);

                /**
                 * @brief Constructor with texture and source rect
                 * @param texturePath Path to the texture file
                 * @param srcRect Source rectangle for sprite sheet
                 */
                sprite(const std::string& texturePath, Rectangle srcRect);

                /**
                 * @brief Destructor - unloads texture
                 */
                ~sprite();

                // Prevent copying (textures should not be copied)
                sprite(const sprite&) = delete;
                sprite& operator=(const sprite&) = delete;

                // Allow moving
                sprite(sprite&& other) noexcept;
                sprite& operator=(sprite&& other) noexcept;
            };

            /**
             * @brief Tiled sprite for repeating textures
             */
            struct tiled_sprite {
                Texture2D texture;              ///< Texture to tile
                Vector2 tileSize{1.0f, 1.0f};  ///< Size of each tile
                Vector2 repeatCount{1.0f, 1.0f}; ///< Number of repetitions
                Color tint{WHITE};              ///< Color tint
                bool loaded{false};             ///< Whether texture is loaded

                /**
                 * @brief Default constructor
                 */
                tiled_sprite() = default;

                /**
                 * @brief Constructor with texture path
                 * @param texturePath Path to the texture file
                 * @param repeat Repetition count
                 */
                tiled_sprite(const std::string& texturePath, Vector2 repeat);

                /**
                 * @brief Destructor
                 */
                ~tiled_sprite();

                // Prevent copying
                tiled_sprite(const tiled_sprite&) = delete;
                tiled_sprite& operator=(const tiled_sprite&) = delete;

                // Allow moving
                tiled_sprite(tiled_sprite&& other) noexcept;
                tiled_sprite& operator=(tiled_sprite&& other) noexcept;
            };

            /**
             * @brief Alpha/opacity component for transparency control
             */
            struct alpha {
                float opacity{1.0f};            ///< Opacity value (0.0 = transparent, 1.0 = opaque)

                /**
                 * @brief Default constructor
                 */
                alpha() = default;

                /**
                 * @brief Constructor with opacity value
                 * @param op Opacity value (0.0 to 1.0)
                 */
                alpha(float op) : opacity(op) {}
            };

            /**
             * @brief Sprite flip component for mirroring
             */
            struct flip {
                bool horizontal{false};         ///< Flip horizontally
                bool vertical{false};           ///< Flip vertically

                /**
                 * @brief Default constructor
                 */
                flip() = default;

                /**
                 * @brief Constructor with flip flags
                 * @param h Flip horizontally
                 * @param v Flip vertically
                 */
                flip(bool h, bool v = false) : horizontal(h), vertical(v) {}
            };

            /**
             * @brief Visibility component
             */
            struct visible {
                bool isVisible{true};           ///< Is entity visible

                /**
                 * @brief Default constructor
                 */
                visible() = default;

                /**
                 * @brief Constructor with visibility
                 * @param vis Initial visibility state
                 */
                visible(bool vis) : isVisible(vis) {}
            };

            /**
             * @brief Layer/Z-order component for rendering order
             */
            struct render_layer {
                int layer{0};                   ///< Layer index (higher = drawn on top)

                /**
                 * @brief Default constructor
                 */
                render_layer() = default;

                /**
                 * @brief Constructor with layer
                 * @param l Layer index
                 */
                render_layer(int l) : layer(l) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_SPRITE_HPP_ */
