/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Animation Systems for ECS
*/

#ifndef GRAPH_ANIMATION_SYS_HPP_
#define GRAPH_ANIMATION_SYS_HPP_

#include "Registry.hpp"
#include "graph_comp.hpp"
#include <raylib.h>
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Updates all animated sprites
             *
             * This system updates the animation timers and frame indices for all
             * entities with animated_sprite components.
             *
             * @param registry Reference to the ECS registry
             * @param animations Sparse array of animated sprite components
             */
            void animation_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::animated_sprite>& animations
            );

            /**
             * @brief Auto-rotates entities
             *
             * Applies rotation speed to transform rotation over time.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param rotationSpeeds Sparse array of rotation speed components
             */
            void rotation_speed_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::rotation_speed>& rotationSpeeds
            );

            /**
             * @brief Applies bobbing motion
             *
             * Creates floating/bobbing effect on entity positions.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param bobbings Sparse array of bobbing components
             */
            void bobbing_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::bobbing>& bobbings
            );

            /**
             * @brief Auto-scrolls background entities
             *
             * Updates background positions for scrolling effect.
             * Stops scrolling when reaching the end of the image.
             *
             * @param deltaTime Time elapsed since last frame
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param sprites Sparse array of sprite components
             * @param scrollingBgs Sparse array of scrolling background components
             */
            void scrolling_background_system(
                const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::scrolling_background>& scrollingBgs
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_ANIMATION_SYS_HPP_ */
