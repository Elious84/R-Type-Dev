/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Display
*/

#include "graph_display.hpp"

void rtype::engine::system::draw_system(rtype::engine::Registry& registry, sf::RenderWindow& window) {
    rtype::engine::sparse_array<rtype::engine::component::position> &positions = registry.getComponents<rtype::engine::component::position>();
    rtype::engine::sparse_array<rtype::engine::component::drawable> &drawables = registry.getComponents<rtype::engine::component::drawable>();

    for (size_t i = 0; i < positions.size() && i < drawables.size(); i++) {
        std::optional<rtype::engine::component::position> &pos = positions[i];
        std::optional<rtype::engine::component::drawable> &draw = drawables[i];

        if (pos && draw) {
            draw->shape.setPosition(pos->x, pos->y);
            window.draw(draw->shape);
        }
    }
}
