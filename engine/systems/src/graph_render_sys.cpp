/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rendering Systems Implementation
**
** ECS ARCHITECTURE NOTES:
** =======================
** Render systems now fetch textures from ResourceManager using handles.
** This demonstrates the data-oriented approach:
** - Components contain handles (data)
** - Systems fetch resources and perform logic
** - ResourceManager owns GPU resources
**
** Benefits:
** 1. Systems don't care about resource loading
** 2. Multiple entities can share the same texture
** 3. Resources can be hot-reloaded by updating ResourceManager
*/

#include "graph_render_sys.hpp"
#include "ResourceManager.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void sprite_render_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::sprite>& sprites
            ) {
                // Get resource manager reference once per frame (cache-friendly)
                auto& rm = resource::ResourceManager::instance();

                for (auto&& [transform, sprite] : rtype::Zipper(transforms, sprites)) {
                    // Skip invalid sprites
                    if (!sprite.isValid()) continue;

                    // Fetch texture from resource manager
                    const Texture2D* tex = rm.getTexture(sprite.textureHandle);
                    if (!tex) continue;

                    // Calculate destination rectangle
                    Rectangle dest = {
                        transform.position.x,
                        transform.position.y,
                        sprite.source.width * transform.scale.x,
                        sprite.source.height * transform.scale.y
                    };

                    // Draw the sprite
                    DrawTexturePro(
                        *tex,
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
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::animated_sprite>& animations
            ) {
                auto& rm = resource::ResourceManager::instance();

                for (auto&& [transform, anim] : rtype::Zipper(transforms, animations)) {
                    if (!anim.isValid()) continue;

                    const Texture2D* tex = rm.getTexture(anim.textureHandle);
                    if (!tex) continue;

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
                        *tex,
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
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::shape_renderer>& shapes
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
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::text_renderer>& texts
            ) {
                auto& rm = resource::ResourceManager::instance();

                for (auto&& [transform, text] : rtype::Zipper(transforms, texts)) {
                    if (text.text.empty()) continue;

                    // Get font - use default if no custom font specified
                    const Font* font = nullptr;
                    if (text.fontHandle.isValid()) {
                        font = rm.getFont(text.fontHandle);
                    }
                    if (!font) {
                        // Fall back to default font
                        font = rm.getFont(rm.getDefaultFont());
                    }
                    if (!font) continue;

                    // Draw text with font
                    DrawTextEx(
                        *font,
                        text.text.c_str(),
                        transform.position,
                        static_cast<float>(text.fontSize) * transform.scale.x,
                        text.spacing,
                        text.color
                    );
                }
            }

            void tiled_sprite_render_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::tiled_sprite>& tiledSprites
            ) {
                auto& rm = resource::ResourceManager::instance();

                for (auto&& [transform, tiled] : rtype::Zipper(transforms, tiledSprites)) {
                    if (!tiled.isValid()) continue;

                    const Texture2D* tex = rm.getTexture(tiled.textureHandle);
                    if (!tex) continue;

                    // Draw tiled texture
                    for (int y = 0; y < static_cast<int>(tiled.repeatCount.y); y++) {
                        for (int x = 0; x < static_cast<int>(tiled.repeatCount.x); x++) {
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

                            DrawTexturePro(*tex, source, dest,
                                         transform.origin, transform.rotation, tiled.tint);
                        }
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
