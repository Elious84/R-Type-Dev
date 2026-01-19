/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Particle Systems for ECS
*/

#ifndef GRAPH_PARTICLE_SYS_HPP_
#define GRAPH_PARTICLE_SYS_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Updates particle emitters
             *
             * Handles particle emission, updates, and lifecycle.
             *
             * @param deltaTime Time since last frame
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param emitters Sparse array of particle emitter components
             */
            void particle_system(
                const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::particle_emitter>& emitters
            );

            /**
             * @brief Updates motion trails
             *
             * Creates and updates trail points following entity movement.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param trails Sparse array of trail renderer components
             */
            void trail_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::trail_renderer>& trails
            );

            /**
             * @brief Renders particles
             *
             * Draws all active particles from emitters.
             *
             * @param deltaTime Time since last frame
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param emitters Sparse array of particle emitter components
             */
            void particle_render_system(
                const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::particle_emitter>& emitters
            );

            /**
             * @brief Renders trails
             *
             * Draws motion trails as connected line segments.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param trails Sparse array of trail renderer components
             */
            void trail_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::trail_renderer>& trails
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_PARTICLE_SYS_HPP_ */
