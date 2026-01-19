/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** net_delete_old_client_inputs_sys
*/

#include "net_delete_old_client_inputs_sys.hpp"

void rtype::engine::system::delete_old_client_inputs_system(rtype::engine::network::Client &client,
        rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrlbs)
{
    size_t &input_id = client.getLastinputID();

    // The server has not sent any input ID yet.
    if (input_id == 0) {
        return;
    }
    // Iterate through controllable components to update their input queues.
    for (auto &&tuple : rtype::Zipper(ctrlbs)) {
        rtype::engine::component::controllable &ctrl = std::get<0>(tuple);

        // Delete expired inputs from the replay queue.
        while (!ctrl.inputs_to_replay.empty()) {
            rtype::engine::component::controllable::input input = ctrl.inputs_to_replay.front();

            if (input.input_id > input_id) {
                break;
            }
            ctrl.inputs_to_replay.pop_front();
        }
        // Re-add remaining inputs to the main input queue for replay.
        while (!ctrl.inputs_to_replay.empty()) {
            rtype::engine::component::controllable::input input = ctrl.inputs_to_replay.back();

            ctrl.inputs.push_front(input);
            ctrl.inputs_to_replay.pop_back();
        }
    }
    input_id = 0;
}
