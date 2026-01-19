/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** net_world_snapshot_sending_sys
*/

#include "net_world_snapshot_sending_sys.hpp"

void rtype::engine::system::send_world_snapshot_system(rtype::engine::network::Server &server)
{
    server.sendDestroyedEntities();
    server.sendWorldUpdate(true);
    server.sendLastInputIDReceived();
}
