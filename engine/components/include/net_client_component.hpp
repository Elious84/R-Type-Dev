/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientComponent - Simple client-side network component
*/

#ifndef NET_CLIENT_COMPONENT_HPP_
#define NET_CLIENT_COMPONENT_HPP_

#include <string>
#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Simple client network component
             *
             * @details Manages basic client connection information.
             */
            struct net_client_component {
                std::string server_ip;      ///< Server IP address
                uint16_t server_port;       ///< Server port
                uint32_t client_id;         ///< Client ID (0 = not connected)
                bool is_connected;          ///< Connection status
                float ping_ms;              ///< Last ping in milliseconds
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !NET_CLIENT_COMPONENT_HPP_ */
