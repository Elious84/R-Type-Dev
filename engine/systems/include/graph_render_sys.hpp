/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rendering Systems for ECS
*/

#ifndef GRAPH_RENDER_SYS_HPP_
#define GRAPH_RENDER_SYS_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Renders all sprites with transforms
             *
             * Draws all entities that have both a sprite and transform2d component.
             *
             * @param deltaTime Time elapsed since last frame (unused for rendering)
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param sprites Sparse array of sprite components
             */
            void sprite_render_system(
                const float &deltaTime,
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites
            );

            /**
             * @brief Renders all animated sprites with transforms
             *
             * Draws all entities that have both an animated_sprite and transform2d component.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param animations Sparse array of animated sprite components
             */
            void animated_sprite_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::animated_sprite>& animations
            );

            /**
             * @brief Renders all shapes with transforms
             *
             * Draws all entities that have both a shape_renderer and transform2d component.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param shapes Sparse array of shape renderer components
             */
            void shape_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::shape_renderer>& shapes
            );

            /**
             * @brief Renders all text with transforms
             *
             * Draws all entities that have both a text_renderer and transform2d component.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param texts Sparse array of text renderer components
             */
            void text_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::text_renderer>& texts
            );

            /**
             * @brief Renders tiled sprites
             *
             * Draws repeating tiled textures with transforms.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param tiledSprites Sparse array of tiled sprite components
             */
            void tiled_sprite_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::tiled_sprite>& tiledSprites
            );

            /**
             * @brief Renders scrolling backgrounds (R-Type style)
             *
             * Renders backgrounds that scroll horizontally by moving the source rectangle.
             * Only shows the visible portion of the background image (screen width).
             *
             * @param deltaTime Time elapsed since last frame (unused for rendering)
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param sprites Sparse array of sprite components
             * @param scrollingBgs Sparse array of scrolling background components
             */
            void scrolling_background_render_system(
                const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::scrolling_background>& scrollingBgs
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_RENDER_SYS_HPP_ */
