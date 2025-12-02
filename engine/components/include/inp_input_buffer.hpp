/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input Buffer - Buffered input for combos and sequences
*/

#ifndef INP_INPUT_BUFFER_HPP_
#define INP_INPUT_BUFFER_HPP_

#include <cstdint>
#include <array>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Buffered Input Entry
             *
             * @details Represents a single input event with timing information
             */
            struct buffered_input {
                uint16_t input_mask = 0;  ///< Which input(s) were pressed
                float timestamp = 0.0f;   ///< When the input occurred (game time)
                bool consumed = false;    ///< Whether this input has been used

                buffered_input() = default;
                buffered_input(uint16_t mask, float time)
                    : input_mask(mask), timestamp(time), consumed(false) {}
            };

            /**
             * @brief Input Buffer component
             *
             * @details Maintains a circular buffer of recent inputs for:
             * - Combo systems (fighting game style)
             * - Input buffering (press jump before landing)
             * - Sequence detection (cheat codes, special moves)
             *
             * Inputs automatically expire after the buffer window duration.
             */
            struct input_buffer {
                /**
                 * @brief Maximum number of buffered inputs
                 */
                static constexpr std::size_t BUFFER_SIZE = 16;

                /**
                 * @brief Circular buffer of inputs
                 */
                std::array<buffered_input, BUFFER_SIZE> buffer;

                /**
                 * @brief Current write position in circular buffer
                 */
                std::size_t write_index = 0;

                /**
                 * @brief Number of valid entries in buffer
                 */
                std::size_t count = 0;

                /**
                 * @brief How long inputs remain in buffer (seconds)
                 */
                float buffer_window = 0.2f;

                /**
                 * @brief Current game time
                 */
                float current_time = 0.0f;

                /**
                 * @brief Add input to buffer
                 */
                void addInput(uint16_t input_mask, float time) {
                    buffer[write_index] = buffered_input(input_mask, time);
                    write_index = (write_index + 1) % BUFFER_SIZE;
                    if (count < BUFFER_SIZE)
                        count++;
                    current_time = time;
                }

                /**
                 * @brief Update buffer, removing expired inputs
                 */
                void update(float time) {
                    current_time = time;
                    // Mark expired inputs as consumed
                    for (std::size_t i = 0; i < count; ++i) {
                        auto& input = buffer[i];
                        if ((current_time - input.timestamp) > buffer_window) {
                            input.consumed = true;
                        }
                    }
                }

                /**
                 * @brief Check if an input exists in buffer (unconsumed)
                 */
                bool hasInput(uint16_t mask, float max_age = -1.0f) const {
                    float age_limit = (max_age < 0) ? buffer_window : max_age;
                    for (std::size_t i = 0; i < count; ++i) {
                        const auto& input = buffer[i];
                        if (!input.consumed &&
                            (input.input_mask & mask) != 0 &&
                            (current_time - input.timestamp) <= age_limit) {
                            return true;
                        }
                    }
                    return false;
                }

                /**
                 * @brief Consume (mark as used) the first matching input
                 */
                bool consumeInput(uint16_t mask) {
                    for (std::size_t i = 0; i < count; ++i) {
                        auto& input = buffer[i];
                        if (!input.consumed &&
                            (input.input_mask & mask) != 0 &&
                            (current_time - input.timestamp) <= buffer_window) {
                            input.consumed = true;
                            return true;
                        }
                    }
                    return false;
                }

                /**
                 * @brief Clear all buffered inputs
                 */
                void clear() {
                    count = 0;
                    write_index = 0;
                }
            };
        }
    }
}

#endif /* !INP_INPUT_BUFFER_HPP_ */
