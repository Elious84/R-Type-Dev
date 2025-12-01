/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Layered Rendering System with Z-ordering and Culling
*/

#ifndef GRAPH_LAYERED_RENDER_HPP_
#define GRAPH_LAYERED_RENDER_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <vector>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Renders all sprites with proper layer sorting and visibility culling
             *
             * This system collects all renderable entities, sorts them by layer,
             * and only renders visible ones.
             *
             * @param registry Reference to the ECS registry
             */
            void layered_sprite_render_system(rtype::engine::Registry& registry);

            /**
             * @brief Renders all shapes with proper layer sorting and visibility culling
             *
             * @param registry Reference to the ECS registry
             */
            void layered_shape_render_system(rtype::engine::Registry& registry);

            /**
             * @brief Renders all animated sprites with proper layer sorting
             *
             * @param registry Reference to the ECS registry
             */
            void layered_animated_sprite_render_system(rtype::engine::Registry& registry);

            /**
             * @brief Unified render system - renders everything in correct order
             * 
             * Renders in this order:
             * 1. Layered shapes (background)
             * 2. Layered sprites
             * 3. Layered animated sprites
             * 4. Trails (middle layer)
             * 5. Particles (on top)
             *
             * @param registry Reference to the ECS registry
             */
            void render_all(rtype::engine::Registry& registry);

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_LAYERED_RENDER_HPP_ */
