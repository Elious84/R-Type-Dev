/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientOwner - Client ownership component
*/

#ifndef NET_CLIENTOWNER_HPP_
#define NET_CLIENTOWNER_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Client Owner component
             *
             * @details This component is OPTIONAL and marks an entity as owned by
             * a specific client. Only client-controlled entities (like players)
             * should have this component.
             *
             * Server-owned entities (enemies, projectiles, powerups) should NOT
             * have this component.
             *
             * This component works in conjunction with net_network_id:
             * - net_network_id: Basic network identity (required for all network entities)
             * - net_client_owner: Additional client ownership info (optional, only for players)
             *
             * @example
             * // Server: Player entity (client-controlled)
             * Entity player = registry.spawn_entity();
             * registry.add_component<net_network_id>(player, {1, false});
             * registry.add_component<net_client_owner>(player, {42, true});
             *
             * // Server: Enemy entity (server-controlled) - NO net_client_owner
             * Entity enemy = registry.spawn_entity();
             * registry.add_component<net_network_id>(enemy, {1000, true});
             */
            struct net_client_owner {
                /**
                 * @brief Client ID of the owner
                 *
                 * @details This is the unique identifier of the client that owns
                 * this entity. The client_id corresponds to the client's connection ID
                 * assigned by the server when they connect.
                 *
                 * Valid range: 1-999 (0 is reserved for invalid/server)
                 * - 0: Invalid (not owned by any client)
                 * - 1+: Valid client ID
                 */
                uint32_t client_id = 0;

                /**
                 * @brief Authority flag for client-side prediction
                 *
                 * @details Determines if the client has authority to predict
                 * the movement of this entity without waiting for server confirmation.
                 *
                 * - true: Client can predict movement (lower perceived latency)
                 *         Server will validate and reconcile if needed
                 *         Typical use: Player-controlled characters
                 *
                 * - false: Client must wait for server updates (authoritative)
                 *          Higher perceived latency but no prediction errors
                 *          Typical use: Spectator mode, replays
                 */
                bool has_authority = false;

                /**
                 * @brief Input enabled flag
                 *
                 * @details Determines if this entity can receive and process
                 * input commands from the client.
                 *
                 * - true: Entity can be controlled by the client
                 * - false: Entity is locked (e.g., during cutscenes, death, stun)
                 */
                bool input_enabled = true;

                /**
                 * @brief Check if this client ownership is valid
                 *
                 * @return true if client_id is valid (non-zero)
                 * @return false if client_id is invalid (zero)
                 */
                inline bool is_valid() const {
                    return client_id > 0;
                }

                /**
                 * @brief Check if client can predict movement
                 *
                 * @return true if client has authority and input enabled
                 * @return false otherwise
                 */
                inline bool can_predict() const {
                    return has_authority && input_enabled && is_valid();
                }

                /**
                 * @brief Check if client can send inputs
                 *
                 * @return true if input is enabled and client ID is valid
                 * @return false otherwise
                 */
                inline bool can_send_input() const {
                    return input_enabled && is_valid();
                }

                /**
                 * @brief Disable input temporarily (e.g., stun, cutscene)
                 */
                inline void disable_input() {
                    input_enabled = false;
                }

                /**
                 * @brief Enable input
                 */
                inline void enable_input() {
                    input_enabled = true;
                }

                /**
                 * @brief Transfer ownership to another client
                 *
                 * @param new_client_id The new client ID
                 */
                inline void transfer_to(uint32_t new_client_id) {
                    client_id = new_client_id;
                }

                /**
                 * @brief Reset to invalid state
                 */
                inline void reset() {
                    client_id = 0;
                    has_authority = false;
                    input_enabled = true;
                }
            };
        }
    }
}

#endif /* !NET_CLIENTOWNER_HPP_ */
