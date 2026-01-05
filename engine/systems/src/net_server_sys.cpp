/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSys - Server-side network system implementation
*/

#include "net_server_sys.hpp"

void rtype::engine::system::server_system(rtype::engine::network::Server &server,
    containers::hybrid_array<COMPONENT::controllable> &ctrlbs) {
    // Clear controls among controllable entities.
    for (auto &&[ctrl] : rtype::Zipper(ctrlbs)) {
        ctrl.inputs = std::queue<uint16_t>();
    }
    server.run();
    server.sendWorldUpdate(true);
}
