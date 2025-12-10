/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Inputs
*/

#include "utl_inputs.hpp"

void rtype::engine::system::control_system_simple(const float &,
    rtype::engine::Registry&,
    containers::hybrid_array<rtype::engine::component::velocity> &vels,
    containers::hybrid_array<rtype::engine::component::controllable> &ctrls)
{
    for (auto &&[vel, ctrl] : rtype::Zipper(vels, ctrls)) {
        // Reset velocity
        vel.x = 0;
        vel.y = 0;

        // Apply input (no collision checking)
        if (IsKeyDown(KEY_UP))
            vel.y = -ctrl.speed;
        if (IsKeyDown(KEY_DOWN))
            vel.y = ctrl.speed;
        if (IsKeyDown(KEY_LEFT))
            vel.x = -ctrl.speed;
        if (IsKeyDown(KEY_RIGHT))
            vel.x = ctrl.speed;
    }
}

void rtype::engine::system::control_system(const float &,
    rtype::engine::Registry&,
    containers::hybrid_array<rtype::engine::component::velocity> &vels,
    containers::hybrid_array<rtype::engine::component::controllable> &ctrls,
    containers::hybrid_array<COMPONENT::collision> &cols)
{
    for (auto &&tuple : rtype::Zipper(vels, ctrls, cols)) {
        COMPONENT::velocity &vel = std::get<0>(tuple);
        COMPONENT::controllable &ctrl = std::get<1>(tuple);
        COMPONENT::collision &col = std::get<2>(tuple);

        // Reset velocity
        vel.x = 0;
        vel.y = 0;

        // Apply input
        if (IsKeyDown(KEY_UP) && !col.yMinus) {
            vel.y = -ctrl.speed;
            ctrl.input = rtype::engine::network::Input::UP;
        }
        if (IsKeyDown(KEY_DOWN) && !col.yPlus) {
            vel.y = ctrl.speed;
            ctrl.input = rtype::engine::network::Input::DOWN;
        }
        if (IsKeyDown(KEY_LEFT) && !col.xMinus) {
            vel.x = -ctrl.speed;
            ctrl.input = rtype::engine::network::Input::LEFT;
        }
        if (IsKeyDown(KEY_RIGHT) && !col.xPlus) {
            vel.x = ctrl.speed;
            ctrl.input = rtype::engine::network::Input::RIGHT;
        }
    }
}