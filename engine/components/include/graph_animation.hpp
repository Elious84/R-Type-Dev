/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Components
*/

#ifndef GRAPH_ANIMATION_HPP_
#define GRAPH_ANIMATION_HPP_

#include <raylib.h>
#include <string>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Animated sprite component (pure data)
             * Animation logic is handled by the animation_system
             */
            struct animated_sprite {
                Texture2D texture;              ///< Sprite sheet texture
                Rectangle frameSize{0, 0, 0, 0}; ///< Size of a single frame
                int frameCount{1};              ///< Total number of frames
                int currentFrameIndex{0};       ///< Current frame index
                int framesPerRow{0};            ///< Frames per row in sprite sheet
                float frameTime{0.1f};          ///< Time per frame in seconds
                float timer{0.0f};              ///< Internal timer
                bool loop{true};                ///< Whether animation loops
                bool playing{true};             ///< Is animation playing
                Color tint{WHITE};              ///< Color tint
                bool loaded{false};             ///< Whether texture is loaded

                /**
                 * @brief Default constructor
                 */
                animated_sprite() = default;

                /**
                 * @brief Constructor for horizontal sprite sheet
                 * @param texturePath Path to sprite sheet
                 * @param frameW Width of each frame
                 * @param frameH Height of each frame
                 * @param numFrames Total number of frames
                 * @param fps Frames per second
                 */
                animated_sprite(const std::string& texturePath,
                               int frameW, int frameH,
                               int numFrames, float fps = 10.0f);

                /**
                 * @brief Destructor
                 */
                ~animated_sprite();

                // Prevent copying
                animated_sprite(const animated_sprite&) = delete;
                animated_sprite& operator=(const animated_sprite&) = delete;

                // Allow moving
                animated_sprite(animated_sprite&& other) noexcept;
                animated_sprite& operator=(animated_sprite&& other) noexcept;
            };

            /**
             * @brief Rotation speed component for auto-rotation
             */
            struct rotation_speed {
                float degreesPerSecond{90.0f};  ///< Rotation speed in degrees/second

                /**
                 * @brief Default constructor
                 */
                rotation_speed() = default;

                /**
                 * @brief Constructor with speed
                 * @param speed Rotation speed in degrees per second
                 */
                rotation_speed(float speed) : degreesPerSecond(speed) {}
            };

            /**
             * @brief Bobbing/floating motion component
             */
            struct bobbing {
                float amplitude{10.0f};         ///< Bobbing amplitude
                float frequency{2.0f};          ///< Bobbing frequency (Hz)
                float timer{0.0f};              ///< Internal timer
                Vector2 originalPosition{0.0f, 0.0f}; ///< Starting position
                bool initialized{false};        ///< Has original position been set

                /**
                 * @brief Default constructor
                 */
                bobbing() = default;

                /**
                 * @brief Constructor with parameters
                 * @param amp Amplitude
                 * @param freq Frequency
                 */
                bobbing(float amp, float freq);
            };

            /**
             * @brief Scrolling background component for auto-scrolling
             */
            struct scrolling_background {
                Vector2 scrollSpeed{-50.0f, 0.0f}; ///< Scroll velocity
                Vector2 currentOffset{0.0f, 0.0f}; ///< Current scroll offset
                bool autoScroll{true};          ///< Auto-scroll enabled

                /**
                 * @brief Default constructor
                 */
                scrolling_background() = default;

                /**
                 * @brief Constructor with scroll speed
                 * @param speed Scroll velocity
                 */
                scrolling_background(Vector2 speed);
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_ANIMATION_HPP_ */
