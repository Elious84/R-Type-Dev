/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_health
*/

#ifndef PHX_DECAY_HPP_
#define PHX_DECAY_HPP_

#include <cstdint>
#include <stdfloat>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief decay component
             *
             */
            struct decay {
                /**
                 * @brief decay rate per second (in hp)
                 *
                 */
                uint32_t rate;
                /**
                 * @brief time since decay was last applyed (in sec)
                 *
                 */
                float clock = 0;
            };
        }
    }
}

#endif /* !PHX_DECAY_HPP_ */
