/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_server_running_sys
*/

#ifndef NET_SERVER_RUNNING_SYS_HPP_
#define NET_SERVER_RUNNING_SYS_HPP_

#include "Server.hpp"

namespace rtype::engine::system {
    /**
     * @brief Run the server
     *
     * @param server Server object
     */
    void run_server_system(rtype::engine::network::Server &server);
}

#endif /* !NET_SERVER_RUNNING_SYS_HPP_ */
