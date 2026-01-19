/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** net_set_server_last_received_input_sys
*/

#include "net_set_server_last_received_input_sys.hpp"

void rtype::engine::system::set_server_last_received_input(rtype::engine::network::Server &server,
    rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrlbs)
{
    // Get last received input ID and clear controls among controllable entities.
    const std::unordered_map<uint64_t, size_t> &client_to_entity_map = server.getClientToEntityMap();

    for (auto &&[entity_id, ctrl] : rtype::IndexedZipper(ctrlbs)) {
        if (ctrl.inputs.empty()) {
            continue;
        }
        // Set last received input ID for each client.
        for (auto &it : client_to_entity_map) {
            if (it.second == entity_id) {
                std::optional<std::reference_wrapper<rtype::engine::network::client_info>> client
                    = server.getClient(it.first);

                if (!client) {
                    continue;
                }
                client->get().last_input_id = ctrl.inputs.back().input_id;
            }
        }
    }
}
