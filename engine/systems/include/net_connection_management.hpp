/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConnectionManagementSystem - Network connection management
*/

#ifndef NET_CONNECTION_MANAGEMENT_HPP_
#define NET_CONNECTION_MANAGEMENT_HPP_

#include "Registry.hpp"
#include "net_connection.hpp"
// #include "net_latency.hpp"
#include "net_timestamp.hpp"

// namespace rtype {
//     namespace engine {
//         namespace system {
//             /**
//              * @brief Connection Management System
//              *
//              * @details Manages network connections lifecycle:
//              * - Establishes and closes connections
//              * - Handles connection timeouts
//              * - Sends/receives heartbeat messages
//              * - Detects disconnections
//              *
//              * This system should be called every frame to update connection states.
//              *
//              * @param registry Reference to the ECS registry
//              * @param connections Sparse array of connection components
//              * @param latencies Sparse array of latency components
//              * @param timestamps Sparse array of timestamp components
//              * @param delta_time Time elapsed since last update in seconds
//              */
//             void connection_management_system(
//                 rtype::engine::Registry& registry,
//                 rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
//                 rtype::engine::sparse_array<rtype::engine::component::net_latency>& latencies,
//                 rtype::engine::sparse_array<rtype::engine::component::net_timestamp>& timestamps,
//                 float delta_time
//             );

//             /**
//              * @brief Heartbeat System
//              *
//              * @details Sends periodic heartbeat messages to keep connections alive.
//              * Checks if heartbeat interval has elapsed and sends heartbeat packets.
//              *
//              * @param registry Reference to the ECS registry
//              * @param connections Sparse array of connection components
//              * @param delta_time Time elapsed since last update in seconds
//              */
//             void heartbeat_system(
//                 rtype::engine::Registry& registry,
//                 rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
//                 float delta_time
//             );

//             /**
//              * @brief Timeout Detection System
//              *
//              * @details Detects and handles connection timeouts.
//              * Disconnects entities that haven't communicated within timeout threshold.
//              *
//              * @param registry Reference to the ECS registry
//              * @param connections Sparse array of connection components
//              * @param delta_time Time elapsed since last update in seconds
//              */
//             void timeout_detection_system(
//                 rtype::engine::Registry& registry,
//                 rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
//                 float delta_time
//             );

//             /**
//              * @brief Connection State Transition System
//              *
//              * @details Manages connection state transitions (CONNECTING -> CONNECTED, etc.)
//              * and cleanup of disconnected entities.
//              *
//              * @param registry Reference to the ECS registry
//              * @param connections Sparse array of connection components
//              */
//             void connection_state_system(
//                 rtype::engine::Registry& registry,
//                 rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections
//             );
//         }
//     }
// }

#endif /* !NET_CONNECTION_MANAGEMENT_HPP_ */
