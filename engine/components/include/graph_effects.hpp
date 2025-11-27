/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Visual Effects Components
*/

#ifndef GRAPH_EFFECTS_HPP_
#define GRAPH_EFFECTS_HPP_

#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Flash effect component for damage/hit feedback
             */
            struct flash {
                float duration{0.2f};           ///< Flash duration in seconds
                float timer{0.0f};              ///< Current timer
                Color flashColor{WHITE};        ///< Flash color
                bool active{false};             ///< Is flash active

                /**
                 * @brief Default constructor
                 */
                flash() = default;

                /**
                 * @brief Constructor with flash parameters
                 * @param dur Flash duration
                 * @param col Flash color
                 */
                flash(float dur, Color col);

                /**
                 * @brief Trigger the flash effect
                 */
                void trigger();
            };

            /**
             * @brief Shake effect component
             */
            struct shake {
                float amplitude{5.0f};          ///< Shake intensity
                float duration{0.3f};           ///< Shake duration
                float timer{0.0f};              ///< Current timer
                Vector2 offset{0.0f, 0.0f};    ///< Current shake offset
                bool active{false};             ///< Is shake active

                /**
                 * @brief Default constructor
                 */
                shake() = default;

                /**
                 * @brief Constructor with shake parameters
                 * @param amp Amplitude
                 * @param dur Duration
                 */
                shake(float amp, float dur);

                /**
                 * @brief Trigger the shake effect
                 */
                void trigger();
            };

            /**
             * @brief Particle emitter component
             */
            struct particle_emitter {
                Vector2 velocity{0.0f, 0.0f};   ///< Base velocity for particles
                Vector2 velocityVariation{10.0f, 10.0f}; ///< Velocity randomness
                float lifetime{1.0f};           ///< Particle lifetime in seconds
                float lifetimeVariation{0.2f};  ///< Lifetime randomness
                float emissionRate{10.0f};      ///< Particles per second
                float emissionTimer{0.0f};      ///< Internal emission timer
                int maxParticles{100};          ///< Maximum particle count
                Color startColor{WHITE};        ///< Starting particle color
                Color endColor{BLANK};          ///< Ending particle color
                float startSize{5.0f};          ///< Starting particle size
                float endSize{0.0f};            ///< Ending particle size
                bool active{true};              ///< Is emitter active

                /**
                 * @brief Default constructor
                 */
                particle_emitter() = default;
            };

            /**
             * @brief Trail renderer component for motion trails
             */
            struct trail_renderer {
                int maxPoints{20};              ///< Maximum trail points
                float pointLifetime{0.5f};      ///< Lifetime of each point
                float width{5.0f};              ///< Trail width
                Color color{WHITE};             ///< Trail color
                bool active{true};              ///< Is trail active

                /**
                 * @brief Default constructor
                 */
                trail_renderer() = default;

                /**
                 * @brief Constructor with parameters
                 * @param points Maximum number of points
                 * @param trailWidth Trail width
                 * @param trailColor Trail color
                 */
                trail_renderer(int points, float trailWidth, Color trailColor);
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_EFFECTS_HPP_ */
