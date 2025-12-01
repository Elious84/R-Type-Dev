/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Display
*/

#include "graph_display.hpp"
#include "Zipper.hpp"

void rtype::engine::system::draw_system(rtype::engine::Registry& registry) {
    containers::hybrid_array<rtype::engine::component::position> &positions = registry.getComponents<rtype::engine::component::position>();
    containers::hybrid_array<rtype::engine::component::drawable> &drawables = registry.getComponents<rtype::engine::component::drawable>();

    for (auto&& [pos, draw] : rtype::Zipper(positions, drawables)) {
        DrawRectangle(
            static_cast<int>(pos.x),
            static_cast<int>(pos.y),
            static_cast<int>(draw.width),
            static_cast<int>(draw.height),
            draw.color
        );
    }
}
