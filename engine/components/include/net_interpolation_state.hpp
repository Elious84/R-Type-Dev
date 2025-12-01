/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InterpolationState - Entity interpolation component
*/

#ifndef NET_INTERPOLATION_STATE_HPP_
#define NET_INTERPOLATION_STATE_HPP_

#include "phx_position.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Interpolation State component
             *
             * @details Smoothly interpolates entity position between network updates.
             * Used for non-predicted entities (other players, enemies) to provide
             * smooth visual movement despite network latency.
             *
             * @example
             * // Setup interpolation between two positions
             * auto& interp = registry.get_component<net_interpolation_state>(entity);
             * interp.from = current_position;
             * interp.to = received_position;
             * interp.interpolation_time = 0.1f; // 100ms interpolation
             * interp.current_time = 0.0f;
             */
            struct net_interpolation_state {
                /**
                 * @brief Starting position (interpolation source)
                 */
                position from = {0.0f, 0.0f};

                /**
                 * @brief Target position (interpolation destination)
                 */
                position to = {0.0f, 0.0f};

                /**
                 * @brief Total interpolation time in seconds
                 *
                 * @details Typically matches network update interval (e.g., 0.05s for 20Hz)
                 */
                float interpolation_time = 0.0f;

                /**
                 * @brief Current elapsed time in seconds
                 *
                 * @details Incremented each frame. When >= interpolation_time,
                 * interpolation is complete.
                 */
                float current_time = 0.0f;

                /**
                 * @brief Check if interpolation is active
                 *
                 * @return true if currently interpolating
                 * @return false if interpolation complete or not started
                 */
                inline bool is_interpolating() const {
                    return current_time < interpolation_time && interpolation_time > 0.0f;
                }

                /**
                 * @brief Get interpolation progress (0.0 to 1.0)
                 *
                 * @return Interpolation progress
                 */
                inline float get_progress() const {
                    if (interpolation_time <= 0.0f)
                        return 1.0f;
                    return current_time / interpolation_time;
                }

                /**
                 * @brief Get interpolated position at current time
                 *
                 * @return Interpolated position
                 */
                inline position get_interpolated_position() const {
                    float t = get_progress();
                    if (t >= 1.0f)
                        return to;

                    return {
                        from.x + (to.x - from.x) * t,
                        from.y + (to.y - from.y) * t
                    };
                }

                /**
                 * @brief Start new interpolation
                 *
                 * @param start Starting position
                 * @param end Target position
                 * @param duration Interpolation duration in seconds
                 */
                inline void start_interpolation(const position& start, const position& end, float duration) {
                    from = start;
                    to = end;
                    interpolation_time = duration;
                    current_time = 0.0f;
                }

                /**
                 * @brief Update interpolation time
                 *
                 * @param delta_time Time elapsed since last update in seconds
                 */
                inline void update(float delta_time) {
                    current_time += delta_time;
                }

                /**
                 * @brief Reset interpolation state
                 */
                inline void reset() {
                    from = {0.0f, 0.0f};
                    to = {0.0f, 0.0f};
                    interpolation_time = 0.0f;
                    current_time = 0.0f;
                }
            };
        }
    }
}

#endif /* !NET_INTERPOLATION_STATE_HPP_ */
