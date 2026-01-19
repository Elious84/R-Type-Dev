/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input processing system implementation
*/

#include "inp_input_processing.hpp"
#include <cmath>

namespace rtype {
    namespace engine {
        namespace system {
            void input_to_movement_system(
                Registry &registry,
                rtype::utils::hybrid_array<engine::component::input_state>& input_states,
                rtype::utils::hybrid_array<engine::component::velocity>& velocities,
                rtype::utils::hybrid_array<engine::component::controllable>& controllables
            ) {
                for (auto&& [input, velocity, controllable] : rtype::Zipper(input_states, velocities, controllables)) {
                    // Get directional input
                    float move_x = 0.0f;
                    float move_y = 0.0f;

                    if (input.isPressed(engine::component::input_state::LEFT))
                        move_x -= 1.0f;
                    if (input.isPressed(engine::component::input_state::RIGHT))
                        move_x += 1.0f;
                    if (input.isPressed(engine::component::input_state::UP))
                        move_y -= 1.0f;
                    if (input.isPressed(engine::component::input_state::DOWN))
                        move_y += 1.0f;

                    // Normalize diagonal movement
                    float magnitude = sqrtf(move_x * move_x + move_y * move_y);
                    if (magnitude > 0.0f) {
                        move_x /= magnitude;
                        move_y /= magnitude;
                    }

                    // Apply speed
                    velocity.x = move_x * controllable.speed;
                    velocity.y = move_y * controllable.speed;
                }
            }

            void input_to_action_system(
                Registry &registry,
                rtype::utils::hybrid_array<engine::component::input_state>& input_states,
                rtype::utils::hybrid_array<engine::component::action_state>& action_states,
                float delta_time
            ) {
                for (auto&& [input, act_state] : rtype::Zipper(input_states, action_states)) {
                    // Update all action cooldowns
                    act_state.updateAll(delta_time);

                    // Map inputs to actions

                    // Jump/Primary action (just pressed)
                    if (input.isJustPressed(engine::component::input_state::ACTION_A)) {
                        act_state.tryActivate(engine::component::action_id::ATTACK_PRIMARY);
                    }

                    // Dash/Secondary action (just pressed)
                    if (input.isJustPressed(engine::component::input_state::ACTION_B)) {
                        act_state.tryActivate(engine::component::action_id::DASH);
                    }

                    // Special actions
                    if (input.isJustPressed(engine::component::input_state::ACTION_X)) {
                        act_state.tryActivate(engine::component::action_id::SPECIAL_1);
                    }

                    if (input.isJustPressed(engine::component::input_state::ACTION_Y)) {
                        act_state.tryActivate(engine::component::action_id::SPECIAL_2);
                    }

                    // Interact (just pressed)
                    if (input.isJustPressed(engine::component::input_state::ACTION_X)) {
                        act_state.tryActivate(engine::component::action_id::INTERACT);
                    }

                    // Reload (just pressed)
                    if (input.isJustPressed(engine::component::input_state::R_BUMPER)) {
                        act_state.tryActivate(engine::component::action_id::RELOAD);
                    }

                    // Block/Shield (held)
                    if (input.isPressed(engine::component::input_state::L_TRIGGER)) {
                        if (!act_state.isActive(engine::component::action_id::BLOCK)) {
                            act_state.tryActivate(engine::component::action_id::BLOCK);
                        }
                    } else {
                        if (act_state.isActive(engine::component::action_id::BLOCK)) {
                            act_state.deactivate(engine::component::action_id::BLOCK);
                        }
                    }

                    // Continuous fire (held)
                    if (input.isPressed(engine::component::input_state::ACTION_A)) {
                        if (act_state.isReady(engine::component::action_id::ATTACK_PRIMARY)) {
                            act_state.tryActivate(engine::component::action_id::ATTACK_PRIMARY);
                        }
                    }

                    // Auto-deactivate single-frame actions
                    auto& primary = act_state.getAction(engine::component::action_id::ATTACK_PRIMARY);
                    if (primary.is_active && primary.duration > 0.016f) { // ~1 frame
                        primary.deactivate();
                    }

                    auto& dash = act_state.getAction(engine::component::action_id::DASH);
                    if (dash.is_active && dash.duration > 0.016f) {
                        dash.deactivate();
                    }
                }
            }

            void input_buffering_system(
                Registry &registry,
                rtype::utils::hybrid_array<engine::component::input_state>& input_states,
                rtype::utils::hybrid_array<engine::component::input_buffer>& input_buffers,
                float game_time
            ) {
                for (auto&& [input, buf] : rtype::Zipper(input_states, input_buffers)) {
                    // Update buffer (expire old inputs)
                    buf.update(game_time);

                    // Add new inputs (just pressed)
                    if (input.isJustPressed(engine::component::input_state::ACTION_A)) {
                        buf.addInput(engine::component::input_state::ACTION_A, game_time);
                    }
                    if (input.isJustPressed(engine::component::input_state::ACTION_B)) {
                        buf.addInput(engine::component::input_state::ACTION_B, game_time);
                    }
                    if (input.isJustPressed(engine::component::input_state::ACTION_X)) {
                        buf.addInput(engine::component::input_state::ACTION_X, game_time);
                    }
                    if (input.isJustPressed(engine::component::input_state::ACTION_Y)) {
                        buf.addInput(engine::component::input_state::ACTION_Y, game_time);
                    }

                    // Add directional inputs
                    if (input.isJustPressed(engine::component::input_state::UP)) {
                        buf.addInput(engine::component::input_state::UP, game_time);
                    }
                    if (input.isJustPressed(engine::component::input_state::DOWN)) {
                        buf.addInput(engine::component::input_state::DOWN, game_time);
                    }
                    if (input.isJustPressed(engine::component::input_state::LEFT)) {
                        buf.addInput(engine::component::input_state::LEFT, game_time);
                    }
                    if (input.isJustPressed(engine::component::input_state::RIGHT)) {
                        buf.addInput(engine::component::input_state::RIGHT, game_time);
                    }
                }
            }
        }
    }
}
