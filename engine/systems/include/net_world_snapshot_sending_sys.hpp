/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_world_snapshot_sending_sys
*/

#ifndef NET_WORLD_SNAPSHOT_SENDING_SYS_HPP_
#define NET_WORLD_SNAPSHOT_SENDING_SYS_HPP_

#include "Server.hpp"

namespace rtype::engine::system {
    /**
     * @brief Send world snapshot to clients
     *
     * @param server Server object
     */
    void send_world_snapshot_system(rtype::engine::network::Server &server);
}

#endif /* !NET_WORLD_SNAPSHOT_SENDING_SYS_HPP_ */
