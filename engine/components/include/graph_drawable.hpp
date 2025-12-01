/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Drawable
*/

#ifndef DRAWABLE_HPP_
#define DRAWABLE_HPP_

#include "External.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Drawable component
             *
             */
            struct drawable {
                /**
                 * @brief Rectangle dimensions
                 *
                 */
                float width;
                float height;

                /**
                 * @brief Rectangle color
                 *
                 */
                Color color;

                /**
                 * @brief Construct a new drawable object
                 *
                 * @param w Width of the rectangle
                 * @param h Height of the rectangle
                 * @param col The color of the rectangle
                 */
                drawable(float w = 50.0f, float h = 50.0f, Color col = GREEN);
            };
        }
    }
}

#endif /* !DRAWABLE_HPP_ */
