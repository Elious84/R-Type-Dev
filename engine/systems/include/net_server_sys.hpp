/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSys - Server-side network system
*/

#ifndef NET_SERVER_SYS_HPP_
#define NET_SERVER_SYS_HPP_

#include "Registry.hpp"
#include <vector>
#include <cstdint>

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Server network system
             *
             * @details Handles server-side networking operations.
             */

            /**
             * @brief Start server
             *
             * @param registry ECS registry
             * @param port Port to listen on
             * @param max_clients Maximum clients allowed
             */
            void net_server_start(Registry &registry, uint16_t port, uint32_t max_clients);

            /**
             * @brief Update server network system
             *
             * @param registry ECS registry
             * @param delta_time Time since last update
             */
            void net_server_update(Registry &registry, float delta_time);

            /**
             * @brief Send packet to specific client
             *
             * @param registry ECS registry
             * @param client_id Target client ID
             * @param data Packet data
             */
            void net_server_send_to_client(Registry &registry, uint32_t client_id, const std::vector<uint8_t>& data);

            /**
             * @brief Broadcast packet to all clients
             *
             * @param registry ECS registry
             * @param data Packet data
             */
            void net_server_broadcast(Registry &registry, const std::vector<uint8_t>& data);

            /**
             * @brief Disconnect a client
             *
             * @param registry ECS registry
             * @param client_id Client to disconnect
             */
            void net_server_disconnect_client(Registry &registry, uint32_t client_id);

            /**
             * @brief Stop server
             *
             * @param registry ECS registry
             */
            void net_server_stop(Registry &registry);

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !NET_SERVER_SYS_HPP_ */
