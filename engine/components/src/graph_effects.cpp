/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Visual Effects Components Implementation
*/

#include "graph_effects.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            // ========== flash implementation ==========

            flash::flash(float dur, Color col)
                : duration(dur), flashColor(col) {}

            void flash::trigger() {
                active = true;
                timer = 0.0f;
            }

            // ========== shake implementation ==========

            shake::shake(float amp, float dur)
                : amplitude(amp), duration(dur) {}

            void shake::trigger() {
                active = true;
                timer = 0.0f;
            }

            // ========== trail_renderer implementation ==========

            trail_renderer::trail_renderer(int points, float trailWidth, Color trailColor)
                : maxPoints(points), width(trailWidth), color(trailColor) {}

        } // namespace component
    } // namespace engine
} // namespace rtype
