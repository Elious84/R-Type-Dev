/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_client_running_sys
*/

#ifndef NET_CLIENT_RUNNING_SYS_HPP_
#define NET_CLIENT_RUNNING_SYS_HPP_

#include "Client.hpp"
#include "Zipper.hpp"
#include "logic_controllable.hpp"
#include "net_data_packets.hpp"
#include "Serialization.hpp"

namespace rtype::engine::system {
    /**
     * @brief Run the client
     *
     * @param client Client object
     */
    void run_client_system(rtype::engine::network::Client &client);
}

#endif /* !NET_CLIENT_RUNNING_SYS_HPP_ */
