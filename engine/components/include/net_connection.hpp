/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Connection - Network connection component
*/

#ifndef NET_CONNECTION_HPP_
#define NET_CONNECTION_HPP_

#include <string>
#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Connection state enumeration
             */
            enum class connection_state {
                DISCONNECTED,   ///< Not connected
                CONNECTING,     ///< Connection in progress
                CONNECTED,      ///< Fully connected
                DISCONNECTING   ///< Disconnection in progress
            };

            /**
             * @brief Connection component
             *
             * @details Manages network connection state, timeouts, and heartbeats.
             *
             * @example
             * // Create connection entity
             * Entity conn = registry.spawn_entity();
             * registry.add_component<net_connection>(conn, {"127.0.0.1", 4242});
             */
            struct net_connection {
                /**
                 * @brief Remote IP address
                 */
                std::string ip_address = "0.0.0.0";

                /**
                 * @brief Remote port
                 */
                uint16_t port = 0;

                /**
                 * @brief Current connection state
                 */
                connection_state state = connection_state::DISCONNECTED;

                /**
                 * @brief Timeout timer in seconds
                 *
                 * @details Incremented each frame. Reset on packet receive.
                 * If exceeds timeout_threshold, connection is dropped.
                 */
                float timeout_timer = 0.0f;

                /**
                 * @brief Timeout threshold in seconds
                 */
                float timeout_threshold = 10.0f;

                /**
                 * @brief Last heartbeat time in seconds
                 *
                 * @details Time since last heartbeat was sent.
                 * Heartbeats keep connection alive.
                 */
                float last_heartbeat = 0.0f;

                /**
                 * @brief Heartbeat interval in seconds
                 */
                float heartbeat_interval = 1.0f;
            };
        }
    }
}

#endif /* !NET_CONNECTION_HPP_ */
