/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_health
*/

#ifndef PHX_HEALTH_HPP_
#define PHX_HEALTH_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief health component
             *
             */
            struct health {
                /**
                 * @brief health points
                 *
                 */
                uint32_t points;
                /**
                 * @brief maximum health points
                 *
                 */
                uint32_t maxPoints;
            };
        }
    }
}

#endif /* !PHX_HEALTH_HPP_ */
