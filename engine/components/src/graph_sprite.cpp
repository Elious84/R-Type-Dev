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

            sprite::sprite(const std::string& texturePath) {
                texture = LoadTexture(texturePath.c_str());
                if (texture.id != 0) {
                    loaded = true;
                    source = {0, 0, (float)texture.width, (float)texture.height};
                }
            }

            sprite::sprite(const std::string& texturePath, Rectangle srcRect) {
                texture = LoadTexture(texturePath.c_str());
                if (texture.id != 0) {
                    loaded = true;
                    source = srcRect;
                }
            }

            sprite::~sprite() {
                if (loaded && texture.id != 0) {
                    UnloadTexture(texture);
                }
            }

            sprite::sprite(sprite&& other) noexcept
                : texture(other.texture), source(other.source),
                  tint(other.tint), loaded(other.loaded) {
                other.loaded = false;
                other.texture.id = 0;
            }

            sprite& sprite::operator=(sprite&& other) noexcept {
                if (this != &other) {
                    if (loaded && texture.id != 0) {
                        UnloadTexture(texture);
                    }
                    texture = other.texture;
                    source = other.source;
                    tint = other.tint;
                    loaded = other.loaded;
                    other.loaded = false;
                    other.texture.id = 0;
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
                if (loaded && texture.id != 0) {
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
                    if (loaded && texture.id != 0) {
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
