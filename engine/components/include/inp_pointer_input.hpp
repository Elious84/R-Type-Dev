/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pointer Input - Mouse/touch input component
*/

#ifndef INP_POINTER_INPUT_HPP_
#define INP_POINTER_INPUT_HPP_

#include <cstdint>
#include <cmath>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Pointer (Mouse/Touch) Input component
             *
             * @details Stores mouse/touch input state including position,
             * clicks, drags, and hover information.
             */
            struct pointer_input {
                /**
                 * @brief Current pointer X position (screen coordinates)
                 */
                float x = 0.0f;

                /**
                 * @brief Current pointer Y position (screen coordinates)
                 */
                float y = 0.0f;

                /**
                 * @brief Previous frame X position
                 */
                float prev_x = 0.0f;

                /**
                 * @brief Previous frame Y position
                 */
                float prev_y = 0.0f;

                /**
                 * @brief Pointer delta X (movement this frame)
                 */
                float delta_x = 0.0f;

                /**
                 * @brief Pointer delta Y (movement this frame)
                 */
                float delta_y = 0.0f;

                /**
                 * @brief Mouse wheel delta
                 */
                float wheel_delta = 0.0f;

                /**
                 * @brief Button states (bit flags)
                 * Bit 0: Left button
                 * Bit 1: Right button
                 * Bit 2: Middle button
                 * Bit 3-7: Extra buttons
                 */
                uint8_t button_flags = 0;

                /**
                 * @brief Previous frame button flags
                 */
                uint8_t prev_button_flags = 0;

                /**
                 * @brief Is pointer currently over this entity
                 */
                bool is_hovering = false;

                /**
                 * @brief Was pointer hovering last frame
                 */
                bool was_hovering = false;

                /**
                 * @brief Drag start position X
                 */
                float drag_start_x = 0.0f;

                /**
                 * @brief Drag start position Y
                 */
                float drag_start_y = 0.0f;

                /**
                 * @brief Is currently dragging
                 */
                bool is_dragging = false;

                // Button masks
                static constexpr uint8_t LEFT_BUTTON   = 1 << 0;
                static constexpr uint8_t RIGHT_BUTTON  = 1 << 1;
                static constexpr uint8_t MIDDLE_BUTTON = 1 << 2;

                /**
                 * @brief Check if button is currently pressed
                 */
                inline bool isButtonPressed(uint8_t mask) const {
                    return (button_flags & mask) != 0;
                }

                /**
                 * @brief Check if button was just pressed this frame
                 */
                inline bool isButtonJustPressed(uint8_t mask) const {
                    return (button_flags & mask) != 0 && (prev_button_flags & mask) == 0;
                }

                /**
                 * @brief Check if button was just released this frame
                 */
                inline bool isButtonJustReleased(uint8_t mask) const {
                    return (button_flags & mask) == 0 && (prev_button_flags & mask) != 0;
                }

                /**
                 * @brief Check if hover state just started
                 */
                inline bool justStartedHovering() const {
                    return is_hovering && !was_hovering;
                }

                /**
                 * @brief Check if hover state just ended
                 */
                inline bool justStoppedHovering() const {
                    return !is_hovering && was_hovering;
                }

                /**
                 * @brief Update for next frame
                 */
                inline void update() {
                    prev_x = x;
                    prev_y = y;
                    delta_x = 0.0f;
                    delta_y = 0.0f;
                    wheel_delta = 0.0f;
                    prev_button_flags = button_flags;
                    was_hovering = is_hovering;
                }

                /**
                 * @brief Set position and calculate delta
                 */
                inline void setPosition(float new_x, float new_y) {
                    delta_x = new_x - x;
                    delta_y = new_y - y;
                    x = new_x;
                    y = new_y;
                }

                /**
                 * @brief Set button state
                 */
                inline void setButton(uint8_t mask, bool pressed) {
                    if (pressed)
                        button_flags |= mask;
                    else
                        button_flags &= ~mask;
                }

                /**
                 * @brief Get drag distance
                 */
                inline float getDragDistance() const {
                    if (!is_dragging) return 0.0f;
                    float dx = x - drag_start_x;
                    float dy = y - drag_start_y;
                    return std::sqrt(dx * dx + dy * dy);
                }
        };
    }
}

#endif /* !INP_POINTER_INPUT_HPP_ */
