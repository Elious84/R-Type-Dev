/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input Mapping - Rebindable control mappings
*/

#ifndef INP_INPUT_MAPPING_HPP_
#define INP_INPUT_MAPPING_HPP_

#include <cstdint>
#include <array>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Input device types
             */
            enum class input_device : uint8_t {
                KEYBOARD = 0,
                MOUSE = 1,
                GAMEPAD = 2,
                TOUCH = 3
            };

            /**
             * @brief Key/Button binding
             *
             * @details Maps a physical key/button to a logical action
             */
            struct key_binding {
                input_device device = input_device::KEYBOARD;
                int32_t key_code = -1;  ///< Raylib KeyboardKey, MouseButton, or GamepadButton
                uint16_t action_mask = 0;  ///< Which action this triggers

                key_binding() = default;
                key_binding(input_device dev, int32_t code, uint16_t action)
                    : device(dev), key_code(code), action_mask(action) {}

                bool isValid() const { return key_code >= 0; }
            };

            /**
             * @brief Input Mapping component
             *
             * @details Stores rebindable control mappings per entity.
             * Allows different entities to have different control schemes
             * (e.g., Player 1 uses WASD, Player 2 uses arrows).
             */
            struct input_mapping {
                /**
                 * @brief Maximum number of key bindings
                 */
                static constexpr std::size_t MAX_BINDINGS = 32;

                /**
                 * @brief Array of key bindings
                 */
                std::array<key_binding, MAX_BINDINGS> bindings;

                /**
                 * @brief Number of active bindings
                 */
                std::size_t binding_count = 0;

                /**
                 * @brief Deadzone for analog sticks (0.0 - 1.0)
                 */
                float analog_deadzone = 0.15f;

                /**
                 * @brief Gamepad index (for multi-player)
                 */
                int gamepad_id = 0;

                /**
                 * @brief Add or update a key binding
                 */
                bool addBinding(input_device device, int32_t key_code, uint16_t action_mask) {
                    // Check if binding already exists, update it
                    for (std::size_t i = 0; i < binding_count; ++i) {
                        if (bindings[i].device == device && bindings[i].key_code == key_code) {
                            bindings[i].action_mask = action_mask;
                            return true;
                        }
                    }

                    // Add new binding if space available
                    if (binding_count < MAX_BINDINGS) {
                        bindings[binding_count++] = key_binding(device, key_code, action_mask);
                        return true;
                    }
                    return false;
                }

                /**
                 * @brief Remove a key binding
                 */
                void removeBinding(input_device device, int32_t key_code) {
                    for (std::size_t i = 0; i < binding_count; ++i) {
                        if (bindings[i].device == device && bindings[i].key_code == key_code) {
                            // Shift remaining bindings
                            for (std::size_t j = i; j < binding_count - 1; ++j) {
                                bindings[j] = bindings[j + 1];
                            }
                            binding_count--;
                            return;
                        }
                    }
                }

                /**
                 * @brief Clear all bindings
                 */
                void clearBindings() {
                    binding_count = 0;
                }

                /**
                 * @brief Get action mask for a given key
                 */
                uint16_t getAction(input_device device, int32_t key_code) const {
                    for (std::size_t i = 0; i < binding_count; ++i) {
                        if (bindings[i].device == device && bindings[i].key_code == key_code) {
                            return bindings[i].action_mask;
                        }
                    }
                    return 0;
                }
            };
        }
    }
}

#endif /* !INP_INPUT_MAPPING_HPP_ */
