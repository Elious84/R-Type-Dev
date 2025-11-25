/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Camera Systems Implementation
*/

#include "graph_camera_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void camera_follow_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::camera_target>& targets,
                Camera2D& camera
            ) {
                size_t max_size = std::max(transforms.size(), targets.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= targets.size()) break;

                    auto& transform = transforms[i];
                    auto& target = targets[i];

                    if (!transform || !target || !target->active) continue;

                    // Calculate target position with offset
                    Vector2 targetPos = {
                        transform->position.x + target->offset.x,
                        transform->position.y + target->offset.y
                    };

                    // Apply smoothing (lerp)
                    camera.target.x += (targetPos.x - camera.target.x) * target->smoothing;
                    camera.target.y += (targetPos.y - camera.target.y) * target->smoothing;

                    // Only follow the first active camera target
                    break;
                }
            }

            void parallax_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::parallax>& parallaxes,
                const Camera2D& camera
            ) {
                size_t max_size = std::max(transforms.size(), parallaxes.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= parallaxes.size()) break;

                    auto& transform = transforms[i];
                    auto& parallax = parallaxes[i];

                    if (!transform || !parallax) continue;

                    // Apply parallax offset based on camera position
                    transform->position.x = parallax->offset.x + (camera.target.x * parallax->scrollFactor.x);
                    transform->position.y = parallax->offset.y + (camera.target.y * parallax->scrollFactor.y);
                }
            }

            void culling_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::visible>& visibles,
                const Camera2D& camera,
                float screenWidth,
                float screenHeight
            ) {
                size_t max_size = std::max(transforms.size(), visibles.size());

                // Calculate camera bounds with some margin
                float margin = 100.0f;
                Rectangle cameraBounds = {
                    camera.target.x - (screenWidth / 2.0f) / camera.zoom - margin,
                    camera.target.y - (screenHeight / 2.0f) / camera.zoom - margin,
                    screenWidth / camera.zoom + (margin * 2.0f),
                    screenHeight / camera.zoom + (margin * 2.0f)
                };

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= visibles.size()) break;

                    auto& transform = transforms[i];
                    auto& visible = visibles[i];

                    if (!transform || !visible) continue;

                    // Check if entity is within camera bounds
                    bool inView = CheckCollisionPointRec(transform->position, cameraBounds);
                    visible->isVisible = inView;
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
