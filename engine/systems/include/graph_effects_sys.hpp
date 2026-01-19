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
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::flash>& flashes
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
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::shake>& shakes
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
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::alpha>& alphas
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
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::sprite>& sprites,
                rtype::utils::hybrid_array<rtype::engine::component::flip>& flips
            );

            /**
             * @brief Updates blinking effect
             *
             * Toggles visibility at regular intervals.
             *
             * @param registry Reference to the ECS registry
             * @param visibles Sparse array of visible components
             * @param blinks Sparse array of blink components
             */
            void blink_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::visible>& visibles,
                rtype::utils::hybrid_array<rtype::engine::component::blink>& blinks
            );

            /**
             * @brief Updates pulsing scale effect
             *
             * Animates scale with sine wave.
             *
             * @param registry Reference to the ECS registry
             * @param transforms Sparse array of transform components
             * @param pulses Sparse array of pulse components
             */
            void pulse_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::pulse>& pulses
            );

            /**
             * @brief Updates color cycling effect
             *
             * Cycles through colors for shapes.
             *
             * @param registry Reference to the ECS registry
             * @param shapes Sparse array of shape renderer components
             * @param cycles Sparse array of color cycle components
             */
            void color_cycle_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::shape_renderer>& shapes,
                rtype::utils::hybrid_array<rtype::engine::component::color_cycle>& cycles
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_EFFECTS_SYS_HPP_ */
