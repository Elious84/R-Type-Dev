/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_data_components
*/

#ifndef NET_DATA_COMPONENTS_HPP_
#define NET_DATA_COMPONENTS_HPP_

#include <cstdint>

namespace rtype::engine::network {
    /**
     * @brief Network components enum
     *
     */
    enum Component : uint8_t {
        NULL_COMPONENT,
        POSITION,
        PROPOSED_POSITION,
        VELOCITY,
        DRAWABLE,
        CONTROLLABLE,
        SCRIPT,
        RECTANGULAR_HITBOX,
        LAYER,
        MASK,
        COLLISION,
        ELAPSED_TIME,
        TRANSFORM2D,
        SPRITE,
        SCROLLING_BACKGROUND,
        NAME,
        GROUP,
        SCORE_INT
    };
}

#endif /* !NET_DATA_COMPONENTS_HPP_ */
