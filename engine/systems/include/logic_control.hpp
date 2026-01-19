/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_control
*/

#ifndef LOGIC_CONTROL_HPP_
#define LOGIC_CONTROL_HPP_

#include "Zipper.hpp"
#include "logic_controllable.hpp"
#include "Registry.hpp"

#define COMPONENT rtype::engine::component

namespace rtype::engine::system {
    void control_system(const float &deltaTime,
        rtype::engine::Registry &registry,
        rtype::utils::hybrid_array<COMPONENT::controllable> &ctrls
    );
}

#endif /* !LOGIC_CONTROL_HPP_ */
