/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Systems Implementation
*/

#include "graph_ui_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void health_bar_render_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::health_bar>& healthBars
            ) {
                size_t max_size = std::max(transforms.size(), healthBars.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= healthBars.size()) break;

                    auto& transform = transforms[i];
                    auto& hpBar = healthBars[i];

                    if (!transform || !hpBar || !hpBar->visible) continue;

                    Vector2 barPos = {
                        transform->position.x + hpBar->offset.x,
                        transform->position.y + hpBar->offset.y
                    };

                    // Draw background
                    DrawRectangleV(barPos, hpBar->size, hpBar->backgroundColor);

                    // Draw health fill
                    float healthPercent = hpBar->currentHealth / hpBar->maxHealth;
                    Vector2 fillSize = {hpBar->size.x * healthPercent, hpBar->size.y};
                    DrawRectangleV(barPos, fillSize, hpBar->fillColor);

                    // Draw border
                    DrawRectangleLinesEx({barPos.x, barPos.y, hpBar->size.x, hpBar->size.y},
                                       hpBar->borderThickness, hpBar->borderColor);
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
