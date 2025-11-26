/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Inputs
*/

#ifndef INPUTS_HPP_
#define INPUTS_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "phx_velocity.hpp"
#include "utl_controllable.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
            * @brief Updates entity velocities based on keyboard input.
            *
            * This system processes all entities that have both a `velocity`
            * and a `controllable` component. For each matching entity:
            *   - The velocity is reset to zero.
            *   - The system reads the current keyboard state (via SFML)
            *     and applies movement according to the `controllable::speed`
            *     value.
            *
            * Controls:
            *   - Up arrow:    move up    (-y)
            *   - Down arrow:  move down  (+y)
            *   - Left arrow:  move left  (-x)
            *   - Right arrow: move right (+x)
            *
            * @param registry Reference to the ECS registry (kept for system signature consistency).
            * @param vels Sparse array containing the velocity components of entities.
            * @param ctrls Sparse array containing controllable components defining movement speed.
            */
            void control_system(rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::velocity> &vels,
                rtype::engine::sparse_array<rtype::engine::component::controllable> &ctrls);
        }
    }
}

#endif /* !INPUTS_HPP_ */
