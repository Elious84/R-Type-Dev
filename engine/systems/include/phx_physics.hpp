/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Physics
*/

#ifndef PHYSICS_HPP_
#define PHYSICS_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "phx_velocity.hpp"
#include "phx_position.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
            * @brief Updates entity positions based on their velocities.
            *
            * This system iterates over all entities that have both a
            * `position` and a `velocity` component. For each valid entity:
            *   - The position is incremented by the corresponding velocity
            *     values, effectively applying movement for the current frame.
            *
            * This system assumes a fixed timestep or that the velocity already
            * represents movement per update call.
            *
            * @param delataTime Reference to the time between two ticks
            * @param registry Reference to the ECS registry (kept to respect
            *        the system signature).
            * @param poss Sparse array containing position components to update.
            * @param vels Sparse array containing velocity components used to
            *        compute new positions.
            */
            void position_system(const float &deltaTime,
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::position> &poss,
                rtype::engine::sparse_array<rtype::engine::component::velocity> &vels
            );
        }
    }
}

#endif /* !PHYSICS_HPP_ */
