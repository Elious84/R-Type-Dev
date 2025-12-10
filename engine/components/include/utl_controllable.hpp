/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Controllable
*/

#ifndef CONTROLLABLE_HPP_
#define CONTROLLABLE_HPP_

#include <cstdint>
#include "net_data_inputs.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Controllable component
             *
             */
            struct controllable {
                /**
                 * @brief Speed
                 *
                 */
                float speed = 200.0;

                /**
                 * @brief Last input pressed
                 * 
                 */
                rtype::engine::network::Input input = rtype::engine::network::Input::NO_INPUT;
            };
        }
    }
}

#endif /* !CONTROLLABLE_HPP_ */
