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
                /**
                 * @brief Client ID
                 */
                uint32_t client_id = 0;

                /**
                 * @brief Client IP address
                 */
                std::string ip_address = "";

                /**
                 * @brief Client port
                 */
                uint16_t port = 0;

                /**
                 * @brief Connection status
                 */
                bool is_connected = false;

                /**
                 * @brief Time since last heartbeat
                 */
                float last_heartbeat = 0.0f;
            };

            /**
             * @brief Simple server network component
             *
             * @details Manages server state and connected clients.
             */
            struct net_server_component {
                /**
                 * @brief Server port
                 */
                uint16_t server_port = 0;

                /**
                 * @brief Server running status
                 */
                bool is_running = false;

                /**
                 * @brief Max clients allowed
                 */
                uint32_t max_clients = 4;

                /**
                 * @brief Next ID to assign
                 */
                uint32_t next_client_id = 1;

                /**
                 * @brief Server tick counter
                 */
                uint64_t server_tick = 0;

                /**
                 * @brief Connected clients
                 */
                std::unordered_map<uint32_t, client_info> clients;

                /**
                 * @brief Active client IDs
                 */
                std::unordered_set<uint32_t> active_clients;
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !NET_SERVER_COMPONENT_HPP_ */
