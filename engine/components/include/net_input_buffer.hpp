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
             * // Add input to buffer
             * auto& buffer = registry.get_component<net_input_buffer>(player);
             * buffer.add_input(current_input);
             * buffer.cleanup_acknowledged(last_acked_sequence);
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

                /**
                 * @brief Add new input to pending queue
                 *
                 * @param input Input to add
                 */
                inline void add_input(const net_network_input& input) {
                    pending_inputs.push(input);
                }

                /**
                 * @brief Add input to history
                 *
                 * @param input Input to store in history
                 */
                inline void add_to_history(const net_network_input& input) {
                    history.push_back(input);

                    // Trim history if too large
                    if (history.size() > max_history_size) {
                        history.erase(history.begin());
                    }
                }

                /**
                 * @brief Get next pending input
                 *
                 * @return Next pending input (removed from queue)
                 */
                inline net_network_input pop_pending() {
                    if (pending_inputs.empty())
                        return {};

                    net_network_input input = pending_inputs.front();
                    pending_inputs.pop();
                    return input;
                }

                /**
                 * @brief Check if there are pending inputs
                 *
                 * @return true if pending queue not empty
                 * @return false otherwise
                 */
                inline bool has_pending() const {
                    return !pending_inputs.empty();
                }

                /**
                 * @brief Get number of pending inputs
                 *
                 * @return Number of pending inputs
                 */
                inline size_t pending_count() const {
                    return pending_inputs.size();
                }

                /**
                 * @brief Get number of inputs in history
                 *
                 * @return History size
                 */
                inline size_t history_count() const {
                    return history.size();
                }

                /**
                 * @brief Cleanup acknowledged inputs from history
                 *
                 * @param last_acked_sequence Last sequence number acknowledged by server
                 */
                inline void cleanup_acknowledged(uint32_t last_acked_sequence) {
                    auto it = history.begin();
                    while (it != history.end()) {
                        if (it->sequence_number <= last_acked_sequence) {
                            it = history.erase(it);
                        } else {
                            ++it;
                        }
                    }
                }

                /**
                 * @brief Get all inputs after a specific sequence number
                 *
                 * @param sequence Sequence number to start from
                 * @return Vector of inputs after sequence
                 */
                inline std::vector<net_network_input> get_inputs_after(uint32_t sequence) const {
                    std::vector<net_network_input> result;
                    for (const auto& input : history) {
                        if (input.sequence_number > sequence) {
                            result.push_back(input);
                        }
                    }
                    return result;
                }

                /**
                 * @brief Clear all buffers
                 */
                inline void clear() {
                    while (!pending_inputs.empty())
                        pending_inputs.pop();
                    history.clear();
                }

                /**
                 * @brief Clear pending inputs only
                 */
                inline void clear_pending() {
                    while (!pending_inputs.empty())
                        pending_inputs.pop();
                }

                /**
                 * @brief Clear history only
                 */
                inline void clear_history() {
                    history.clear();
                }
            };
        }
    }
}

#endif /* !NET_INPUT_BUFFER_HPP_ */
