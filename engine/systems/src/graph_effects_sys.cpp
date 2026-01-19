/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Visual Effects Systems Implementation
*/

#include "graph_effects_sys.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void flash_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::flash>& flashes
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& flash : flashes) {
                    if (!flash || !flash->active) continue;

                    flash->timer += deltaTime;
                    if (flash->timer >= flash->duration) {
                        flash->active = false;
                        flash->timer = 0.0f;
                    }
                }
            }

            void shake_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::shake>& shakes
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [transform, shake] : rtype::Zipper(transforms, shakes)) {
                    if (!shake.active) continue;

                    shake.timer += deltaTime;

                    if (shake.timer >= shake.duration) {
                        shake.active = false;
                        shake.timer = 0.0f;
                        shake.offset = {0.0f, 0.0f};
                    } else {
                        // Generate random shake offset
                        float intensity = 1.0f - (shake.timer / shake.duration);
                        shake.offset.x = (GetRandomValue(-100, 100) / 100.0f) * shake.amplitude * intensity;
                        shake.offset.y = (GetRandomValue(-100, 100) / 100.0f) * shake.amplitude * intensity;
                    }

                    transform.position.x += shake.offset.x;
                    transform.position.y += shake.offset.y;
                }
            }

            void alpha_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::alpha>& alphas
            ) {
                for (auto&& [sprite, alpha] : rtype::Zipper(sprites, alphas)) {
                    // Apply opacity to sprite tint
                    sprite.tint.a = static_cast<unsigned char>(alpha.opacity * 255.0f);
                }
            }

            void flip_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::flip>& flips
            ) {
                for (auto&& [sprite, flip] : rtype::Zipper(sprites, flips)) {
                    // Apply flipping by inverting source rectangle dimensions
                    if (flip.horizontal) {
                        sprite.source.width = -std::abs(sprite.source.width);
                    } else {
                        sprite.source.width = std::abs(sprite.source.width);
                    }

                    if (flip.vertical) {
                        sprite.source.height = -std::abs(sprite.source.height);
                    } else {
                        sprite.source.height = std::abs(sprite.source.height);
                    }
                }
            }

            void blink_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::visible>& visibles,
                rtype::utils::hybrid_array<rtype::engine::component::blink>& blinks
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [visible, blink] : rtype::Zipper(visibles, blinks)) {
                    if (!blink.active) continue;

                    blink.timer += deltaTime;

                    if (blink.timer >= blink.interval) {
                        blink.timer = 0.0f;
                        blink.isVisible = !blink.isVisible;
                        visible.isVisible = blink.isVisible;

                        // Count blinks if limited
                        if (blink.blinkCount > 0) {
                            blink.currentBlinks++;
                            if (blink.currentBlinks >= blink.blinkCount * 2) { // *2 for on/off cycles
                                blink.active = false;
                                visible.isVisible = true; // End visible
                            }
                        }
                    }
                }
            }

            void pulse_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::pulse>& pulses
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [transform, pulse] : rtype::Zipper(transforms, pulses)) {
                    // Store original scale on first update
                    if (!pulse.initialized) {
                        pulse.originalScale = transform.scale;
                        pulse.initialized = true;
                    }

                    pulse.timer += deltaTime * pulse.speed;

                    // Calculate pulse scale using sine wave
                    float t = (std::sin(pulse.timer) + 1.0f) * 0.5f; // 0 to 1
                    float scale = pulse.minScale + (pulse.maxScale - pulse.minScale) * t;

                    transform.scale.x = pulse.originalScale.x * scale;
                    transform.scale.y = pulse.originalScale.y * scale;
                }
            }

            void color_cycle_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::shape_renderer>& shapes,
                rtype::utils::hybrid_array<rtype::engine::component::color_cycle>& cycles
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [shape, cycle] : rtype::Zipper(shapes, cycles)) {
                    if (!cycle.active || cycle.colors.empty()) continue;

                    cycle.timer += deltaTime * cycle.speed;

                    // Cycle through colors
                    if (cycle.timer >= 1.0f) {
                        cycle.timer = 0.0f;
                        cycle.currentIndex = (cycle.currentIndex + 1) % cycle.colors.size();
                    }

                    // Interpolate between current and next color
                    int nextIndex = (cycle.currentIndex + 1) % cycle.colors.size();
                    Color c1 = cycle.colors[cycle.currentIndex];
                    Color c2 = cycle.colors[nextIndex];

                    float t = cycle.timer;
                    shape.color = {
                        (unsigned char)(c1.r + (c2.r - c1.r) * t),
                        (unsigned char)(c1.g + (c2.g - c1.g) * t),
                        (unsigned char)(c1.b + (c2.b - c1.b) * t),
                        (unsigned char)(c1.a + (c2.a - c1.a) * t)
                    };
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
