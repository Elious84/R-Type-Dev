/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Systems Implementation
*/

#include "graph_animation_sys.hpp"
#include "graph_sprite.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void animation_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::animated_sprite>& animations
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& anim : animations) {
                    if (!anim || !anim->playing || !anim->loaded) continue;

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
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::rotation_speed>& rotationSpeeds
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
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::bobbing>& bobbings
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
                const float &deltaTime,
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::scrolling_background>& scrollingBgs
            ) {
                // Get screen width for limit calculation (fallback to 800 if window not ready)
                float screenWidth = 800.0f;
                if (IsWindowReady()) {
                    screenWidth = static_cast<float>(GetScreenWidth());
                }

                for (auto&& [transform, sprite, scrollBg] : rtype::Zipper(transforms, sprites, scrollingBgs)) {
                    if (!scrollBg.autoScroll) continue;

                    // Load texture if needed to get dimensions
                    if (!sprite.loaded) {
                        if (!sprite.loadTexture()) continue;
                    }

                    float textureWidth = static_cast<float>(sprite.texture.width);
                    float scaleX = (transform.scale.x > 0.0f) ? transform.scale.x : 1.0f;
                    
                    // Calculate maximum scroll offset: stop when right edge of image reaches screen edge
                    // Visible width in texture coordinates = screenWidth / scaleX
                    // Max offset = textureWidth - visibleWidth
                    float visibleTextureWidth = screenWidth / scaleX;
                    float maxOffsetX = textureWidth - visibleTextureWidth;
                    
                    // Clamp maxOffsetX to 0 if texture is smaller than visible area
                    if (maxOffsetX < 0.0f) {
                        maxOffsetX = 0.0f;
                    }

                    // Update scroll offset
                    scrollBg.currentOffset.x += scrollBg.scrollSpeed.x * deltaTime;
                    scrollBg.currentOffset.y += scrollBg.scrollSpeed.y * deltaTime;

                    // Stop scrolling when reaching the end (clamp offset)
                    if (scrollBg.scrollSpeed.x > 0.0f) {
                        // Scrolling right: stop when offset reaches max
                        if (scrollBg.currentOffset.x >= maxOffsetX) {
                            scrollBg.currentOffset.x = maxOffsetX;
                            scrollBg.autoScroll = false; // Stop auto-scrolling
                        }
                    } else if (scrollBg.scrollSpeed.x < 0.0f) {
                        // Scrolling left: stop when offset reaches 0
                        if (scrollBg.currentOffset.x <= 0.0f) {
                            scrollBg.currentOffset.x = 0.0f;
                            scrollBg.autoScroll = false; // Stop auto-scrolling
                        }
                    }

                    // Clamp Y offset similarly if needed (for vertical scrolling)
                    float textureHeight = static_cast<float>(sprite.texture.height);
                    float screenHeight = 600.0f;
                    if (IsWindowReady()) {
                        screenHeight = static_cast<float>(GetScreenHeight());
                    }
                    float scaleY = (transform.scale.y > 0.0f) ? transform.scale.y : 1.0f;
                    float visibleTextureHeight = screenHeight / scaleY;
                    float maxOffsetY = textureHeight - visibleTextureHeight;
                    if (maxOffsetY < 0.0f) maxOffsetY = 0.0f;
                    
                    if (scrollBg.scrollSpeed.y > 0.0f) {
                        if (scrollBg.currentOffset.y >= maxOffsetY) {
                            scrollBg.currentOffset.y = maxOffsetY;
                        }
                    } else if (scrollBg.scrollSpeed.y < 0.0f) {
                        if (scrollBg.currentOffset.y <= 0.0f) {
                            scrollBg.currentOffset.y = 0.0f;
                        }
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
