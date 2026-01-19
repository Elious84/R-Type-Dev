/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rendering Systems Implementation
*/

#include "graph_render_sys.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void sprite_render_system(
                const float &,
                rtype::engine::Registry& registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites
            ) {
                // Get scrolling_background components to exclude backgrounds from this system
                auto& scrollingBgs = registry.getComponents<rtype::engine::component::scrolling_background>();
                
                for (auto&& [entityId, transform, sprite] : rtype::IndexedZipper(transforms, sprites)) {
                    // Skip entities with scrolling_background (they are rendered by scrolling_background_render_system)
                    if (entityId < scrollingBgs.size() && scrollingBgs[entityId].has_value()) {
                        continue;
                    }
                    
                    // Load texture lazily if not already loaded
                    if (!sprite.loaded) {
                        if (!sprite.loadTexture()) continue;
                    }

                    // Calculate destination rectangle
                    Rectangle dest = {
                        transform.position.x,
                        transform.position.y,
                        sprite.source.width * transform.scale.x,
                        sprite.source.height * transform.scale.y
                    };

                    // Draw the sprite
                    DrawTexturePro(
                        sprite.texture,
                        sprite.source,
                        dest,
                        transform.origin,
                        transform.rotation,
                        sprite.tint
                    );
                }
            }

            void animated_sprite_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::animated_sprite>& animations
            ) {
                for (auto&& [transform, anim] : rtype::Zipper(transforms, animations)) {
                    if (!anim.loaded) continue;

                    // Calculate frame position in sprite sheet
                    int frameX = (anim.currentFrameIndex % anim.framesPerRow);
                    int frameY = (anim.currentFrameIndex / anim.framesPerRow);

                    Rectangle source = {
                        frameX * anim.frameSize.width,
                        frameY * anim.frameSize.height,
                        anim.frameSize.width,
                        anim.frameSize.height
                    };

                    // Calculate destination rectangle
                    Rectangle dest = {
                        transform.position.x,
                        transform.position.y,
                        anim.frameSize.width * transform.scale.x,
                        anim.frameSize.height * transform.scale.y
                    };

                    // Draw the current animation frame
                    DrawTexturePro(
                        anim.texture,
                        source,
                        dest,
                        transform.origin,
                        transform.rotation,
                        anim.tint
                    );
                }
            }

            void shape_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::shape_renderer>& shapes
            ) {
                for (auto&& [transform, shape] : rtype::Zipper(transforms, shapes)) {
                    using ShapeType = rtype::engine::component::shape_renderer::ShapeType;

                    switch (shape.type) {
                        case ShapeType::RECTANGLE: {
                            Rectangle rect = {
                                transform.position.x,
                                transform.position.y,
                                shape.size.x * transform.scale.x,
                                shape.size.y * transform.scale.y
                            };
                            if (shape.filled) {
                                // Use DrawRectanglePro for rotation support
                                DrawRectanglePro(rect, transform.origin, transform.rotation, shape.color);
                            } else {
                                if (transform.rotation == 0.0f) {
                                    DrawRectangleLinesEx(rect, shape.thickness, shape.color);
                                } else {
                                    DrawRectanglePro(rect, transform.origin, transform.rotation, shape.color);
                                }
                            }
                            break;
                        }
                        case ShapeType::CIRCLE: {
                            float radius = shape.size.x * ((transform.scale.x + transform.scale.y) / 2.0f);
                            if (shape.filled) {
                                DrawCircleV(transform.position, radius, shape.color);
                            } else {
                                DrawCircleLinesV(transform.position, radius, shape.color);
                            }
                            break;
                        }
                        case ShapeType::LINE: {
                            Vector2 end = {
                                transform.position.x + shape.size.x,
                                transform.position.y + shape.size.y
                            };
                            DrawLineEx(transform.position, end, shape.thickness, shape.color);
                            break;
                        }
                        case ShapeType::TRIANGLE: {
                            Vector2 p1 = transform.position;
                            Vector2 p2 = {transform.position.x + shape.size.x, transform.position.y};
                            Vector2 p3 = {transform.position.x + shape.size.x / 2, transform.position.y + shape.size.y};
                            if (shape.filled) {
                                DrawTriangle(p1, p2, p3, shape.color);
                            } else {
                                DrawTriangleLines(p1, p2, p3, shape.color);
                            }
                            break;
                        }
                    }
                }
            }

            void text_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::text_renderer>& texts
            ) {
                for (auto&& [transform, text] : rtype::Zipper(transforms, texts)) {
                    if (text.text.empty()) continue;

                    // Draw text with font
                    DrawTextEx(
                        text.font,
                        text.text.c_str(),
                        transform.position,
                        text.fontSize * transform.scale.x,
                        text.spacing,
                        text.color
                    );
                }
            }

            void tiled_sprite_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::tiled_sprite>& tiledSprites
            ) {
                for (auto&& [transform, tiled] : rtype::Zipper(transforms, tiledSprites)) {
                    if (!tiled.loaded) continue;

                    // Draw tiled texture
                    for (int y = 0; y < tiled.repeatCount.y; y++) {
                        for (int x = 0; x < tiled.repeatCount.x; x++) {
                            Vector2 pos = {
                                transform.position.x + (x * tiled.tileSize.x * transform.scale.x),
                                transform.position.y + (y * tiled.tileSize.y * transform.scale.y)
                            };

                            Rectangle dest = {
                                pos.x, pos.y,
                                tiled.tileSize.x * transform.scale.x,
                                tiled.tileSize.y * transform.scale.y
                            };

                            Rectangle source = {0, 0, tiled.tileSize.x, tiled.tileSize.y};

                            DrawTexturePro(tiled.texture, source, dest,
                                         transform.origin, transform.rotation, tiled.tint);
                        }
                    }
                }
            }

            void scrolling_background_render_system(
                const float &,
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::scrolling_background>& scrollingBgs
            ) {
                for (auto&& [transform, sprite, scrollBg] : rtype::Zipper(transforms, sprites, scrollingBgs)) {
                    // Load texture lazily if not already loaded
                    if (!sprite.loaded) {
                        if (!sprite.loadTexture()) continue;
                    }

                    float textureWidth = static_cast<float>(sprite.texture.width);
                    float textureHeight = static_cast<float>(sprite.texture.height);

                    // Use transform scale to define destination size (defined in config)
                    float scaleX = (transform.scale.x > 0.0f) ? transform.scale.x : 1.0f;
                    float scaleY = (transform.scale.y > 0.0f) ? transform.scale.y : 1.0f;
                    // Get screen width to calculate visible portion
                    float screenWidth = 800.0f;
                    if (IsWindowReady()) {
                        screenWidth = static_cast<float>(GetScreenWidth());
                    }
                    // Destination height is defined by scaleY from config
                    float destHeight = textureHeight * scaleY;
                    // No wrapping: use offset directly, clamped to texture bounds
                    // Stop scrolling when right edge of image reaches screen edge
                    float visibleTextureWidth = screenWidth / scaleX;
                    float maxOffsetX = textureWidth - visibleTextureWidth;
                    if (maxOffsetX < 0.0f) maxOffsetX = 0.0f;
                    // Clamp sourceX to valid range [0, maxOffsetX]
                    float sourceX = scrollBg.currentOffset.x;
                    if (sourceX < 0.0f) sourceX = 0.0f;
                    if (sourceX > maxOffsetX) sourceX = maxOffsetX;
                    // Calculate how much of the texture we can show (up to visible width)
                    float remainingTexture = textureWidth - sourceX;
                    float sourceWidth = std::min(visibleTextureWidth, remainingTexture);
                    // Destination width matches screen width or visible portion
                    float actualDestWidth = sourceWidth * scaleX;

                    // Use full texture height
                    float sourceY = 0.0f;
                    float sourceHeight = textureHeight;

                    // Draw the visible portion (no wrapping, no repetition)
                    Rectangle source = {
                        sourceX,
                        sourceY,
                        sourceWidth,
                        sourceHeight
                    };
                    Rectangle dest = {
                        0.0f,
                        0.0f,
                        actualDestWidth,
                        destHeight
                    };
                    DrawTexturePro(
                        sprite.texture,
                        source,
                        dest,
                        {0, 0},
                        0.0f,
                        sprite.tint
                    );
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
