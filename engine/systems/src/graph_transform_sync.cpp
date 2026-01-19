/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Transform Position Synchronization System Implementation
*/

#include "graph_transform_sync.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void sync_transform_position_system(
                const float &,
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::position>& positions,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms
            ) {
                for (auto&& [pos, transform] : rtype::Zipper(positions, transforms)) {
                    // Update transform2d.position to match position component
                    transform.position.x = pos.x;
                    transform.position.y = pos.y;
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
