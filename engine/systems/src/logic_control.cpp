/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_control
*/

#include "logic_control.hpp"

void rtype::engine::system::control_system(const float &,
    rtype::engine::Registry &,
    rtype::utils::hybrid_array<COMPONENT::controllable> &ctrls
)
{
    for (auto &&[ctrl] : Zipper(ctrls)) {
        ctrl.inputs = std::deque<COMPONENT::controllable::input>();
        ctrl.inputs_to_send = std::queue<COMPONENT::controllable::input>();
        for (uint16_t key = KEY_NULL; key < KEY_KB_MENU; key++) {
            if (IsKeyDown(key)) {
                size_t input_id = ctrl.generate_input_id();

                ctrl.inputs.push_back({input_id, key});
                ctrl.inputs_to_send.push({input_id, key});
            }
        }
    }
}
