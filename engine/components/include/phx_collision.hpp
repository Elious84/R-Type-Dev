/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** phx_collision
*/

#ifndef PHX_COLISION_HPP_
#define PHX_COLISION_HPP_

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Collision component
             *
             */
            struct collision {
                /**
                 * @brief collision on the + side of the x axis
                 *
                 */
                bool xPlus;
                /**
                 * @brief collision on the - side of the x axis
                 *
                 */
                bool xMinus;
                /**
                 * @brief collision on the + side of the y axis
                 *
                 */
                bool yPlus;
                /**
                 * @brief collision on the - side of the y axis
                 *
                 */
                bool yMinus;
            };
        }
    }
}


#endif /* !PHX_COLISION_HPP_ */
