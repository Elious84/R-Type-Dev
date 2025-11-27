/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** phx_colision
*/

#ifndef PHX_COLISION_HPP_
#define PHX_COLISION_HPP_

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Colision component
             *
             */
            struct colision {
                /**
                 * @brief colision on the + side of the x axis
                 *
                 */
                bool xPlus;
                /**
                 * @brief colision on the - side of the x axis
                 *
                 */
                bool xMinus;
                /**
                 * @brief colision on the + side of the y axis
                 *
                 */
                bool yPlus;
                /**
                 * @brief colision on the - side of the y axis
                 *
                 */
                bool yMinus;
            };
        }
    }
}


#endif /* !PHX_COLISION_HPP_ */
