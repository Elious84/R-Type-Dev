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
    for (auto &&[ctrl] : Zipper(ctrls)) {
        ctrl.inputs = std::queue<uint16_t>();
        for (uint16_t key = KEY_NULL; key < KEY_KB_MENU; key++) {
            if (IsKeyDown(key)) {
                ctrl.inputs.push(key);
            }
        }
    }
}
