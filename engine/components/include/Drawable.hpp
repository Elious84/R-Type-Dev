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
                 * @brief Rectangle to show
                 * 
                 */
                sf::RectangleShape shape;

                /**
                 * @brief Construct a new drawable object
                 * 
                 * @param size Initial dimensions of the rectangle
                 * @param color The color of the rectangle
                 */
                drawable(sf::Vector2f size = sf::Vector2f(50.0, 50.0), sf::Color color = sf::Color::White);
            };
        }
    }
}

#endif /* !DRAWABLE_HPP_ */
