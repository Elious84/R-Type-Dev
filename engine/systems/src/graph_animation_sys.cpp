/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Systems Implementation
*/

#include "graph_animation_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void animation_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::animated_sprite>& animations
            ) {
                float deltaTime = GetFrameTime();

                for (size_t i = 0; i < animations.size(); i++) {
                    auto& anim_opt = animations[i];

                    if (!anim_opt || !anim_opt->playing || !anim_opt->loaded) {
                        continue;
                    }

                    auto& anim = *anim_opt;
                    anim.timer += deltaTime;

                    if (anim.timer >= anim.frameTime) {
                        anim.timer = 0.0f;
                        anim.currentFrameIndex++;

                        if (anim.currentFrameIndex >= anim.frameCount) {
                            if (anim.loop) {
                                anim.currentFrameIndex = 0;
                            } else {
                                anim.currentFrameIndex = anim.frameCount - 1;
                                anim.playing = false;
                            }
                        }
                    }
                }
            }

            void rotation_speed_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::rotation_speed>& rotationSpeeds
            ) {
                float deltaTime = GetFrameTime();
                size_t max_size = std::max(transforms.size(), rotationSpeeds.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= rotationSpeeds.size()) break;

                    auto& transform = transforms[i];
                    auto& rotSpeed = rotationSpeeds[i];

                    if (!transform || !rotSpeed) continue;

                    transform->rotation += rotSpeed->degreesPerSecond * deltaTime;

                    // Keep rotation in 0-360 range
                    while (transform->rotation >= 360.0f) transform->rotation -= 360.0f;
                    while (transform->rotation < 0.0f) transform->rotation += 360.0f;
                }
            }

            void bobbing_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::bobbing>& bobbings
            ) {
                float deltaTime = GetFrameTime();
                size_t max_size = std::max(transforms.size(), bobbings.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= bobbings.size()) break;

                    auto& transform = transforms[i];
                    auto& bobbing = bobbings[i];

                    if (!transform || !bobbing) continue;

                    // Store original position on first update
                    if (!bobbing->initialized) {
                        bobbing->originalPosition = transform->position;
                        bobbing->initialized = true;
                    }

                    bobbing->timer += deltaTime;

                    // Apply sine wave bobbing
                    float offset = std::sin(bobbing->timer * bobbing->frequency * 2.0f * PI) * bobbing->amplitude;
                    transform->position.y = bobbing->originalPosition.y + offset;
                }
            }

            void scrolling_background_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::scrolling_background>& scrollingBgs
            ) {
                float deltaTime = GetFrameTime();
                size_t max_size = std::max(transforms.size(), scrollingBgs.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= scrollingBgs.size()) break;

                    auto& transform = transforms[i];
                    auto& scrollBg = scrollingBgs[i];

                    if (!transform || !scrollBg || !scrollBg->autoScroll) continue;

                    // Update scroll offset
                    scrollBg->currentOffset.x += scrollBg->scrollSpeed.x * deltaTime;
                    scrollBg->currentOffset.y += scrollBg->scrollSpeed.y * deltaTime;

                    // Apply to transform
                    transform->position.x += scrollBg->scrollSpeed.x * deltaTime;
                    transform->position.y += scrollBg->scrollSpeed.y * deltaTime;
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
