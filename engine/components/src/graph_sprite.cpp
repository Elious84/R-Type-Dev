/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Sprite Components Implementation
*/

#include "graph_sprite.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            // ========== sprite implementation ==========

            sprite::sprite(const std::string& texturePath) 
                : texturePath(texturePath), hasSourceRect(false) {
                // Don't load texture in constructor - load lazily when window is ready
                loaded = false;
                texture.id = 0;
                source = {0, 0, 0, 0};
                initialSourceRect = {0, 0, 0, 0};
            }

            sprite::sprite(const std::string& texturePath, Rectangle srcRect)
                : texturePath(texturePath), hasSourceRect(true), initialSourceRect(srcRect) {
                // Don't load texture in constructor - load lazily when window is ready
                loaded = false;
                texture.id = 0;
                source = srcRect;
            }

            bool sprite::loadTexture() {
                // Only load if not already loaded, window is ready, and path is valid
                if (loaded || !IsWindowReady() || texturePath.empty()) {
                    return loaded;
                }

                texture = LoadTexture(texturePath.c_str());
                if (texture.id != 0) {
                    loaded = true;
                    if (hasSourceRect) {
                        source = initialSourceRect;
                    } else {
                        source = {0, 0, (float)texture.width, (float)texture.height};
                    }
                    return true;
                }
                return false;
            }

            sprite::~sprite() {
                // Only unload texture if window is still initialized (Raylib requires this)
                if (loaded && texture.id != 0 && IsWindowReady()) {
                    UnloadTexture(texture);
                }
            }

            sprite::sprite(sprite&& other) noexcept
                : texture(other.texture), source(other.source),
                  tint(other.tint), loaded(other.loaded),
                  texturePath(std::move(other.texturePath)),
                  hasSourceRect(other.hasSourceRect),
                  initialSourceRect(other.initialSourceRect) {
                other.loaded = false;
                other.texture.id = 0;
                other.texturePath.clear();
                other.hasSourceRect = false;
            }

            sprite& sprite::operator=(sprite&& other) noexcept {
                if (this != &other) {
                    if (loaded && texture.id != 0 && IsWindowReady()) {
                        UnloadTexture(texture);
                    }
                    texture = other.texture;
                    source = other.source;
                    tint = other.tint;
                    loaded = other.loaded;
                    texturePath = std::move(other.texturePath);
                    hasSourceRect = other.hasSourceRect;
                    initialSourceRect = other.initialSourceRect;
                    other.loaded = false;
                    other.texture.id = 0;
                    other.texturePath.clear();
                    other.hasSourceRect = false;
                }
                return *this;
            }

            // ========== tiled_sprite implementation ==========

            tiled_sprite::tiled_sprite(const std::string& texturePath, Vector2 repeat)
                : repeatCount(repeat) {
                texture = LoadTexture(texturePath.c_str());
                if (texture.id != 0) {
                    loaded = true;
                    tileSize = {(float)texture.width, (float)texture.height};
                }
            }

            tiled_sprite::~tiled_sprite() {
                // Only unload texture if window is still initialized (Raylib requires this)
                if (loaded && texture.id != 0 && IsWindowReady()) {
                    UnloadTexture(texture);
                }
            }

            tiled_sprite::tiled_sprite(tiled_sprite&& other) noexcept
                : texture(other.texture), tileSize(other.tileSize),
                  repeatCount(other.repeatCount), tint(other.tint),
                  loaded(other.loaded) {
                other.loaded = false;
                other.texture.id = 0;
            }

            tiled_sprite& tiled_sprite::operator=(tiled_sprite&& other) noexcept {
                if (this != &other) {
                    if (loaded && texture.id != 0 && IsWindowReady()) {
                        UnloadTexture(texture);
                    }
                    texture = other.texture;
                    tileSize = other.tileSize;
                    repeatCount = other.repeatCount;
                    tint = other.tint;
                    loaded = other.loaded;
                    other.loaded = false;
                    other.texture.id = 0;
                }
                return *this;
            }

        } // namespace component
    } // namespace engine
} // namespace rtype
