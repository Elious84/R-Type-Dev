/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Transform Components
*/

#ifndef GRAPH_TRANSFORM_HPP_
#define GRAPH_TRANSFORM_HPP_

#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief 2D Transform component with position, rotation, and scale
             */
            struct transform2d {
                Vector2 position{0.0f, 0.0f};  ///< World position (x, y)
                float rotation{0.0f};           ///< Rotation in degrees
                Vector2 scale{1.0f, 1.0f};     ///< Scale factor (x, y)
                Vector2 origin{0.0f, 0.0f};    ///< Transform origin point

                /**
                 * @brief Default constructor
                 */
                transform2d() = default;

                /**
                 * @brief Constructor with position
                 * @param pos Initial position
                 */
                transform2d(Vector2 pos) : position(pos) {}

                /**
                 * @brief Constructor with position and rotation
                 * @param pos Initial position
                 * @param rot Initial rotation in degrees
                 */
                transform2d(Vector2 pos, float rot) : position(pos), rotation(rot) {}

                /**
                 * @brief Full constructor
                 * @param pos Initial position
                 * @param rot Initial rotation in degrees
                 * @param scl Initial scale
                 */
                transform2d(Vector2 pos, float rot, Vector2 scl)
                    : position(pos), rotation(rot), scale(scl) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_TRANSFORM_HPP_ */
