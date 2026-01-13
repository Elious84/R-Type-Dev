/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientSys - Client-side network system implementation
*/

#include "net_client_sys.hpp"

void rtype::engine::system::client_system(rtype::engine::network::Client &client,
    const containers::hybrid_array<rtype::engine::component::controllable> &ctrls
) {
    client.run();

    if (client.shouldClose()) {
        return;
    }

    // Send client inputs done during the tick.
    rtype::engine::network::Serialization ser;

    for (auto &&tuple : rtype::Zipper(ctrls)) {
        rtype::engine::component::controllable ctrl = std::get<0>(tuple);

        while (!ctrl.inputs.empty()) {
            rtype::engine::network::input_packet_t packet;

            packet.input = ctrl.inputs.front();
            // Generate input_id for reconciliation (increment from last received ID)
            size_t &lastInputID = client.getLastinputID();
            lastInputID++;
            packet.input_id = lastInputID;
            ctrl.inputs.pop();
            client.sendServer(ser.serialize<rtype::engine::network::input_packet_t>(packet));
        }
    }
}
