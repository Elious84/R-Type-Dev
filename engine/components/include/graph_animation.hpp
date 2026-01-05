/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Components
**
** ECS ARCHITECTURE NOTES:
** =======================
** Animation components are now pure data using ResourceManager handles.
** The animated_sprite stores animation metadata (frame info, timing)
** while the actual texture is managed centrally.
*/

#ifndef GRAPH_ANIMATION_HPP_
#define GRAPH_ANIMATION_HPP_

#include <raylib.h>
#include "ResourceHandles.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Animated sprite component (pure data)
             *
             * Animation logic is handled by the animation_system.
             * Texture is stored in ResourceManager and referenced by handle.
             *
             * This is a great example of ECS data design:
             * - All animation STATE is here (current frame, timer)
             * - All animation LOGIC is in the system
             * - The RESOURCE (texture) is managed separately
             */
            struct animated_sprite {
                resource::TextureHandle textureHandle{};  ///< Handle to sprite sheet texture
                Rectangle frameSize{0, 0, 0, 0};          ///< Size of a single frame
                int frameCount{1};                        ///< Total number of frames
                int currentFrameIndex{0};                 ///< Current frame index
                int framesPerRow{0};                      ///< Frames per row in sprite sheet
                float frameTime{0.1f};                    ///< Time per frame in seconds
                float timer{0.0f};                        ///< Internal timer
                bool loop{true};                          ///< Whether animation loops
                bool playing{true};                       ///< Is animation playing
                Color tint{WHITE};                        ///< Color tint

                /**
                 * @brief Default constructor
                 */
                animated_sprite() = default;

                /**
                 * @brief Constructor with all animation parameters
                 * @param handle Handle from ResourceManager::loadTexture
                 * @param frameW Width of each frame
                 * @param frameH Height of each frame
                 * @param numFrames Total number of frames
                 * @param perRow Frames per row in sprite sheet
                 * @param fps Frames per second
                 */
                animated_sprite(resource::TextureHandle handle,
                               int frameW, int frameH,
                               int numFrames, int perRow, float fps = 10.0f)
                    : textureHandle(handle)
                    , frameSize{0, 0, static_cast<float>(frameW), static_cast<float>(frameH)}
                    , frameCount(numFrames)
                    , framesPerRow(perRow)
                    , frameTime(1.0f / fps) {}

                /**
                 * @brief Check if this animation has a valid texture
                 */
                [[nodiscard]] bool isValid() const noexcept {
                    return textureHandle.isValid();
                }

                // Default copy/move are fine - pure data!
                animated_sprite(const animated_sprite&) = default;
                animated_sprite& operator=(const animated_sprite&) = default;
                animated_sprite(animated_sprite&&) = default;
                animated_sprite& operator=(animated_sprite&&) = default;
                ~animated_sprite() = default;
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
                explicit rotation_speed(float speed) : degreesPerSecond(speed) {}
            };

            /**
             * @brief Bobbing/floating motion component
             */
            struct bobbing {
                float amplitude{10.0f};               ///< Bobbing amplitude
                float frequency{2.0f};                ///< Bobbing frequency (Hz)
                float timer{0.0f};                    ///< Internal timer
                Vector2 originalPosition{0.0f, 0.0f}; ///< Starting position
                bool initialized{false};              ///< Has original position been set

                /**
                 * @brief Default constructor
                 */
                bobbing() = default;

                /**
                 * @brief Constructor with parameters
                 * @param amp Amplitude
                 * @param freq Frequency
                 */
                bobbing(float amp, float freq)
                    : amplitude(amp), frequency(freq) {}
            };

            /**
             * @brief Scrolling background component for auto-scrolling
             */
            struct scrolling_background {
                Vector2 scrollSpeed{-50.0f, 0.0f};    ///< Scroll velocity
                Vector2 currentOffset{0.0f, 0.0f};    ///< Current scroll offset
                bool autoScroll{true};                ///< Auto-scroll enabled

                /**
                 * @brief Default constructor
                 */
                scrolling_background() = default;

                /**
                 * @brief Constructor with scroll speed
                 * @param speed Scroll velocity
                 */
                explicit scrolling_background(Vector2 speed)
                    : scrollSpeed(speed) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_ANIMATION_HPP_ */
