/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSys - Server-side network system implementation
*/

#include "net_server_sys.hpp"

void rtype::engine::system::server_system(rtype::engine::Registry &,
    rtype::engine::network::Server &server,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::drawable> &draws
) {
    server.run();
    server.sendUpdateEntities(poss, draws);
}
