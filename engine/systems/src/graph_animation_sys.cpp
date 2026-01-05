/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Systems Implementation
**
** ECS ARCHITECTURE NOTES:
** =======================
** Animation systems operate on component data without touching resources.
** The animated_sprite component stores animation STATE (current frame, timer).
** The actual texture is in ResourceManager - we don't need it for animation logic.
**
** This is pure data-oriented design:
** - animation_system only updates timing/frame data
** - Rendering system (separately) fetches texture and draws
*/

#include "graph_animation_sys.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void animation_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::animated_sprite>& animations
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& anim : animations) {
                    // Check if animation exists and is valid
                    if (!anim || !anim->playing || !anim->isValid()) continue;

                    anim->timer += deltaTime;

                    if (anim->timer >= anim->frameTime) {
                        anim->timer = 0.0f;
                        anim->currentFrameIndex++;

                        if (anim->currentFrameIndex >= anim->frameCount) {
                            if (anim->loop) {
                                anim->currentFrameIndex = 0;
                            } else {
                                anim->currentFrameIndex = anim->frameCount - 1;
                                anim->playing = false;
                            }
                        }
                    }
                }
            }

            void rotation_speed_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::rotation_speed>& rotationSpeeds
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [transform, rotSpeed] : rtype::Zipper(transforms, rotationSpeeds)) {
                    transform.rotation += rotSpeed.degreesPerSecond * deltaTime;

                    // Keep rotation in 0-360 range
                    while (transform.rotation >= 360.0f) transform.rotation -= 360.0f;
                    while (transform.rotation < 0.0f) transform.rotation += 360.0f;
                }
            }

            void bobbing_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::bobbing>& bobbings
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [transform, bobbing] : rtype::Zipper(transforms, bobbings)) {
                    // Store original position on first update
                    if (!bobbing.initialized) {
                        bobbing.originalPosition = transform.position;
                        bobbing.initialized = true;
                    }

                    bobbing.timer += deltaTime;

                    // Apply sine wave bobbing
                    float offset = std::sin(bobbing.timer * bobbing.frequency * 2.0f * PI) * bobbing.amplitude;
                    transform.position.y = bobbing.originalPosition.y + offset;
                }
            }

            void scrolling_background_system(
                rtype::engine::Registry&,
                containers::hybrid_array<rtype::engine::component::transform2d>& transforms,
                containers::hybrid_array<rtype::engine::component::scrolling_background>& scrollingBgs
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [transform, scrollBg] : rtype::Zipper(transforms, scrollingBgs)) {
                    if (!scrollBg.autoScroll) continue;

                    // Update scroll offset
                    scrollBg.currentOffset.x += scrollBg.scrollSpeed.x * deltaTime;
                    scrollBg.currentOffset.y += scrollBg.scrollSpeed.y * deltaTime;

                    // Apply to transform
                    transform.position.x += scrollBg.scrollSpeed.x * deltaTime;
                    transform.position.y += scrollBg.scrollSpeed.y * deltaTime;
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
