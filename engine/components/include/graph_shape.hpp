/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Shape Components
*/

#ifndef GRAPH_SHAPE_HPP_
#define GRAPH_SHAPE_HPP_

#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Simple shape renderer (rectangle, circle, etc.)
             */
            struct shape_renderer {
                enum class ShapeType {
                    RECTANGLE,
                    CIRCLE,
                    LINE,
                    TRIANGLE
                };

                ShapeType type{ShapeType::RECTANGLE};
                Vector2 size{50.0f, 50.0f};     ///< Size for rectangle or radius for circle
                Color color{WHITE};              ///< Shape color
                bool filled{true};               ///< Filled or outline only
                float thickness{1.0f};           ///< Line thickness for outlines

                /**
                 * @brief Default constructor (white rectangle)
                 */
                shape_renderer() = default;

                /**
                 * @brief Constructor for rectangle
                 * @param w Width
                 * @param h Height
                 * @param col Color
                 */
                shape_renderer(float w, float h, Color col)
                    : type(ShapeType::RECTANGLE), size{w, h}, color(col) {}

                /**
                 * @brief Constructor for circle
                 * @param radius Circle radius
                 * @param col Color
                 */
                static shape_renderer circle(float radius, Color col) {
                    shape_renderer sr;
                    sr.type = ShapeType::CIRCLE;
                    sr.size = {radius, radius};
                    sr.color = col;
                    return sr;
                }
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_SHAPE_HPP_ */
