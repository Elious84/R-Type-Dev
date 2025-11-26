/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Systems for ECS
*/

#ifndef GRAPH_UI_SYS_HPP_
#define GRAPH_UI_SYS_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Renders health bars
             *
             * Draws health bars above entities with health bar components.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param healthBars Sparse array of health bar components
             */
            void health_bar_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::health_bar>& healthBars
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_UI_SYS_HPP_ */
