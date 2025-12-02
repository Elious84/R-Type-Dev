/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input History - Circular buffer for input replay/prediction
*/

#ifndef INP_INPUT_HISTORY_HPP_
#define INP_INPUT_HISTORY_HPP_

#include <cstdint>
#include <array>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Historical input snapshot
             */
            struct input_snapshot {
                uint16_t flags = 0;        ///< Input flags at this time
                uint32_t frame_number = 0; ///< Frame when this was recorded
                float timestamp = 0.0f;    ///< Game time when recorded
                float analog_x = 0.0f;     ///< Analog X value
                float analog_y = 0.0f;     ///< Analog Y value

                input_snapshot() = default;
                input_snapshot(uint16_t f, uint32_t frame, float time, float ax = 0.0f, float ay = 0.0f)
                    : flags(f), frame_number(frame), timestamp(time), analog_x(ax), analog_y(ay) {}
            };

            /**
             * @brief Input History component
             *
             * @details Maintains a circular buffer of past inputs for:
             * - Client-side prediction and rollback
             * - Replay systems
             * - Input analysis and debugging
             * - Cheat detection (server-side)
             */
            struct input_history {
                /**
                 * @brief History buffer size (number of frames to keep)
                 */
                static constexpr std::size_t HISTORY_SIZE = 128;

                /**
                 * @brief Circular buffer of input snapshots
                 */
                std::array<input_snapshot, HISTORY_SIZE> history;

                /**
                 * @brief Current write position
                 */
                std::size_t write_index = 0;

                /**
                 * @brief Number of valid entries
                 */
                std::size_t count = 0;

                /**
                 * @brief Current frame number
                 */
                uint32_t current_frame = 0;

                /**
                 * @brief Add input snapshot to history
                 */
                void addSnapshot(uint16_t flags, float timestamp, float analog_x = 0.0f, float analog_y = 0.0f) {
                    history[write_index] = input_snapshot(flags, current_frame, timestamp, analog_x, analog_y);
                    write_index = (write_index + 1) % HISTORY_SIZE;
                    if (count < HISTORY_SIZE)
                        count++;
                    current_frame++;
                }

                /**
                 * @brief Get snapshot by frame number (relative to current)
                 * @param frames_ago How many frames back (0 = current, 1 = last frame, etc.)
                 */
                const input_snapshot* getSnapshot(std::size_t frames_ago) const {
                    if (frames_ago >= count)
                        return nullptr;

                    // Calculate the index (going backwards from write_index)
                    std::size_t index = (write_index + HISTORY_SIZE - frames_ago - 1) % HISTORY_SIZE;
                    return &history[index];
                }

                /**
                 * @brief Get most recent snapshot
                 */
                const input_snapshot* getLatest() const {
                    if (count == 0)
                        return nullptr;
                    std::size_t index = (write_index + HISTORY_SIZE - 1) % HISTORY_SIZE;
                    return &history[index];
                }

                /**
                 * @brief Find snapshot by frame number
                 */
                const input_snapshot* findByFrame(uint32_t frame_number) const {
                    for (std::size_t i = 0; i < count; ++i) {
                        if (history[i].frame_number == frame_number) {
                            return &history[i];
                        }
                    }
                    return nullptr;
                }

                /**
                 * @brief Clear history
                 */
                void clear() {
                    count = 0;
                    write_index = 0;
                    current_frame = 0;
                }

                /**
                 * @brief Get number of frames in history
                 */
                std::size_t size() const {
                    return count;
                }

                /**
                 * @brief Check if history is full
                 */
                bool isFull() const {
                    return count >= HISTORY_SIZE;
                }
            };
        }
    }
}

#endif /* !INP_INPUT_HISTORY_HPP_ */
