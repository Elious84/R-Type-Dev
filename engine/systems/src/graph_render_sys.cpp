/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rendering Systems Implementation
*/

#include "graph_render_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void sprite_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::sprite>& sprites
            ) {
                size_t max_size = std::max(transforms.size(), sprites.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= sprites.size()) break;

                    auto& transform = transforms[i];
                    auto& sprite = sprites[i];

                    if (!transform || !sprite || !sprite->loaded) continue;

                    // Calculate destination rectangle
                    Rectangle dest = {
                        transform->position.x,
                        transform->position.y,
                        sprite->source.width * transform->scale.x,
                        sprite->source.height * transform->scale.y
                    };

                    // Draw the sprite
                    DrawTexturePro(
                        sprite->texture,
                        sprite->source,
                        dest,
                        transform->origin,
                        transform->rotation,
                        sprite->tint
                    );
                }
            }

            void animated_sprite_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::animated_sprite>& animations
            ) {
                size_t max_size = std::max(transforms.size(), animations.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= animations.size()) break;

                    auto& transform = transforms[i];
                    auto& anim = animations[i];

                    if (!transform || !anim || !anim->loaded) continue;

                    // Calculate frame position in sprite sheet
                    int frameX = (anim->currentFrameIndex % anim->framesPerRow);
                    int frameY = (anim->currentFrameIndex / anim->framesPerRow);

                    Rectangle source = {
                        frameX * anim->frameSize.width,
                        frameY * anim->frameSize.height,
                        anim->frameSize.width,
                        anim->frameSize.height
                    };

                    // Calculate destination rectangle
                    Rectangle dest = {
                        transform->position.x,
                        transform->position.y,
                        anim->frameSize.width * transform->scale.x,
                        anim->frameSize.height * transform->scale.y
                    };

                    // Draw the current animation frame
                    DrawTexturePro(
                        anim->texture,
                        source,
                        dest,
                        transform->origin,
                        transform->rotation,
                        anim->tint
                    );
                }
            }

            void shape_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::shape_renderer>& shapes
            ) {
                size_t max_size = std::max(transforms.size(), shapes.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= shapes.size()) break;

                    auto& transform = transforms[i];
                    auto& shape = shapes[i];

                    if (!transform || !shape) continue;

                    using ShapeType = rtype::engine::component::shape_renderer::ShapeType;

                    switch (shape->type) {
                        case ShapeType::RECTANGLE: {
                            Rectangle rect = {
                                transform->position.x,
                                transform->position.y,
                                shape->size.x * transform->scale.x,
                                shape->size.y * transform->scale.y
                            };
                            if (shape->filled) {
                                DrawRectangleRec(rect, shape->color);
                            } else {
                                DrawRectangleLinesEx(rect, shape->thickness, shape->color);
                            }
                            break;
                        }
                        case ShapeType::CIRCLE: {
                            float radius = shape->size.x * ((transform->scale.x + transform->scale.y) / 2.0f);
                            if (shape->filled) {
                                DrawCircleV(transform->position, radius, shape->color);
                            } else {
                                DrawCircleLinesV(transform->position, radius, shape->color);
                            }
                            break;
                        }
                        case ShapeType::LINE: {
                            Vector2 end = {
                                transform->position.x + shape->size.x,
                                transform->position.y + shape->size.y
                            };
                            DrawLineEx(transform->position, end, shape->thickness, shape->color);
                            break;
                        }
                        case ShapeType::TRIANGLE: {
                            Vector2 p1 = transform->position;
                            Vector2 p2 = {transform->position.x + shape->size.x, transform->position.y};
                            Vector2 p3 = {transform->position.x + shape->size.x / 2, transform->position.y + shape->size.y};
                            if (shape->filled) {
                                DrawTriangle(p1, p2, p3, shape->color);
                            } else {
                                DrawTriangleLines(p1, p2, p3, shape->color);
                            }
                            break;
                        }
                    }
                }
            }

            void text_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::text_renderer>& texts
            ) {
                size_t max_size = std::max(transforms.size(), texts.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= texts.size()) break;

                    auto& transform = transforms[i];
                    auto& text = texts[i];

                    if (!transform || !text || text->text.empty()) continue;

                    // Draw text with font
                    DrawTextEx(
                        text->font,
                        text->text.c_str(),
                        transform->position,
                        text->fontSize * transform->scale.x,
                        text->spacing,
                        text->color
                    );
                }
            }

            void tiled_sprite_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::tiled_sprite>& tiledSprites
            ) {
                size_t max_size = std::max(transforms.size(), tiledSprites.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= tiledSprites.size()) break;

                    auto& transform = transforms[i];
                    auto& tiled = tiledSprites[i];

                    if (!transform || !tiled || !tiled->loaded) continue;

                    // Draw tiled texture
                    for (int y = 0; y < tiled->repeatCount.y; y++) {
                        for (int x = 0; x < tiled->repeatCount.x; x++) {
                            Vector2 pos = {
                                transform->position.x + (x * tiled->tileSize.x * transform->scale.x),
                                transform->position.y + (y * tiled->tileSize.y * transform->scale.y)
                            };

                            Rectangle dest = {
                                pos.x, pos.y,
                                tiled->tileSize.x * transform->scale.x,
                                tiled->tileSize.y * transform->scale.y
                            };

                            Rectangle source = {0, 0, tiled->tileSize.x, tiled->tileSize.y};

                            DrawTexturePro(tiled->texture, source, dest, 
                                         transform->origin, transform->rotation, tiled->tint);
                        }
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
