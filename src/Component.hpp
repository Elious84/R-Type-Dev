/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Component
*/

#pragma once
#include "External.hpp"

namespace component {
    struct position {
        float x;
        float y;
    };

    struct velocity {
        float vx;
        float vy;
    };

    struct drawable {
        sf::RectangleShape shape;

        drawable(sf::Vector2f size = {50, 50}, sf::Color color = sf::Color::White) {
            shape.setSize(size);
            shape.setFillColor(color);
        }
    };

    struct controllable {
        float speed = 200.0f;
    };
} // namespace component