/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Visual Effects Components
*/

#ifndef GRAPH_EFFECTS_HPP_
#define GRAPH_EFFECTS_HPP_

#include <raylib.h>
#include <vector>
#include <deque>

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
             * @brief Individual particle data
             */
            struct particle {
                Vector2 position{0.0f, 0.0f};   ///< Current position
                Vector2 velocity{0.0f, 0.0f};   ///< Current velocity
                float lifetime{1.0f};           ///< Total lifetime
                float age{0.0f};                ///< Current age
                Color startColor{WHITE};        ///< Starting color
                Color endColor{BLANK};          ///< Ending color
                float startSize{5.0f};          ///< Starting size
                float endSize{0.0f};            ///< Ending size
                bool active{true};              ///< Is particle alive

                /**
                 * @brief Default constructor
                 */
                particle() = default;
            };

            /**
             * @brief Particle shape types
             */
            enum class ParticleShape {
                CIRCLE,      ///< Round particles (prettiest, slower)
                RECTANGLE,   ///< Square particles (faster)
                PIXEL,       ///< Single pixel dots (fastest)
                RING,        ///< Hollow circles (unique)
                TRIANGLE     ///< Triangular particles (directional)
            };

            /**
             * @brief Particle emitter component
             */
            struct particle_emitter {
                std::vector<particle> particles; ///< Active particles
                Vector2 velocity{0.0f, 0.0f};   ///< Base velocity for particles
                Vector2 velocityVariation{10.0f, 10.0f}; ///< Velocity randomness
                Vector2 gravity{0.0f, 100.0f};  ///< Gravity applied to particles
                float lifetime{1.0f};           ///< Particle lifetime in seconds
                float lifetimeVariation{0.2f};  ///< Lifetime randomness
                float emissionRate{10.0f};      ///< Particles per second
                float emissionTimer{0.0f};      ///< Internal emission timer
                int maxParticles{100};          ///< Maximum particle count
                Color startColor{WHITE};        ///< Starting particle color
                Color endColor{BLANK};          ///< Ending particle color
                float startSize{5.0f};          ///< Starting particle size
                float endSize{0.0f};            ///< Ending particle size
                ParticleShape shape{ParticleShape::CIRCLE}; ///< Particle shape
                bool active{true};              ///< Is emitter active
                bool oneShot{false};            ///< Emit once then stop
                bool burst{false};              ///< Emit all at once
                float aliveTime{0.0f};          ///< Time since emitter was created (for cleanup)

                /**
                 * @brief Default constructor
                 */
                particle_emitter() = default;

                /**
                 * @brief Trigger a burst emission
                 */
                void triggerBurst();
            };

            /**
             * @brief Trail point data
             */
            struct trail_point {
                Vector2 position;
                float age;
            };

            /**
             * @brief Trail renderer component for motion trails
             */
            struct trail_renderer {
                std::deque<trail_point> points; ///< Trail points
                int maxPoints{20};              ///< Maximum trail points
                float pointLifetime{0.5f};      ///< Lifetime of each point
                float width{5.0f};              ///< Trail width
                Color color{WHITE};             ///< Trail color
                bool active{true};              ///< Is trail active
                float minDistance{5.0f};        ///< Minimum distance between points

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

            /**
             * @brief Blinking/flashing component for visibility toggle
             */
            struct blink {
                float interval{0.5f};           ///< Time between blinks
                float timer{0.0f};              ///< Internal timer
                bool isVisible{true};           ///< Current visibility state
                bool active{true};              ///< Is blinking active
                int blinkCount{-1};             ///< Number of blinks (-1 = infinite)
                int currentBlinks{0};           ///< Current blink count

                /**
                 * @brief Default constructor
                 */
                blink() = default;

                /**
                 * @brief Constructor with interval
                 * @param blinkInterval Time between blinks
                 * @param count Number of blinks (-1 for infinite)
                 */
                blink(float blinkInterval, int count = -1);
            };

            /**
             * @brief Pulsing scale effect
             */
            struct pulse {
                float minScale{0.8f};           ///< Minimum scale
                float maxScale{1.2f};           ///< Maximum scale
                float speed{2.0f};              ///< Pulse speed
                float timer{0.0f};              ///< Internal timer
                Vector2 originalScale{1.0f, 1.0f}; ///< Original scale
                bool initialized{false};        ///< Has original scale been set

                /**
                 * @brief Default constructor
                 */
                pulse() = default;

                /**
                 * @brief Constructor with parameters
                 * @param min Minimum scale
                 * @param max Maximum scale
                 * @param spd Pulse speed
                 */
                pulse(float min, float max, float spd);
            };

            /**
             * @brief Color cycling effect
             */
            struct color_cycle {
                std::vector<Color> colors;      ///< Colors to cycle through
                float speed{1.0f};              ///< Cycle speed
                float timer{0.0f};              ///< Internal timer
                int currentIndex{0};            ///< Current color index
                bool active{true};              ///< Is cycling active

                /**
                 * @brief Default constructor
                 */
                color_cycle() = default;

                /**
                 * @brief Constructor with colors
                 * @param colorList Colors to cycle
                 * @param cycleSpeed Cycle speed
                 */
                color_cycle(std::vector<Color> colorList, float cycleSpeed);
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_EFFECTS_HPP_ */
