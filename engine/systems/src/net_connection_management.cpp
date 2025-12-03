/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConnectionManagementSystem implementation
*/

#include "net_connection_management.hpp"
#include <iostream>

namespace rtype {
    namespace engine {
        namespace system {

            void connection_management_system(
                Registry& registry,
                containers::hybrid_array<component::net_connection>& connections,
                containers::hybrid_array<component::net_timestamp>& timestamps,
                float delta_time
            ) {
                (void)registry; // Unused for now
                (void)timestamps; // Unused for now
                for (size_t i = 0; i < connections.size(); i++) {
                    auto& conn_opt = connections[i];

                    if (!conn_opt)
                        continue;

                    auto& conn = *conn_opt;

                    // Update timeout timer
                    if (conn.state == component::connection_state::CONNECTED) {
                        conn.timeout_timer += delta_time;

                        // Check for timeout
                        if (conn.timeout_timer >= conn.timeout_threshold) {
                            std::cerr << "[Connection] Timeout detected for "
                                      << conn.ip_address << ":" << conn.port << std::endl;
                            conn.state = component::connection_state::DISCONNECTED;
                            continue;
                        }

                        // Update heartbeat timer
                        conn.last_heartbeat += delta_time;

                        // Send heartbeat if needed
                        if (conn.last_heartbeat >= conn.heartbeat_interval) {
                            // TODO: Send heartbeat packet via NetworkTransportSystem
                            conn.last_heartbeat = 0.0f;
                        }
                    }
                }
            }

            void heartbeat_system(
                Registry& registry,
                containers::hybrid_array<component::net_connection>& connections,
                float delta_time
            ) {
                (void)registry; // Unused for now
                for (size_t i = 0; i < connections.size(); i++) {
                    auto& conn_opt = connections[i];

                    if (!conn_opt)
                        continue;

                    auto& conn = *conn_opt;

                    // Only send heartbeat for connected connections
                    if (conn.state != component::connection_state::CONNECTED)
                        continue;

                    conn.last_heartbeat += delta_time;

                    if (conn.last_heartbeat >= conn.heartbeat_interval) {
                        // TODO: Create and send heartbeat packet
                        // This will be implemented when NetworkTransportSystem is ready

                        // Reset the timer
                        conn.last_heartbeat = 0.0f;

                        #ifdef DEBUG_HEARTBEAT
                        std::cout << "[Heartbeat] Sent to " << conn.ip_address
                                  << ":" << conn.port << std::endl;
                        #endif
                    }
                }
            }

            void timeout_detection_system(
                Registry& registry,
                containers::hybrid_array<component::net_connection>& connections,
                float delta_time
            ) {
                (void)registry; // Unused for now
                for (size_t i = 0; i < connections.size(); i++) {
                    auto& conn_opt = connections[i];

                    if (!conn_opt)
                        continue;

                    auto& conn = *conn_opt;

                    // Only check timeout for active connections
                    if (conn.state != component::connection_state::CONNECTED &&
                        conn.state != component::connection_state::CONNECTING)
                        continue;

                    conn.timeout_timer += delta_time;

                    if (conn.timeout_timer >= conn.timeout_threshold) {
                        std::cerr << "[Timeout] Connection timed out: "
                                  << conn.ip_address << ":" << conn.port << std::endl;

                        // Disconnect the entity
                        conn.state = component::connection_state::DISCONNECTED;

                        // TODO: Notify game logic of disconnection
                        // Could trigger an event or callback here
                    }
                }
            }

            void connection_state_system(
                Registry& registry,
                containers::hybrid_array<component::net_connection>& connections
            ) {
                std::vector<Entity> to_destroy;

                for (size_t i = 0; i < connections.size(); i++) {
                    auto& conn_opt = connections[i];

                    if (!conn_opt)
                        continue;

                    auto& conn = *conn_opt;

                    // Handle state transitions
                    switch (conn.state) {
                        case component::connection_state::CONNECTING:
                            // TODO: Check if connection handshake is complete
                            // If handshake complete: conn.state = connection_state::CONNECTED
                            break;

                        case component::connection_state::CONNECTED:
                            // Connection is active, nothing to do
                            break;

                        case component::connection_state::DISCONNECTING:
                            // TODO: Send final disconnect message
                            // Then transition to DISCONNECTED
                            conn.state = component::connection_state::DISCONNECTED;
                            break;

                        case component::connection_state::DISCONNECTED:
                            // Mark entity for destruction
                            to_destroy.push_back(registry.entityFromIndex(i));
                            break;
                    }
                }

                // Destroy disconnected entities
                for (Entity entity : to_destroy) {
                    registry.killEntity(entity);
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
