/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_rectangularHitbox
*/

#ifndef PHX_RECTANGULARHITBOX_HPP_
#define PHX_RECTANGULARHITBOX_HPP_

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief rectangular_hitbox component
             *
             */
            struct rectangular_hitbox {
                /**
                 * @brief hitbox height
                 *
                 */
                unsigned int height;
                /**
                 * @brief hitbox width
                 *
                 */
                unsigned int width;
            };
        }
    }
}

#endif /* !PHX_RECTANGULARHITBOX_HPP_ */
