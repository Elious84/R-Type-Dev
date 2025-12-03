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
                /**
                 * @brief Server IP address
                 */
                std::string server_ip = "";

                /**
                 * @brief Server port
                 */
                uint16_t server_port = 0;

                /**
                 * @brief Client ID (0 = not connected)
                 */
                uint32_t client_id = 0;

                /**
                 * @brief Connection status
                 */
                bool is_connected = false;

                /**
                 * @brief Last ping in milliseconds
                 */
                float ping_ms = 0.0f;
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !NET_CLIENT_COMPONENT_HPP_ */
