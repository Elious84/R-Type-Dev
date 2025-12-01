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
#include "phx_collision.hpp"
#include "Zipper.hpp"

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Updates entity velocities based on keyboard input, with optional
             *        behavior adjustments based on collision state.
             *
             * This system processes all entities that have both a `velocity`
             * and a `controllable` component. For each matching entity:
             *   - The velocity is reset to zero.
             *   - The system reads the current keyboard state (via SFML)
             *     and applies movement according to the `controllable::speed`
             *     value.
             *
             * If the entity also has an associated `collision` component, the system
             * may use collision state information (e.g., blocked directions) to
             * modify or restrict movement (depending on the engine's collision rules).
             *
             * Controls:
             *   - Up arrow:    move up    (-y)
             *   - Down arrow:  move down  (+y)
             *   - Left arrow:  move left  (-x)
             *   - Right arrow: move right (+x)
             *
             * @param delataTime Reference to the time between two ticks
             * @param registry Reference to the ECS registry (kept for system signature consistency).
             * @param vels Sparse array containing the velocity components of entities.
             * @param ctrls Sparse array containing controllable components defining movement speed.
             * @param cols Sparse array containing collision components indicating
             *             which directions or entities a given entity is colliding with.
             */
            void control_system(const float &deltaTime,
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<COMPONENT::velocity> &vels,
                rtype::engine::sparse_array<COMPONENT::controllable> &ctrls,
                rtype::engine::sparse_array<COMPONENT::collision> &cols
            );
        }
    }
}

#endif /* !INPUTS_HPP_ */
