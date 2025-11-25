/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Drawable
*/

#include "graph_drawable.hpp"

rtype::engine::component::drawable::drawable(sf::Vector2f size, sf::Color color) {
    shape.setSize(size);
    shape.setFillColor(color);
}
