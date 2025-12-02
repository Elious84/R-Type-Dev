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
#include "phx_colision.hpp"
#include "Zipper.hpp"
#include <raylib.h>

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Updates entity velocities based on keyboard input (simple version)
             *
             * This system processes all entities that have both a `velocity`
             * and a `controllable` component. For each matching entity:
             *   - The velocity is reset to zero.
             *   - The system reads the current keyboard state
             *     and applies movement according to the `controllable::speed` value.
             *
             * Controls:
             *   - Up arrow:    move up    (-y)
             *   - Down arrow:  move down  (+y)
             *   - Left arrow:  move left  (-x)
             *   - Right arrow: move right (+x)
             *
             * @param registry Reference to the ECS registry
             * @param vels Sparse array containing the velocity components
             * @param ctrls Sparse array containing controllable components
             */
            void control_system_simple(rtype::engine::Registry& registry,
                containers::hybrid_array<COMPONENT::velocity> &vels,
                containers::hybrid_array<COMPONENT::controllable> &ctrls
            );

            /**
             * @brief Updates entity velocities based on keyboard input with collision checking
             *
             * Same as control_system_simple but respects collision state to prevent
             * movement in blocked directions.
             *
             * @param registry Reference to the ECS registry
             * @param vels Sparse array containing the velocity components
             * @param ctrls Sparse array containing controllable components
             * @param cols Sparse array containing collision components
             */
            void control_system(rtype::engine::Registry& registry,
                containers::hybrid_array<COMPONENT::velocity> &vels,
                containers::hybrid_array<COMPONENT::controllable> &ctrls,
                containers::hybrid_array<COMPONENT::colision> &cols
            );
        }
    }
}

#endif /* !INPUTS_HPP_ */
