/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable Rendering System
*/

#include "graph_drawable_sys.hpp"

void rtype::engine::system::drawable_render_system(
    const float &,
    rtype::engine::Registry&,
    containers::hybrid_array<rtype::engine::component::position>& positions,
    containers::hybrid_array<rtype::engine::component::drawable>& drawables
) {
    for (size_t i = 0; i < positions.size() && i < drawables.size(); i++) {
        auto& pos = positions[i];
        auto& drawable = drawables[i];

        if (pos && drawable) {
            DrawRectangle(
                static_cast<int>(pos->x),
                static_cast<int>(pos->y),
                static_cast<int>(drawable->width),
                static_cast<int>(drawable->height),
                drawable->color
            );
        }
    }
}
