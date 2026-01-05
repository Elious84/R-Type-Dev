/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSys - Server-side network system implementation
*/

#include "net_server_sys.hpp"

void rtype::engine::system::server_system(rtype::engine::Registry &,
    rtype::engine::network::Server &server
)
{
    server.run();

    // Only send world updates when game is active (not in lobby)
    if (server.isGameActive()) {
        server.sendWorldUpdate(true);
    }
}
