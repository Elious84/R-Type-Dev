/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** net_delete_old_client_inputs_sys
*/

#ifndef NET_DELETE_OLD_CLIENT_INPUTS_SYS_HPP_
#define NET_DELETE_OLD_CLIENT_INPUTS_SYS_HPP_

#include "Client.hpp"
#include "Zipper.hpp"
#include "logic_controllable.hpp"

namespace rtype::engine::system {
    /**
     * @brief Delete computed inputs by the server
     *
     * @param client Client object
     * @param ctrls Controllable components array
     */
    void delete_old_client_inputs_system(rtype::engine::network::Client &client,
        rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrls);
}

#endif /* !NET_DELETE_OLD_CLIENT_INPUTS_SYS_HPP_ */
