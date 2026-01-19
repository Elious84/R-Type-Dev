/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** clear_input_queues_sys
*/

#include "clear_input_queues_sys.hpp"

void rtype::engine::system::clear_input_queues(
    const float &,
    rtype::engine::Registry &,
    rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrlbs
)
{
    for (auto &&tuple : rtype::Zipper(ctrlbs)) {
        rtype::engine::component::controllable &ctrl = std::get<0>(tuple);

        ctrl.inputs.clear();
        ctrl.inputs_to_replay.clear();
        while (!ctrl.inputs_to_send.empty()) {
            ctrl.inputs_to_send.pop();
        }
    }
}
