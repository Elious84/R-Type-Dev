/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** logic_controllable
*/

#ifndef LOGIC_CONTROLLABLE_HPP_
#define LOGIC_CONTROLLABLE_HPP_

#include <cstdint>
#include <cstddef>
#include <deque>
#include <queue>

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

#endif /* !LOGIC_CONTROLLABLE_HPP_ */
