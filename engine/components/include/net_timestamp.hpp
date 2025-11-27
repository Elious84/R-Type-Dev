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

                /**
                 * @brief Check if timestamp is valid
                 *
                 * @return true if last_update is non-zero
                 * @return false otherwise
                 */
                inline bool is_valid() const {
                    return last_update > 0;
                }

                /**
                 * @brief Update timestamp to current time
                 *
                 * @param current_time Current time in milliseconds
                 */
                inline void update(uint64_t current_time) {
                    last_update = current_time;
                    tick++;
                }

                /**
                 * @brief Check if this timestamp is newer than another
                 *
                 * @param other The timestamp to compare against
                 * @return true if this timestamp is newer
                 * @return false otherwise
                 */
                inline bool is_newer_than(const net_timestamp& other) const {
                    return tick > other.tick;
                }

                /**
                 * @brief Get elapsed time since last update
                 *
                 * @param current_time Current time in milliseconds
                 * @return Elapsed time in milliseconds
                 */
                inline uint64_t elapsed_since(uint64_t current_time) const {
                    return current_time > last_update ? current_time - last_update : 0;
                }
            };
        }
    }
}

#endif /* !NET_TIMESTAMP_HPP_ */
