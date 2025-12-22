/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_data_inputs
*/

#ifndef NET_DATA_INPUTS_HPP_
#define NET_DATA_INPUTS_HPP_

#include <cstdint>

namespace rtype::engine::network {
    /**
     * @brief Network input enum
     * 
     */
    enum Input : uint8_t {
        NO_INPUT,
        UP,
        DOWN,
        LEFT,
        RIGHT,
        ATTACK,
        SPECIAL
    };
}

#endif /* !NET_DATA_INPUTS_HPP_ */
