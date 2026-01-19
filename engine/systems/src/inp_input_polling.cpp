/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input polling system implementation
*/

#include "inp_input_polling.hpp"
#include "Zipper.hpp"
#include <raylib.h>
#include <cmath>
#include <optional>

namespace rtype {
    namespace engine {
        namespace system {
            void input_polling_system(
                Registry &registry,
                rtype::utils::hybrid_array<engine::component::input_state>& input_states,
                rtype::utils::hybrid_array<engine::component::input_mapping>& mappings
            ) {
                // Iterate over all entities with input_state
                for (size_t i = 0; i < input_states.size(); ++i) {
                    auto& input_opt = input_states[i];

                    if (!input_opt.has_value())
                        continue;

                    engine::component::input_state& input = input_opt.value();

                    // Store previous frame state
                    input.update();

                    // Check if entity has custom mapping (optional)
                    bool has_mapping = (i < mappings.size() && mappings[i].has_value());

                    // If entity has custom mapping, use it
                    if (has_mapping) {
                        engine::component::input_mapping& mapping = mappings[i].value();
                        
                        // Process all key bindings
                        for (size_t j = 0; j < mapping.binding_count; ++j) {
                            const auto& binding = mapping.bindings[j];

                            bool is_pressed = false;

                            switch (binding.device) {
                                case engine::component::input_device::KEYBOARD:
                                    is_pressed = IsKeyDown(binding.key_code);
                                    break;

                                case engine::component::input_device::GAMEPAD:
                                    if (IsGamepadAvailable(mapping.gamepad_id)) {
                                        is_pressed = IsGamepadButtonDown(mapping.gamepad_id, binding.key_code);
                                    }
                                    break;

                                case engine::component::input_device::MOUSE:
                                    is_pressed = IsMouseButtonDown(binding.key_code);
                                    break;

                                default:
                                    break;
                            }

                            input.setInput(binding.action_mask, is_pressed);
                        }

                        // Handle analog inputs for gamepad
                        if (IsGamepadAvailable(mapping.gamepad_id)) {
                            float left_x = GetGamepadAxisMovement(mapping.gamepad_id, GAMEPAD_AXIS_LEFT_X);
                            float left_y = GetGamepadAxisMovement(mapping.gamepad_id, GAMEPAD_AXIS_LEFT_Y);

                            // Apply deadzone
                            if (std::fabs(left_x) < mapping.analog_deadzone) left_x = 0.0f;
                            if (std::fabs(left_y) < mapping.analog_deadzone) left_y = 0.0f;

                            // Convert analog to digital inputs
                            input.setInput(engine::component::input_state::LEFT, left_x < -0.5f);
                            input.setInput(engine::component::input_state::RIGHT, left_x > 0.5f);
                            input.setInput(engine::component::input_state::UP, left_y < -0.5f);
                            input.setInput(engine::component::input_state::DOWN, left_y > 0.5f);
                        }
                    } else {
                        // Default keyboard controls

                        // Directional inputs (arrow keys + WASD)
                        input.setInput(engine::component::input_state::UP,
                            IsKeyDown(KEY_UP) || IsKeyDown(KEY_W));
                        input.setInput(engine::component::input_state::DOWN,
                            IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S));
                        input.setInput(engine::component::input_state::LEFT,
                            IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A));
                        input.setInput(engine::component::input_state::RIGHT,
                            IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D));

                        // Action buttons
                        input.setInput(engine::component::input_state::ACTION_A,
                            IsKeyDown(KEY_SPACE));
                        input.setInput(engine::component::input_state::ACTION_B,
                            IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT));
                        input.setInput(engine::component::input_state::ACTION_X,
                            IsKeyDown(KEY_E));
                        input.setInput(engine::component::input_state::ACTION_Y,
                            IsKeyDown(KEY_Q));

                        // UI inputs
                        input.setInput(engine::component::input_state::START,
                            IsKeyDown(KEY_ENTER));
                        input.setInput(engine::component::input_state::SELECT,
                            IsKeyDown(KEY_ESCAPE));

                        // Bumpers/Triggers
                        input.setInput(engine::component::input_state::L_BUMPER,
                            IsKeyDown(KEY_ONE));
                        input.setInput(engine::component::input_state::R_BUMPER,
                            IsKeyDown(KEY_TWO));
                        input.setInput(engine::component::input_state::L_TRIGGER,
                            IsKeyDown(KEY_THREE));
                        input.setInput(engine::component::input_state::R_TRIGGER,
                            IsKeyDown(KEY_FOUR));
                    }
                }
            }

            void pointer_polling_system(
                Registry &registry,
                rtype::utils::hybrid_array<engine::component::pointer_input>& pointer_inputs
            ) {
                for (size_t i = 0; i < pointer_inputs.size(); ++i) {
                    auto& pointer_opt = pointer_inputs[i];

                    if (!pointer_opt.has_value())
                        continue;

                    engine::component::pointer_input& pointer = pointer_opt.value();
                    // Get current mouse position
                    Vector2 mouse_pos = GetMousePosition();
                    pointer.setPosition(mouse_pos.x, mouse_pos.y);

                    // Get mouse buttons
                    pointer.setButton(engine::component::pointer_input::LEFT_BUTTON,
                        IsMouseButtonDown(MOUSE_BUTTON_LEFT));
                    pointer.setButton(engine::component::pointer_input::RIGHT_BUTTON,
                        IsMouseButtonDown(MOUSE_BUTTON_RIGHT));
                    pointer.setButton(engine::component::pointer_input::MIDDLE_BUTTON,
                        IsMouseButtonDown(MOUSE_BUTTON_MIDDLE));

                    // Get mouse wheel
                    pointer.wheel_delta = GetMouseWheelMove();

                    // Handle drag state
                    if (pointer.isButtonJustPressed(engine::component::pointer_input::LEFT_BUTTON)) {
                        pointer.is_dragging = true;
                        pointer.drag_start_x = pointer.x;
                        pointer.drag_start_y = pointer.y;
                    }
                    if (pointer.isButtonJustReleased(engine::component::pointer_input::LEFT_BUTTON)) {
                        pointer.is_dragging = false;
                    }
                }
            }
        }
    }
}
