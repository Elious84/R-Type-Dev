/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkId - Network identity component
*/

#ifndef NET_NETWORKID_HPP_
#define NET_NETWORKID_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Network Identity component
             *
             * @details This component identifies an entity on the network.
             * It assigns a unique network ID to each entity that needs to be
             * synchronized across the network (server and clients).
             *
             * The server_owned flag indicates whether this entity is owned
             * and controlled by the server (true) or by a client (false).
             * Server-owned entities have authoritative state on the server.
             *
             * @example
             * // Server creates a new networked entity
             * Entity player = registry.spawn_entity();
             * registry.add_component<net_network_id>(player, {1, false});
             *
             * // Server creates an enemy (server-owned)
             * Entity enemy = registry.spawn_entity();
             * registry.add_component<net_network_id>(enemy, {100, true});
             */
            struct net_network_id {
                /**
                 * @brief Unique network identifier
                 *
                 * @details This ID must be unique across all networked entities.
                 * The server is responsible for assigning IDs:
                 * - Client entities: IDs 1-999
                 * - Server entities: IDs 1000+
                 * - ID 0 is reserved as invalid/uninitialized
                 */
                uint32_t id = 0;

                /**
                 * @brief Server ownership flag
                 *
                 * @details
                 * - true: Entity is owned by the server (enemies, projectiles, powerups)
                 *         Server has full authority over this entity's state
                 * - false: Entity is owned by a client (player controlled)
                 *          Client predicts movement, server validates
                 */
                bool server_owned = true;

                /**
                 * @brief Check if this network ID is valid
                 *
                 * @return true if ID is valid (non-zero)
                 * @return false if ID is invalid (zero/uninitialized)
                 */
                inline bool is_valid() const {
                    return id != 0;
                }

                /**
                 * @brief Check if this is a client-owned entity
                 *
                 * @return true if owned by a client
                 * @return false if owned by server
                 */
                inline bool is_client_owned() const {
                    return !server_owned;
                }

                /**
                 * @brief Reset the network ID to invalid state
                 */
                inline void reset() {
                    id = 0;
                    server_owned = true;
                }
            };
        }
    }
}

#endif /* !NET_NETWORKID_HPP_ */
