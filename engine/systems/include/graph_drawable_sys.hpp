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
#include "graph_shape.hpp"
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
                rtype::utils::hybrid_array<rtype::engine::component::position>& positions,
                rtype::utils::hybrid_array<rtype::engine::component::drawable>& drawables
            );

            /**
             * @brief Renders all shape_renderer components using position
             *
             * Draws all entities that have both a position and shape_renderer component.
             * Supports circles, rectangles, triangles, and lines.
             *
             * @param deltaTime Time since last frame
             * @param registry Reference to the ECS registry
             * @param positions Hybrid array of position components
             * @param shapes Hybrid array of shape_renderer components
             */
            void position_shape_render_system(
                const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::position>& positions,
                rtype::utils::hybrid_array<rtype::engine::component::shape_renderer>& shapes
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_DRAWABLE_SYS_HPP_ */
