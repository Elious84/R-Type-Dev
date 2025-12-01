/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Camera Components
*/

#ifndef GRAPH_CAMERA_HPP_
#define GRAPH_CAMERA_HPP_

#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Camera follow component - makes entity follow a target
             */
            struct camera_target {
                Vector2 offset{0.0f, 0.0f};    ///< Offset from target position
                float smoothing{0.1f};          ///< Camera smoothing factor (0-1)
                bool active{true};              ///< Is camera following active

                /**
                 * @brief Default constructor
                 */
                camera_target() = default;

                /**
                 * @brief Constructor with offset
                 * @param off Camera offset
                 * @param smooth Smoothing factor
                 */
                camera_target(Vector2 off, float smooth = 0.1f)
                    : offset(off), smoothing(smooth) {}
            };

            /**
             * @brief Parallax scrolling component
             */
            struct parallax {
                Vector2 scrollFactor{1.0f, 1.0f}; ///< Scroll speed multiplier
                Vector2 offset{0.0f, 0.0f};       ///< Initial offset

                /**
                 * @brief Default constructor
                 */
                parallax() = default;

                /**
                 * @brief Constructor with scroll factor
                 * @param factor Scroll multiplier (0.5 = half speed, 2.0 = double speed)
                 */
                parallax(Vector2 factor) : scrollFactor(factor) {}

                /**
                 * @brief Constructor with separate X and Y factors
                 * @param factorX X scroll multiplier
                 * @param factorY Y scroll multiplier
                 */
                parallax(float factorX, float factorY)
                    : scrollFactor{factorX, factorY} {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_CAMERA_HPP_ */
