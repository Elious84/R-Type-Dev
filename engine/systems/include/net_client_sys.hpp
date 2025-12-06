/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientSys - Client-side network system
*/

#ifndef NET_CLIENT_SYS_HPP_
#define NET_CLIENT_SYS_HPP_

#include "Registry.hpp"
#include <vector>
#include <cstdint>

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Client network system
             *
             * @details Handles client-side networking operations.
             */

            /**
             * @brief Initialize client networking
             *
             * @param registry ECS registry
             * @param server_ip Server IP address
             * @param server_port Server port
             */
            void net_client_init(Registry &registry, const std::string& server_ip, uint16_t server_port);

            /**
             * @brief Update client network system
             *
             * @param registry ECS registry
             * @param delta_time Time since last update
             */
            void net_client_update(Registry &registry, float delta_time);

            /**
             * @brief Send packet to server
             *
             * @param registry ECS registry
             * @param data Packet data
             */
            void net_client_send(Registry &registry, const std::vector<uint8_t>& data);

            /**
             * @brief Disconnect from server
             *
             * @param registry ECS registry
             */
            void net_client_disconnect(Registry &registry);

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !NET_CLIENT_SYS_HPP_ */
