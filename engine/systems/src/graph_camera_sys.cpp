/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Camera Systems Implementation
*/

#include "graph_camera_sys.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void camera_follow_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::camera_target>& targets,
                Camera2D& camera
            ) {
                for (auto&& [transform, target] : rtype::Zipper(transforms, targets)) {
                    if (!target.active) continue;

                    // Calculate target position with offset
                    Vector2 targetPos = {
                        transform.position.x + target.offset.x,
                        transform.position.y + target.offset.y
                    };

                    // Apply smoothing (lerp)
                    camera.target.x += (targetPos.x - camera.target.x) * target.smoothing;
                    camera.target.y += (targetPos.y - camera.target.y) * target.smoothing;

                    // Only follow the first active camera target
                    break;
                }
            }

            void parallax_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::parallax>& parallaxes,
                const Camera2D& camera
            ) {
                for (auto&& [transform, parallax] : rtype::Zipper(transforms, parallaxes)) {
                    // Apply parallax offset based on camera position
                    transform.position.x = parallax.offset.x + (camera.target.x * parallax.scrollFactor.x);
                    transform.position.y = parallax.offset.y + (camera.target.y * parallax.scrollFactor.y);
                }
            }

            void culling_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::visible>& visibles,
                const Camera2D& camera,
                float screenWidth,
                float screenHeight
            ) {
                // Calculate camera bounds with some margin
                float margin = 100.0f;
                Rectangle cameraBounds = {
                    camera.target.x - (screenWidth / 2.0f) / camera.zoom - margin,
                    camera.target.y - (screenHeight / 2.0f) / camera.zoom - margin,
                    screenWidth / camera.zoom + (margin * 2.0f),
                    screenHeight / camera.zoom + (margin * 2.0f)
                };

                for (auto&& [transform, visible] : rtype::Zipper(transforms, visibles)) {
                    // Check if entity is within camera bounds
                    bool inView = CheckCollisionPointRec(transform.position, cameraBounds);
                    visible.isVisible = inView;
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
