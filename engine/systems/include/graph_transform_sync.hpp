/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Transform Position Synchronization System
*/

#ifndef GRAPH_TRANSFORM_SYNC_HPP_
#define GRAPH_TRANSFORM_SYNC_HPP_

#include "Registry.hpp"
#include "sim_position.hpp"
#include "graph_transform.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Synchronizes position component with transform2d.position
             *
             * This system ensures that entities with both position and transform2d
             * components have their transform2d.position updated to match the position component.
             * This is needed for sprite rendering which uses transform2d.position.
             *
             * @param deltaTime Time elapsed since last frame (unused)
             * @param registry Reference to the ECS registry
             * @param positions Sparse array of position components
             * @param transforms Sparse array of transform2d components
             */
            void sync_transform_position_system(
                const float &deltaTime,
                rtype::engine::Registry& registry,
                rtype::utils::hybrid_array<rtype::engine::component::position>& positions,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_TRANSFORM_SYNC_HPP_ */
