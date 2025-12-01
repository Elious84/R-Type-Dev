/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkInput - Network input component for client inputs
*/

#ifndef NET_NETWORK_INPUT_HPP_
#define NET_NETWORK_INPUT_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Input state structure
             *
             * @details Stores the state of all inputs at a given time.
             * Bit flags for efficient storage and transmission.
             */
            struct input_state {
                /**
                 * @brief Input flags
                 *
                 * @details Bit field for input state:
                 * - Bit 0: Move Up
                 * - Bit 1: Move Down
                 * - Bit 2: Move Left
                 * - Bit 3: Move Right
                 * - Bit 4: Fire
                 * - Bit 5: Special Action
                 * - Bit 6-7: Reserved
                 */
                uint8_t flags = 0;

                /**
                 * @brief Mouse/Analog X position (-1.0 to 1.0)
                 */
                float analog_x = 0.0f;

                /**
                 * @brief Mouse/Analog Y position (-1.0 to 1.0)
                 */
                float analog_y = 0.0f;

                // Input bit masks
                static constexpr uint8_t UP    = 1 << 0;
                static constexpr uint8_t DOWN  = 1 << 1;
                static constexpr uint8_t LEFT  = 1 << 2;
                static constexpr uint8_t RIGHT = 1 << 3;
                static constexpr uint8_t FIRE  = 1 << 4;
                static constexpr uint8_t SPECIAL = 1 << 5;

                inline bool is_up() const { return flags & UP; }
                inline bool is_down() const { return flags & DOWN; }
                inline bool is_left() const { return flags & LEFT; }
                inline bool is_right() const { return flags & RIGHT; }
                inline bool is_fire() const { return flags & FIRE; }
                inline bool is_special() const { return flags & SPECIAL; }

                inline void set_up(bool value) { value ? flags |= UP : flags &= ~UP; }
                inline void set_down(bool value) { value ? flags |= DOWN : flags &= ~DOWN; }
                inline void set_left(bool value) { value ? flags |= LEFT : flags &= ~LEFT; }
                inline void set_right(bool value) { value ? flags |= RIGHT : flags &= ~RIGHT; }
                inline void set_fire(bool value) { value ? flags |= FIRE : flags &= ~FIRE; }
                inline void set_special(bool value) { value ? flags |= SPECIAL : flags &= ~SPECIAL; }

                inline bool operator==(const input_state& other) const {
                    return flags == other.flags
                           && analog_x == other.analog_x
                           && analog_y == other.analog_y;
                }

                inline bool operator!=(const input_state& other) const {
                    return !(*this == other);
                }
            };

            /**
             * @brief Network Input component
             *
             * @details Represents a single input command with sequence number
             * and timestamp for client-side prediction and server reconciliation.
             *
             * @example
             * // Client sends input
             * net_network_input input;
             * input.sequence_number = next_seq++;
             * input.timestamp = current_time_ms();
             * input.state.set_up(true);
             * input.acknowledged = false;
             */
            struct net_network_input {
                /**
                 * @brief Sequence number for this input
                 *
                 * @details Monotonically increasing number.
                 * Used to detect lost inputs and order inputs correctly.
                 */
                uint32_t sequence_number = 0;

                /**
                 * @brief Timestamp when input was generated (milliseconds)
                 */
                uint64_t timestamp = 0;

                /**
                 * @brief Input state (keys, buttons, analog)
                 */
                input_state state;

                /**
                 * @brief Acknowledged by server flag
                 *
                 * @details Set to true when server confirms receipt of this input.
                 * Used for input history cleanup and reconciliation.
                 */
                bool acknowledged = false;

                /**
                 * @brief Check if input is valid
                 *
                 * @return true if sequence_number and timestamp are non-zero
                 * @return false otherwise
                 */
                inline bool is_valid() const {
                    return sequence_number > 0 && timestamp > 0;
                }

                /**
                 * @brief Mark as acknowledged by server
                 */
                inline void acknowledge() {
                    acknowledged = true;
                }

                /**
                 * @brief Check if newer than another input
                 *
                 * @param other Other input to compare
                 * @return true if this input is newer
                 * @return false otherwise
                 */
                inline bool is_newer_than(const net_network_input& other) const {
                    return sequence_number > other.sequence_number;
                }
            };
        }
    }
}

#endif /* !NET_NETWORK_INPUT_HPP_ */
