/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Camera Systems for ECS
*/

#ifndef GRAPH_CAMERA_SYS_HPP_
#define GRAPH_CAMERA_SYS_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Updates camera to follow target entity
             *
             * Smoothly moves the camera to follow entities with camera_target component.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param targets Sparse array of camera target components
             * @param camera Reference to the raylib Camera2D
             */
            void camera_follow_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::camera_target>& targets,
                Camera2D& camera
            );

            /**
             * @brief Applies parallax scrolling effect
             *
             * Adjusts positions based on camera movement and parallax factors.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param parallaxes Sparse array of parallax components
             * @param camera Reference to the raylib Camera2D
             */
            void parallax_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::parallax>& parallaxes,
                const Camera2D& camera
            );

            /**
             * @brief Culls off-screen entities
             *
             * Disables visibility for entities outside camera view.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param visibles Sparse array of visible components
             * @param camera Reference to the raylib Camera2D
             * @param screenWidth Screen width
             * @param screenHeight Screen height
             */
            void culling_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::visible>& visibles,
                const Camera2D& camera,
                float screenWidth,
                float screenHeight
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_CAMERA_SYS_HPP_ */
