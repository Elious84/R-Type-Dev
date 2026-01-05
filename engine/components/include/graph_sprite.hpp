/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Sprite Components
**
** ECS ARCHITECTURE NOTES:
** =======================
** These components are now PURE DATA with no resource management.
** They store handles (lightweight IDs) instead of actual GPU resources.
**
** Benefits:
** 1. Trivially copyable - can be serialized, sent over network
** 2. No RAII complexity - default copy/move/destruct work fine
** 3. Smaller memory footprint - 4 byte handle vs 20 byte Texture2D
** 4. Shared resources - multiple entities can reference same texture
** 5. Cache friendly - smaller components = more fit in cache line
**
** The ResourceManager owns all actual GPU resources.
*/

#ifndef GRAPH_SPRITE_HPP_
#define GRAPH_SPRITE_HPP_

#include <raylib.h>
#include "ResourceHandles.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Sprite component for rendering textures
             *
             * This is now a pure data component with no resource ownership.
             * The texture is managed by ResourceManager and referenced via handle.
             *
             * Memory layout:
             *   TextureHandle: 4 bytes
             *   Rectangle:     16 bytes (4 floats)
             *   Color:         4 bytes
             *   Total:         24 bytes (fits in half a cache line)
             *
             * vs old layout:
             *   Texture2D:     20 bytes
             *   Rectangle:     16 bytes
             *   Color:         4 bytes
             *   bool:          1 byte + padding
             *   Total:         ~44 bytes
             */
            struct sprite {
                resource::TextureHandle textureHandle{};  ///< Handle to texture in ResourceManager
                Rectangle source{0, 0, 0, 0};             ///< Source rectangle in texture
                Color tint{WHITE};                        ///< Color tint/modulation

                /**
                 * @brief Default constructor - creates empty sprite
                 */
                sprite() = default;

                /**
                 * @brief Constructor with texture handle
                 * @param handle Handle from ResourceManager::loadTexture
                 */
                explicit sprite(resource::TextureHandle handle)
                    : textureHandle(handle) {}

                /**
                 * @brief Constructor with handle and source rectangle
                 * @param handle Handle from ResourceManager::loadTexture
                 * @param srcRect Source rectangle in texture
                 */
                sprite(resource::TextureHandle handle, Rectangle srcRect)
                    : textureHandle(handle), source(srcRect) {}

                /**
                 * @brief Constructor with handle, source rectangle, and tint
                 * @param handle Handle from ResourceManager::loadTexture
                 * @param srcRect Source rectangle in texture
                 * @param color Color tint
                 */
                sprite(resource::TextureHandle handle, Rectangle srcRect, Color color)
                    : textureHandle(handle), source(srcRect), tint(color) {}

                /**
                 * @brief Check if this sprite has a valid texture
                 * @return true if texture handle is valid
                 */
                [[nodiscard]] bool isValid() const noexcept {
                    return textureHandle.isValid();
                }

                // Default copy/move are fine - we're just copying handles!
                sprite(const sprite&) = default;
                sprite& operator=(const sprite&) = default;
                sprite(sprite&&) = default;
                sprite& operator=(sprite&&) = default;
                ~sprite() = default;
            };

            /**
             * @brief Tiled sprite for repeating textures
             */
            struct tiled_sprite {
                resource::TextureHandle textureHandle{};  ///< Handle to texture
                Vector2 tileSize{1.0f, 1.0f};             ///< Size of each tile
                Vector2 repeatCount{1.0f, 1.0f};          ///< Number of repetitions
                Color tint{WHITE};                        ///< Color tint

                /**
                 * @brief Default constructor
                 */
                tiled_sprite() = default;

                /**
                 * @brief Constructor with handle and repeat count
                 * @param handle Handle from ResourceManager::loadTexture
                 * @param repeat Number of repetitions
                 */
                tiled_sprite(resource::TextureHandle handle, Vector2 repeat)
                    : textureHandle(handle), repeatCount(repeat) {}

                /**
                 * @brief Constructor with handle, tile size, and repeat
                 * @param handle Handle from ResourceManager::loadTexture
                 * @param tile Size of each tile
                 * @param repeat Number of repetitions
                 */
                tiled_sprite(resource::TextureHandle handle, Vector2 tile, Vector2 repeat)
                    : textureHandle(handle), tileSize(tile), repeatCount(repeat) {}

                /**
                 * @brief Check if this tiled sprite has a valid texture
                 */
                [[nodiscard]] bool isValid() const noexcept {
                    return textureHandle.isValid();
                }

                // Default copy/move are fine
                tiled_sprite(const tiled_sprite&) = default;
                tiled_sprite& operator=(const tiled_sprite&) = default;
                tiled_sprite(tiled_sprite&&) = default;
                tiled_sprite& operator=(tiled_sprite&&) = default;
                ~tiled_sprite() = default;
            };

            /**
             * @brief Alpha/opacity component for transparency control
             */
            struct alpha {
                float opacity{1.0f};  ///< Opacity value (0.0 = transparent, 1.0 = opaque)

                /**
                 * @brief Default constructor
                 */
                alpha() = default;

                /**
                 * @brief Constructor with opacity value
                 * @param op Opacity value (0.0 to 1.0)
                 */
                explicit alpha(float op) : opacity(op) {}
            };

            /**
             * @brief Sprite flip component for mirroring
             */
            struct flip {
                bool horizontal{false};  ///< Flip horizontally
                bool vertical{false};    ///< Flip vertically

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
                bool isVisible{true};  ///< Is entity visible

                /**
                 * @brief Default constructor
                 */
                visible() = default;

                /**
                 * @brief Constructor with visibility
                 * @param vis Initial visibility state
                 */
                explicit visible(bool vis) : isVisible(vis) {}
            };

            /**
             * @brief Layer/Z-order component for rendering order
             */
            struct render_layer {
                int layer{0};  ///< Layer index (higher = drawn on top)

                /**
                 * @brief Default constructor
                 */
                render_layer() = default;

                /**
                 * @brief Constructor with layer
                 * @param l Layer index
                 */
                explicit render_layer(int l) : layer(l) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_SPRITE_HPP_ */
