/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** net_set_server_last_received_input_sys
*/

#ifndef NET_SET_SERVER_LAST_RECEIVED_INPUT_SYS_HPP_
#define NET_SET_SERVER_LAST_RECEIVED_INPUT_SYS_HPP_

#include "Server.hpp"
#include "Zipper.hpp"
#include "logic_controllable.hpp"

namespace rtype::engine::system {
    /**
     * @brief Set the last received input ID for each client
     *
     * @param server Server object
     * @param ctrlbs Controllable components array
     */
    void set_server_last_received_input(rtype::engine::network::Server &server,
        rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrlbs);
}

#endif /* !NET_SET_SERVER_LAST_RECEIVED_INPUT_SYS_HPP_ */
