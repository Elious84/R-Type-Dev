/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_client_sys
*/

#ifndef NET_CLIENT_SYS_HPP_
#define NET_CLIENT_SYS_HPP_

#include "Client.hpp"
#include "Zipper.hpp"
#include "logic_controllable.hpp"
#include "net_data_packets.hpp"
#include "Serialization.hpp"

namespace rtype::engine::system {
    void client_system(rtype::engine::network::Client &client,
        const containers::hybrid_array<rtype::engine::component::controllable> &ctrls
    );
}

#endif /* !NET_CLIENT_SYS_HPP_ */
