/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InterpolationState - Entity interpolation component
*/

#ifndef NET_INTERPOLATION_STATE_HPP_
#define NET_INTERPOLATION_STATE_HPP_

#include "phx_position.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Interpolation State component
             *
             * @details Smoothly interpolates entity position between network updates.
             * Used for non-predicted entities (other players, enemies) to provide
             * smooth visual movement despite network latency.
             *
             * @example
             * // Setup interpolation between two positions
             * auto& interp = registry.get_component<net_interpolation_state>(entity);
             * interp.from = current_position;
             * interp.to = received_position;
             * interp.interpolation_time = 0.1f; // 100ms interpolation
             * interp.current_time = 0.0f;
             */
            struct net_interpolation_state {
                /**
                 * @brief Starting position (interpolation source)
                 */
                position from = {0.0f, 0.0f};

                /**
                 * @brief Target position (interpolation destination)
                 */
                position to = {0.0f, 0.0f};

                /**
                 * @brief Total interpolation time in seconds
                 *
                 * @details Typically matches network update interval (e.g., 0.05s for 20Hz)
                 */
                float interpolation_time = 0.0f;

                /**
                 * @brief Current elapsed time in seconds
                 *
                 * @details Incremented each frame. When >= interpolation_time,
                 * interpolation is complete.
                 */
                float current_time = 0.0f;
            };
        }
    }
}

#endif /* !NET_INTERPOLATION_STATE_HPP_ */
