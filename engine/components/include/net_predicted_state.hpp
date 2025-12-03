/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PredictedState - Client-side prediction component
*/

#ifndef NET_PREDICTED_STATE_HPP_
#define NET_PREDICTED_STATE_HPP_

#include <cstdint>
#include "phx_position.hpp"
#include "phx_velocity.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Predicted State component for client-side prediction
             *
             * @details Stores the client's predicted state for an entity.
             * Used to provide smooth, responsive movement on the client
             * while waiting for server confirmation.
             *
             * @example
             * // Client predicts player movement (done by a system)
             * auto& predicted = registry.get_component<net_predicted_state>(player);
             * predicted.predicted_position = calculate_new_position(input);
             * predicted.prediction_tick = current_tick;
             */
            struct net_predicted_state {
                /**
                 * @brief Predicted position
                 */
                position predicted_position = {0.0f, 0.0f};

                /**
                 * @brief Predicted velocity
                 */
                velocity predicted_velocity = {0.0f, 0.0f};

                /**
                 * @brief Tick at which this prediction was made
                 *
                 * @details Used for reconciliation with server state.
                 * When server state arrives, compare ticks to determine
                 * if re-simulation is needed.
                 */
                uint32_t prediction_tick = 0;
            };
        }
    }
}

#endif /* !NET_PREDICTED_STATE_HPP_ */
