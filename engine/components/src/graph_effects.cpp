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

            // ========== particle_emitter implementation ==========

            void particle_emitter::triggerBurst() {
                burst = true;
                emissionTimer = 0.0f;
            }

            // ========== trail_renderer implementation ==========

            trail_renderer::trail_renderer(int points, float trailWidth, Color trailColor)
                : maxPoints(points), width(trailWidth), color(trailColor) {}

            // ========== blink implementation ==========

            blink::blink(float blinkInterval, int count)
                : interval(blinkInterval), blinkCount(count) {}

            // ========== pulse implementation ==========

            pulse::pulse(float min, float max, float spd)
                : minScale(min), maxScale(max), speed(spd) {}

            // ========== color_cycle implementation ==========

            color_cycle::color_cycle(std::vector<Color> colorList, float cycleSpeed)
                : colors(colorList), speed(cycleSpeed) {}

        } // namespace component
    } // namespace engine
} // namespace rtype
