/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Timestamp - Network timestamp component
*/

#ifndef NET_TIMESTAMP_HPP_
#define NET_TIMESTAMP_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Timestamp component for network synchronization
             *
             * @details Tracks the last update time and simulation tick for an entity.
             * Used to synchronize entity state across the network and detect outdated updates.
             *
             * @example
             * // Add timestamp to networked entity
             * Entity player = registry.spawn_entity();
             * registry.add_component<net_timestamp>(player, {current_time_ms(), 0});
             */
            struct net_timestamp {
                /**
                 * @brief Last update timestamp in milliseconds
                 *
                 * @details Unix timestamp or relative time in milliseconds
                 * when this entity was last updated.
                 */
                uint64_t last_update = 0;

                /**
                 * @brief Current simulation tick
                 *
                 * @details Tick number of the simulation. Each simulation step
                 * increments this value. Used for deterministic simulation
                 * and reconciliation.
                 */
                uint32_t tick = 0;
            };
        }
    }
}

#endif /* !NET_TIMESTAMP_HPP_ */
