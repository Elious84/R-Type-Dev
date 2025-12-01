/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Inputs
*/

#include "utl_inputs.hpp"

void rtype::engine::system::control_system(const float &deltaTime,
    rtype::engine::Registry&,
    rtype::engine::sparse_array<rtype::engine::component::velocity> &vels,
    rtype::engine::sparse_array<rtype::engine::component::controllable> &ctrls,
    rtype::engine::sparse_array<COMPONENT::colision> &cols)
{
    std::cout << "time: " << deltaTime << std::endl;

    for (auto &&tuple : rtype::Zipper(vels, ctrls, cols)) {
        COMPONENT::velocity &vel = std::get<0>(tuple);
        COMPONENT::controllable &ctrl = std::get<1>(tuple);
        COMPONENT::colision &col = std::get<2>(tuple);

        // Reset velocity
        vel.x = 0;
        vel.y = 0;

        // Apply input
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up) && !col.yMinus)
            vel.y = -ctrl.speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down) && !col.yPlus)
            vel.y = ctrl.speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left) && !col.xMinus)
            vel.x = -ctrl.speed;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) && !col.xPlus)
            vel.x = ctrl.speed;
    }
}