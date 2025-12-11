/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Controllable
*/

#ifndef CONTROLLABLE_HPP_
#define CONTROLLABLE_HPP_

#include <queue>
#include <cstdint>

namespace rtype::engine::component {
    /**
     * @brief Controllable component
     *
     */
    struct controllable {
        /**
         * @brief Inputs
         *
         */
        std::queue<uint16_t> inputs = std::queue<uint16_t>();
    };
}

#endif /* !CONTROLLABLE_HPP_ */
