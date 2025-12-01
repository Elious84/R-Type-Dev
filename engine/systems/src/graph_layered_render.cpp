/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Layered Rendering System Implementation
*/

#include "graph_layered_render.hpp"
#include "Zipper.hpp"
#include <vector>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            void layered_shape_render_system(rtype::engine::Registry& registry) {
                auto& transforms = registry.getComponents<component::transform2d>();
                auto& shapes = registry.getComponents<component::shape_renderer>();
                auto& layers = registry.getComponents<component::render_layer>();
                auto& visibles = registry.getComponents<component::visible>();

                // Collect entity IDs with their layers
                struct RenderItem {
                    size_t entityId;
                    int layer;
                };
                std::vector<RenderItem> renderQueue;

                for (auto&& [idx, transform, shape, layer, visible] :
                     rtype::IndexedZipper(transforms, shapes, layers, visibles)) {
                    if (!visible.isVisible) continue;
                    renderQueue.push_back({idx, layer.layer});
                }

                // Sort by layer
                std::sort(renderQueue.begin(), renderQueue.end(),
                    [](const RenderItem& a, const RenderItem& b) {
                        return a.layer < b.layer;
                    });

                // Render in sorted order
                for (const auto& item : renderQueue) {
                    auto& transform = transforms[item.entityId];
                    auto& shape = shapes[item.entityId];

                    if (!transform || !shape) continue;

                    using ShapeType = component::shape_renderer::ShapeType;

                    switch (shape->type) {
                        case ShapeType::RECTANGLE: {
                            Rectangle rect = {
                                transform->position.x,
                                transform->position.y,
                                shape->size.x * transform->scale.x,
                                shape->size.y * transform->scale.y
                            };
                            if (shape->filled) {
                                // Use DrawRectanglePro for rotation support
                                DrawRectanglePro(rect, transform->origin, transform->rotation, shape->color);
                            } else {
                                // Note: Rotated outlines require manual drawing
                                if (transform->rotation == 0.0f) {
                                    DrawRectangleLinesEx(rect, shape->thickness, shape->color);
                                } else {
                                    DrawRectanglePro(rect, transform->origin, transform->rotation, shape->color);
                                }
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

            void layered_sprite_render_system(rtype::engine::Registry& registry) {
                // Note: Sprite rendering with layers requires copyable components
                // For now, use the non-layered sprite_render_system instead
                (void)registry;
            }

            void layered_animated_sprite_render_system(rtype::engine::Registry& registry) {
                // Note: Animated sprite rendering with layers requires copyable components
                // For now, use the non-layered animated_sprite_render_system instead
                (void)registry;
            }

            void render_all(rtype::engine::Registry& registry) {
                // Render in correct order for proper layering

                // 1. Render layered shapes (background)
                layered_shape_render_system(registry);

                // 2. Render layered sprites
                layered_sprite_render_system(registry);

                // 3. Render layered animated sprites
                layered_animated_sprite_render_system(registry);

                // 4. Render trails (middle layer)
                auto& transforms = registry.getComponents<component::transform2d>();
                auto& trails = registry.getComponents<component::trail_renderer>();

                for (auto&& trail : trails) {
                    if (!trail || !trail->active || trail->points.size() < 2) continue;

                    // Draw trail as connected line segments
                    for (size_t i = 1; i < trail->points.size(); i++) {
                        const auto& p1 = trail->points[i - 1];
                        const auto& p2 = trail->points[i];

                        // Calculate fade based on age
                        float fade = 1.0f - (p1.age / trail->pointLifetime);

                        Color color = trail->color;
                        color.a = (unsigned char)(trail->color.a * fade);

                        // Draw line segment with thickness
                        DrawLineEx(p1.position, p2.position, trail->width, color);
                    }
                }

                // 5. Render particles (on top)
                auto& emitters = registry.getComponents<component::particle_emitter>();

                for (auto&& emitter : emitters) {
                    if (!emitter) continue;

                    for (const auto& particle : emitter->particles) {
                        if (!particle.active) continue;

                        // Skip particles that have exceeded their lifetime
                        if (particle.age >= particle.lifetime) continue;

                        // Calculate interpolation factor
                        float t = particle.age / particle.lifetime;

                        // Interpolate color
                        Color color = {
                            (unsigned char)(particle.startColor.r + (particle.endColor.r - particle.startColor.r) * t),
                            (unsigned char)(particle.startColor.g + (particle.endColor.g - particle.startColor.g) * t),
                            (unsigned char)(particle.startColor.b + (particle.endColor.b - particle.startColor.b) * t),
                            (unsigned char)(particle.startColor.a + (particle.endColor.a - particle.startColor.a) * t)
                        };

                        // Interpolate size
                        float size = particle.startSize + (particle.endSize - particle.startSize) * t;

                        // Skip particles that are too small or invisible
                        if (size <= 0.0f || color.a == 0) continue;

                        // Draw particle based on emitter shape
                        switch (emitter->shape) {
                            case component::ParticleShape::CIRCLE:
                                DrawCircleV(particle.position, size, color);
                                break;

                            case component::ParticleShape::RECTANGLE:
                                DrawRectangle(
                                    (int)(particle.position.x - size),
                                    (int)(particle.position.y - size),
                                    (int)(size * 2),
                                    (int)(size * 2),
                                    color
                                );
                                break;

                            case component::ParticleShape::PIXEL:
                                DrawPixelV(particle.position, color);
                                break;

                            case component::ParticleShape::RING:
                                DrawCircleLines(
                                    (int)particle.position.x,
                                    (int)particle.position.y,
                                    size,
                                    color
                                );
                                break;

                            case component::ParticleShape::TRIANGLE: {
                                Vector2 p1 = {particle.position.x, particle.position.y - size};
                                Vector2 p2 = {particle.position.x - size, particle.position.y + size};
                                Vector2 p3 = {particle.position.x + size, particle.position.y + size};
                                DrawTriangle(p1, p2, p3, color);
                                break;
                            }
                        }
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
