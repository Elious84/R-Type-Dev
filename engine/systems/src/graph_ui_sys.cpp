/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Systems Implementation
*/

#include "graph_ui_sys.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void health_bar_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::health_bar>& healthBars
            ) {
                for (auto&& [transform, hpBar] : rtype::Zipper(transforms, healthBars)) {
                    if (!hpBar.visible) continue;

                    Vector2 barPos = {
                        transform.position.x + hpBar.offset.x,
                        transform.position.y + hpBar.offset.y
                    };

                    // Draw background
                    DrawRectangleV(barPos, hpBar.size, hpBar.backgroundColor);

                    // Draw health fill
                    float healthPercent = hpBar.currentHealth / hpBar.maxHealth;
                    Vector2 fillSize = {hpBar.size.x * healthPercent, hpBar.size.y};
                    DrawRectangleV(barPos, fillSize, hpBar.fillColor);

                    // Draw border
                    DrawRectangleLinesEx({barPos.x, barPos.y, hpBar.size.x, hpBar.size.y},
                                       hpBar.borderThickness, hpBar.borderColor);
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
