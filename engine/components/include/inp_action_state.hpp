/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Action State - High-level action state with cooldowns
*/

#ifndef INP_ACTION_STATE_HPP_
#define INP_ACTION_STATE_HPP_

#include <cstdint>
#include <array>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Individual action with cooldown tracking
             */
            struct action {
                bool is_active = false;        ///< Is the action currently active
                float cooldown_remaining = 0.0f;  ///< Time until action can be used again
                float cooldown_duration = 0.0f;   ///< Total cooldown duration
                uint32_t use_count = 0;           ///< How many times action has been used
                float duration = 0.0f;            ///< How long action has been active
                bool can_cancel = true;           ///< Can this action be cancelled

                /**
                 * @brief Check if action is ready to use
                 */
                inline bool isReady() const {
                    return cooldown_remaining <= 0.0f && !is_active;
                }

                /**
                 * @brief Activate the action
                 */
                inline void activate() {
                    is_active = true;
                    duration = 0.0f;
                    use_count++;
                }

                /**
                 * @brief Deactivate and start cooldown
                 */
                inline void deactivate() {
                    is_active = false;
                    cooldown_remaining = cooldown_duration;
                }

                /**
                 * @brief Update cooldown and duration
                 */
                inline void update(float delta_time) {
                    if (is_active) {
                        duration += delta_time;
                    }
                    if (cooldown_remaining > 0.0f) {
                        cooldown_remaining -= delta_time;
                        if (cooldown_remaining < 0.0f)
                            cooldown_remaining = 0.0f;
                    }
                }
            };

            /**
             * @brief Common game action IDs
             */
            enum class action_id : uint8_t {
                MOVE = 0,
                JUMP = 1,
                DASH = 2,
                ATTACK_PRIMARY = 3,
                ATTACK_SECONDARY = 4,
                SPECIAL_1 = 5,
                SPECIAL_2 = 6,
                INTERACT = 7,
                RELOAD = 8,
                CROUCH = 9,
                BLOCK = 10,
                CUSTOM_1 = 11,
                CUSTOM_2 = 12,
                CUSTOM_3 = 13,
                CUSTOM_4 = 14,
                CUSTOM_5 = 15
            };

            /**
             * @brief Action State component
             *
             * @details Manages high-level game actions with cooldowns,
             * durations, and state tracking. This is more game-specific
             * than raw input and allows for complex action systems.
             */
            struct action_state {
                /**
                 * @brief Maximum number of trackable actions
                 */
                static constexpr std::size_t MAX_ACTIONS = 16;

                /**
                 * @brief Array of actions
                 */
                std::array<action, MAX_ACTIONS> actions;

                /**
                 * @brief Get action by ID
                 */
                inline action& getAction(action_id id) {
                    return actions[static_cast<std::size_t>(id)];
                }

                /**
                 * @brief Get action by ID (const)
                 */
                inline const action& getAction(action_id id) const {
                    return actions[static_cast<std::size_t>(id)];
                }

                /**
                 * @brief Set cooldown for an action
                 */
                inline void setCooldown(action_id id, float cooldown) {
                    actions[static_cast<std::size_t>(id)].cooldown_duration = cooldown;
                }

                /**
                 * @brief Check if action is ready
                 */
                inline bool isReady(action_id id) const {
                    return actions[static_cast<std::size_t>(id)].isReady();
                }

                /**
                 * @brief Check if action is currently active
                 */
                inline bool isActive(action_id id) const {
                    return actions[static_cast<std::size_t>(id)].is_active;
                }

                /**
                 * @brief Activate an action
                 */
                inline bool tryActivate(action_id id) {
                    auto& act = actions[static_cast<std::size_t>(id)];
                    if (act.isReady()) {
                        act.activate();
                        return true;
                    }
                    return false;
                }

                /**
                 * @brief Force deactivate an action
                 */
                inline void deactivate(action_id id) {
                    actions[static_cast<std::size_t>(id)].deactivate();
                }

                /**
                 * @brief Cancel action if cancellable
                 */
                inline bool cancel(action_id id) {
                    auto& act = actions[static_cast<std::size_t>(id)];
                    if (act.is_active && act.can_cancel) {
                        act.is_active = false;
                        return true;
                    }
                    return false;
                }

                /**
                 * @brief Update all actions
                 */
                inline void updateAll(float delta_time) {
                    for (auto& act : actions) {
                        act.update(delta_time);
                    }
                }

                /**
                 * @brief Reset all actions
                 */
                inline void resetAll() {
                    for (auto& act : actions) {
                        act.is_active = false;
                        act.cooldown_remaining = 0.0f;
                        act.duration = 0.0f;
                    }
                }
            };
        }
    }
}

#endif /* !INP_ACTION_STATE_HPP_ */
