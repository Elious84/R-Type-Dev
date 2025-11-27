/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkTransform - Network transform synchronization component
*/

#ifndef NET_TRANSFORM_HPP_
#define NET_TRANSFORM_HPP_

#include "phx_position.hpp"
#include "phx_velocity.hpp"

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Network Transform component
             *
             * @details Synchronizes position, velocity and rotation across the network.
             * The is_dirty flag indicates when the transform has changed and needs
             * to be replicated to other clients.
             *
             * @example
             * // Create networked entity with transform
             * Entity player = registry.spawn_entity();
             * registry.add_component<net_transform>(player, {{0, 0}, {0, 0}, 0.0f, false});
             */
            struct net_transform {
                /**
                 * @brief Synchronized position
                 */
                position pos = {0.0f, 0.0f};

                /**
                 * @brief Synchronized velocity
                 */
                velocity vel = {0.0f, 0.0f};

                /**
                 * @brief Synchronized rotation in degrees
                 */
                float rotation = 0.0f;

                /**
                 * @brief Dirty flag - true if needs synchronization
                 *
                 * @details Set to true when transform changes.
                 * Replication system will send update and clear flag.
                 */
                bool is_dirty = false;

                /**
                 * @brief Mark transform as dirty for replication
                 */
                inline void mark_dirty() {
                    is_dirty = true;
                }

                /**
                 * @brief Clear dirty flag after replication
                 */
                inline void clear_dirty() {
                    is_dirty = false;
                }

                /**
                 * @brief Update position and mark as dirty
                 *
                 * @param new_pos New position
                 */
                inline void set_position(const position& new_pos) {
                    pos = new_pos;
                    mark_dirty();
                }

                /**
                 * @brief Update velocity and mark as dirty
                 *
                 * @param new_vel New velocity
                 */
                inline void set_velocity(const velocity& new_vel) {
                    vel = new_vel;
                    mark_dirty();
                }

                /**
                 * @brief Update rotation and mark as dirty
                 *
                 * @param new_rotation New rotation in degrees
                 */
                inline void set_rotation(float new_rotation) {
                    rotation = new_rotation;
                    mark_dirty();
                }
            };
        }
    }
}

#endif /* !NET_TRANSFORM_HPP_ */
