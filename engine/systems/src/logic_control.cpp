/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_control
*/

#include "logic_control.hpp"

void rtype::engine::system::control_system(const float &,
    rtype::engine::Registry &,
    containers::hybrid_array<COMPONENT::controllable> &ctrls
)
{
    int key = GetKeyPressed();

    if (key <= 0)
        return;
    for (auto &&[ctrl] : Zipper(ctrls)) {
        ctrl.inputs.push(key);
    }
}
