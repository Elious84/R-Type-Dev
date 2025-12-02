/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputBuffer - Client input buffering component
*/

#ifndef NET_INPUT_BUFFER_HPP_
#define NET_INPUT_BUFFER_HPP_

#include <queue>
#include <vector>
#include <cstddef>
#include "net_network_input.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Input Buffer component
             *
             * @details Buffers client inputs for sending to server and keeps
             * a history for server reconciliation after prediction errors.
             *
             * @example
             * // Add input to buffer (done by a system)
             * auto& buffer = registry.get_component<net_input_buffer>(player);
             * buffer.pending_inputs.push(current_input);
             * buffer.history.push_back(current_input);
             */
            struct net_input_buffer {
                /**
                 * @brief Queue of pending inputs to send to server
                 */
                std::queue<net_network_input> pending_inputs;

                /**
                 * @brief History of sent inputs for reconciliation
                 *
                 * @details Kept until acknowledged by server.
                 * Used to re-simulate from last confirmed state.
                 */
                std::vector<net_network_input> history;

                /**
                 * @brief Maximum history size
                 *
                 * @details Prevents unbounded growth.
                 * If history exceeds this, oldest entries are removed.
                 */
                size_t max_history_size = 128;
            };
        }
    }
}

#endif /* !NET_INPUT_BUFFER_HPP_ */
