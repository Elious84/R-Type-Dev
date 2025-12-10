/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientSys - Client-side network system implementation
*/

#include "net_client_sys.hpp"

void rtype::engine::system::client_system(rtype::engine::network::Client &client,
    containers::hybrid_array<rtype::engine::component::controllable> &ctrls
) {
    client.run();

    if (client.shouldClose()) {
        return;
    }

    rtype::engine::network::Serialization ser;

    for (auto &&tuple : rtype::Zipper(ctrls)) {
        rtype::engine::component::controllable &ctrl = std::get<0>(tuple);

        if (ctrl.input == rtype::engine::network::Input::NO_INPUT) {
            continue;
        }

        rtype::engine::network::input_packet_t packet;

        packet.input = ctrl.input;
        client.sendServer(ser.serialize_input_packet(packet));
        ctrl.input = rtype::engine::network::Input::NO_INPUT;
    }
}
