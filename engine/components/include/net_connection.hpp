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

                /**
                 * @brief Check if connection is active
                 *
                 * @return true if connected
                 * @return false otherwise
                 */
                inline bool is_connected() const {
                    return state == connection_state::CONNECTED;
                }

                /**
                 * @brief Check if connection is in progress
                 *
                 * @return true if connecting
                 * @return false otherwise
                 */
                inline bool is_connecting() const {
                    return state == connection_state::CONNECTING;
                }

                /**
                 * @brief Check if disconnected
                 *
                 * @return true if disconnected
                 * @return false otherwise
                 */
                inline bool is_disconnected() const {
                    return state == connection_state::DISCONNECTED;
                }

                /**
                 * @brief Check if timeout occurred
                 *
                 * @return true if timeout_timer exceeds threshold
                 * @return false otherwise
                 */
                inline bool has_timed_out() const {
                    return timeout_timer >= timeout_threshold;
                }

                /**
                 * @brief Check if heartbeat should be sent
                 *
                 * @return true if time to send heartbeat
                 * @return false otherwise
                 */
                inline bool should_send_heartbeat() const {
                    return last_heartbeat >= heartbeat_interval;
                }

                /**
                 * @brief Reset timeout timer (call on packet receive)
                 */
                inline void reset_timeout() {
                    timeout_timer = 0.0f;
                }

                /**
                 * @brief Reset heartbeat timer (call after sending heartbeat)
                 */
                inline void reset_heartbeat() {
                    last_heartbeat = 0.0f;
                }

                /**
                 * @brief Update timers
                 *
                 * @param delta_time Time elapsed since last update in seconds
                 */
                inline void update(float delta_time) {
                    timeout_timer += delta_time;
                    last_heartbeat += delta_time;
                }

                /**
                 * @brief Set connection state
                 *
                 * @param new_state New connection state
                 */
                inline void set_state(connection_state new_state) {
                    state = new_state;
                }

                /**
                 * @brief Disconnect
                 */
                inline void disconnect() {
                    state = connection_state::DISCONNECTED;
                }

                /**
                 * @brief Get connection address as string
                 *
                 * @return "ip:port" string
                 */
                inline std::string get_address() const {
                    return ip_address + ":" + std::to_string(port);
                }
            };
        }
    }
}

#endif /* !NET_CONNECTION_HPP_ */
