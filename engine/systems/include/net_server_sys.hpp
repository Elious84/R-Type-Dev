/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_server_sys
*/

#ifndef NET_SERVER_SYS_HPP_
#define NET_SERVER_SYS_HPP_

#include "Server.hpp"
#include "sim_position.hpp"
#include "graph_drawable.hpp"
#include "Zipper.hpp"

#define COMPONENT rtype::engine::component

namespace rtype::engine::system {
    void server_system(rtype::engine::Registry &registry,
        rtype::engine::network::Server &server
    );
}

#endif /* !NET_SERVER_SYS_HPP_ */
