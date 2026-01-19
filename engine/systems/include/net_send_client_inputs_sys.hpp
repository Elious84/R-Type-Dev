/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_send_client_inputs_sys
*/

#ifndef NET_SEND_CLIENT_INPUTS_SYS_HPP_
#define NET_SEND_CLIENT_INPUTS_SYS_HPP_

#include "Client.hpp"
#include "Zipper.hpp"
#include "logic_controllable.hpp"
#include "net_data_packets.hpp"
#include "Serialization.hpp"

namespace rtype::engine::system {
    /**
     * @brief Send client inputs to the server
     *
     * @param client Client object
     * @param ctrls Controllable components array
     */
    void send_client_inputs_system(rtype::engine::network::Client &client,
        rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrls
    );
}

#endif /* !NET_SEND_CLIENT_INPUTS_SYS_HPP_ */
