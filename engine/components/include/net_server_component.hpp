/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerComponent - Simple server-side network component
*/

#ifndef NET_SERVER_COMPONENT_HPP_
#define NET_SERVER_COMPONENT_HPP_

#include <string>
#include <cstdint>
#include <unordered_map>
#include <unordered_set>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Client info for server
             */
            struct client_info {
                uint32_t client_id;         ///< Client ID
                std::string ip_address;     ///< Client IP
                uint16_t port;              ///< Client port
                bool is_connected;          ///< Connection status
                float last_heartbeat;       ///< Time since last heartbeat
            };

            /**
             * @brief Simple server network component
             *
             * @details Manages server state and connected clients.
             */
            struct net_server_component {
                uint16_t server_port;                                       ///< Server port
                bool is_running;                                            ///< Server running status
                uint32_t max_clients;                                       ///< Max clients allowed
                uint32_t next_client_id;                                    ///< Next ID to assign
                uint64_t server_tick;                                       ///< Server tick counter
                std::unordered_map<uint32_t, client_info> clients;          ///< Connected clients
                std::unordered_set<uint32_t> active_clients;                ///< Active client IDs
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !NET_SERVER_COMPONENT_HPP_ */
