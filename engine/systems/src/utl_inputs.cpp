/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Inputs
*/

#include "utl_inputs.hpp"

void rtype::engine::system::control_system(rtype::engine::Registry&,
    rtype::engine::sparse_array<rtype::engine::component::velocity> &vels,
    rtype::engine::sparse_array<rtype::engine::component::controllable> &ctrls,
    rtype::engine::sparse_array<COMPONENT::colision> &cols)
{

    for (auto &&tuple : containers::zipper(vels, ctrls, cols)) {
        COMPONENT::velocity &vel = std::get<0>(tuple);
        COMPONENT::controllable &ctrl = std::get<1>(tuple);
        COMPONENT::colision &col = std::get<2>(tuple);


    // for (size_t i = 0; i < vels.size() && i < ctrls.size(); i++) {
    //     rtype::engine::sparse_array<rtype::engine::component::velocity>::value_type &vel = vels[i];
    //     std::optional<rtype::engine::component::controllable> &ctrl = ctrls[i];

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
