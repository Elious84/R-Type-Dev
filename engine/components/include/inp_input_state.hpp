/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input State - Local input state component
*/

#ifndef INP_INPUT_STATE_HPP_
#define INP_INPUT_STATE_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Local Input State component
             *
             * @details Stores the current frame's input state for local gameplay.
             * This is separate from network inputs and is used for immediate
             * local response and single-player games.
             *
             * Bit flags for efficient storage:
             * - Bit 0-3: Directional inputs
             * - Bit 4-7: Action buttons
             * - Bit 8-15: Special/custom inputs
             */
            struct input_state {
                /**
                 * @brief Input flags bitfield
                 */
                uint16_t flags = 0;

                /**
                 * @brief Flags from previous frame (for edge detection)
                 */
                uint16_t prev_flags = 0;

                // Directional input masks
                static constexpr uint16_t UP    = 1 << 0;
                static constexpr uint16_t DOWN  = 1 << 1;
                static constexpr uint16_t LEFT  = 1 << 2;
                static constexpr uint16_t RIGHT = 1 << 3;

                // Action button masks
                static constexpr uint16_t ACTION_A = 1 << 4;  // Primary action (shoot/jump)
                static constexpr uint16_t ACTION_B = 1 << 5;  // Secondary action (dash/special)
                static constexpr uint16_t ACTION_X = 1 << 6;  // Tertiary action
                static constexpr uint16_t ACTION_Y = 1 << 7;  // Quaternary action

                // UI/System inputs
                static constexpr uint16_t START  = 1 << 8;  // Pause/menu
                static constexpr uint16_t SELECT = 1 << 9;  // Select/back

                // Extended actions
                static constexpr uint16_t L_BUMPER = 1 << 10;
                static constexpr uint16_t R_BUMPER = 1 << 11;
                static constexpr uint16_t L_TRIGGER = 1 << 12;
                static constexpr uint16_t R_TRIGGER = 1 << 13;

                /**
                 * @brief Check if input is currently pressed
                 */
                inline bool isPressed(uint16_t mask) const {
                    return (flags & mask) != 0;
                }

                /**
                 * @brief Check if input was just pressed this frame
                 */
                inline bool isJustPressed(uint16_t mask) const {
                    return (flags & mask) != 0 && (prev_flags & mask) == 0;
                }

                /**
                 * @brief Check if input was just released this frame
                 */
                inline bool isJustReleased(uint16_t mask) const {
                    return (flags & mask) == 0 && (prev_flags & mask) != 0;
                }

                /**
                 * @brief Update for next frame (store current as previous)
                 */
                inline void update() {
                    prev_flags = flags;
                }

                /**
                 * @brief Set input flag
                 */
                inline void setInput(uint16_t mask, bool value) {
                    if (value)
                        flags |= mask;
                    else
                        flags &= ~mask;
                }

                /**
                 * @brief Clear all inputs
                 */
                inline void clear() {
                    prev_flags = flags;
                    flags = 0;
                }
            };
        }
    }
}

#endif /* !INP_INPUT_STATE_HPP_ */
