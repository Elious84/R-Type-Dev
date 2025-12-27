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

    // Send client inputs done during the tick.
    rtype::engine::network::Serialization ser;

    for (auto &&tuple : rtype::Zipper(ctrls)) {
        rtype::engine::component::controllable &ctrl = std::get<0>(tuple);
        std::queue<uint16_t> ctrl_cpy = ctrl.inputs;

        while (!ctrl_cpy.empty()) {
            rtype::engine::network::input_packet_t packet;

            packet.input = ctrl_cpy.front();
            std::cout << "DEBUG: input -> " << ctrl_cpy.front() << std::endl;
            ctrl_cpy.pop();
            client.sendServer(ser.serialize<rtype::engine::network::input_packet_t>(packet));
        }
    }
}
