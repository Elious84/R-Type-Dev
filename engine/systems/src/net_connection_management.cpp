// /*
// ** EPITECH PROJECT, 2025
// ** R-Type
// ** File description:
// ** ConnectionManagementSystem implementation
// */

// #include "net_connection_management.hpp"
// #include <iostream>

// namespace rtype {
//     namespace engine {
//         namespace system {

//             void connection_management_system(
//                 Registry& registry,
//                 sparse_array<component::net_connection>& connections,
//                 sparse_array<component::net_latency>& latencies,
//                 sparse_array<component::net_timestamp>& timestamps,
//                 float delta_time
//             ) {
//                 for (size_t i = 0; i < connections.size(); i++) {
//                     auto& conn_opt = connections[i];

//                     if (!conn_opt)
//                         continue;

//                     auto& conn = *conn_opt;

//                     // Update connection timers
//                     conn.update(delta_time);

//                     // Check for timeout
//                     if (conn.is_connected() && conn.has_timed_out()) {
//                         std::cerr << "[Connection] Timeout detected for "
//                                   << conn.get_address() << std::endl;
//                         conn.disconnect();
//                         continue;
//                     }

//                     // Send heartbeat if needed
//                     if (conn.is_connected() && conn.should_send_heartbeat()) {
//                         // TODO: Send heartbeat packet via NetworkTransportSystem
//                         conn.reset_heartbeat();
//                     }

//                     // Update timestamp if available
//                     if (i < timestamps.size() && timestamps[i]) {
//                         // Timestamp updated on packet receive
//                     }
//                 }
//             }

//             void heartbeat_system(
//                 Registry& registry,
//                 sparse_array<component::net_connection>& connections,
//                 float delta_time
//             ) {
//                 for (size_t i = 0; i < connections.size(); i++) {
//                     auto& conn_opt = connections[i];

//                     if (!conn_opt)
//                         continue;

//                     auto& conn = *conn_opt;

//                     // Only send heartbeat for connected connections
//                     if (!conn.is_connected())
//                         continue;

//                     if (conn.should_send_heartbeat()) {
//                         // TODO: Create and send heartbeat packet
//                         // This will be implemented when NetworkTransportSystem is ready

//                         // For now, just reset the timer
//                         conn.reset_heartbeat();

//                         #ifdef DEBUG_HEARTBEAT
//                         std::cout << "[Heartbeat] Sent to " << conn.get_address() << std::endl;
//                         #endif
//                     }
//                 }
//             }

//             void timeout_detection_system(
//                 Registry& registry,
//                 sparse_array<component::net_connection>& connections,
//                 float delta_time
//             ) {
//                 for (size_t i = 0; i < connections.size(); i++) {
//                     auto& conn_opt = connections[i];

//                     if (!conn_opt)
//                         continue;

//                     auto& conn = *conn_opt;

//                     // Only check timeout for active connections
//                     if (!conn.is_connected() && !conn.is_connecting())
//                         continue;

//                     if (conn.has_timed_out()) {
//                         std::cerr << "[Timeout] Connection timed out: "
//                                   << conn.get_address() << std::endl;

//                         // Disconnect the entity
//                         conn.disconnect();

//                         // TODO: Notify game logic of disconnection
//                         // Could trigger an event or callback here
//                     }
//                 }
//             }

//             void connection_state_system(
//                 Registry& registry,
//                 sparse_array<component::net_connection>& connections
//             ) {
//                 std::vector<Entity> to_destroy;

//                 for (size_t i = 0; i < connections.size(); i++) {
//                     auto& conn_opt = connections[i];

//                     if (!conn_opt)
//                         continue;

//                     auto& conn = *conn_opt;

//                     // Handle state transitions
//                     switch (conn.state) {
//                         case component::connection_state::CONNECTING:
//                             // TODO: Check if connection handshake is complete
//                             // If handshake complete: conn.set_state(connection_state::CONNECTED)
//                             break;

//                         case component::connection_state::CONNECTED:
//                             // Connection is active, nothing to do
//                             break;

//                         case component::connection_state::DISCONNECTING:
//                             // TODO: Send final disconnect message
//                             // Then transition to DISCONNECTED
//                             conn.set_state(component::connection_state::DISCONNECTED);
//                             break;

//                         case component::connection_state::DISCONNECTED:
//                             // Mark entity for destruction
//                             to_destroy.push_back(Entity(i));
//                             break;
//                     }
//                 }

//                 // Destroy disconnected entities
//                 for (Entity entity : to_destroy) {
//                     registry.kill_entity(entity);
//                 }
//             }

//         } // namespace system
//     } // namespace engine
// } // namespace rtype
