/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_health
*/

#ifndef PHX_REGEN_HPP_
#define PHX_REGEN_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief regen component
             *
             */
            struct regen {
                /**
                 * @brief decay rate per second (in hp)
                 *
                 */
                uint32_t rate;
                /**
                 * @brief time since regen was last applyed (in sec)
                 *
                 */
                float clock = 0;
            };
        }
    }
}

#endif /* !PHX_REGEN_HPP_ */
