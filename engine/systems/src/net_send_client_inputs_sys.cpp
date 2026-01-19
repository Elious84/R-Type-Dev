/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_send_client_inputs_sys
*/

#include "net_send_client_inputs_sys.hpp"

void rtype::engine::system::send_client_inputs_system(rtype::engine::network::Client &client,
    rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrls
) {
    // Send client inputs done during the tick.
    rtype::engine::network::Serialization ser;

    for (auto &&tuple : rtype::Zipper(ctrls)) {
        rtype::engine::component::controllable &ctrl = std::get<0>(tuple);

        while (!ctrl.inputs_to_send.empty()) {
            rtype::engine::network::input_packet_t packet;
            rtype::engine::component::controllable::input input = ctrl.inputs_to_send.front();

            packet.input = input.input;
            packet.input_id = input.input_id;
            ctrl.inputs_to_replay.push_back(input);
            ctrl.inputs_to_send.pop();
            client.sendServer(ser.serialize<rtype::engine::network::input_packet_t>(packet));
        }
    }
}
