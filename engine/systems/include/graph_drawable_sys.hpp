/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable Rendering System
*/

#ifndef GRAPH_DRAWABLE_SYS_HPP_
#define GRAPH_DRAWABLE_SYS_HPP_

#include "Registry.hpp"
#include "graph_drawable.hpp"
#include "sim_position.hpp"
#include "sim_layer.hpp"
#include <raylib.h>
#include <vector>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Renders all drawable components as rectangles
             *
             * Draws all entities that have both a position and drawable component.
             *
             * @param deltaTime Time since last frame
             * @param registry Reference to the ECS registry
             * @param positions Hybrid array of position components
             * @param drawables Hybrid array of drawable components
             */
            void drawable_render_system(
                const float &deltaTime,
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::position>& positions,
                containers::hybrid_array<rtype::engine::component::drawable>& drawables
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_DRAWABLE_SYS_HPP_ */
