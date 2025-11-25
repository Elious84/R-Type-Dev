/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Visual Effects Systems for ECS
*/

#ifndef GRAPH_EFFECTS_SYS_HPP_
#define GRAPH_EFFECTS_SYS_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Updates flash effects
             *
             * Updates flash timers and deactivates expired flashes.
             *
             * @param registry Reference to the ECS registry
             * @param flashes Sparse array of flash components
             */
            void flash_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::flash>& flashes
            );

            /**
             * @brief Updates shake effects
             *
             * Applies shake offset to transforms and updates shake timers.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param shakes Sparse array of shake components
             */
            void shake_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::shake>& shakes
            );

            /**
             * @brief Applies alpha/opacity to sprite rendering
             *
             * Modifies sprite tint alpha channel based on opacity value.
             *
             * @param registry Reference to the ECS registry
             * @param sprites Sparse array of sprite components
             * @param alphas Sparse array of alpha components
             */
            void alpha_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::sprite>& sprites,
                rtype::engine::sparse_array<rtype::engine::component::alpha>& alphas
            );

            /**
             * @brief Applies sprite flipping
             *
             * Modifies sprite source rectangle to flip horizontally/vertically.
             *
             * @param registry Reference to the ECS registry
             * @param sprites Sparse array of sprite components
             * @param flips Sparse array of flip components
             */
            void flip_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::sprite>& sprites,
                rtype::engine::sparse_array<rtype::engine::component::flip>& flips
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_EFFECTS_SYS_HPP_ */
