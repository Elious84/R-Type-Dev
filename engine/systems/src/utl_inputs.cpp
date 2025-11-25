/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Inputs
*/

#include "utl_inputs.hpp"

void rtype::engine::system::control_system(rtype::engine::Registry&,
    rtype::engine::sparse_array<rtype::engine::component::velocity> &vels,
    rtype::engine::sparse_array<rtype::engine::component::controllable> &ctrls)
{
    for (size_t i = 0; i < vels.size() && i < ctrls.size(); i++) {
        rtype::engine::sparse_array<rtype::engine::component::velocity>::value_type &vel = vels[i];
        std::optional<rtype::engine::component::controllable> &ctrl = ctrls[i];

        if (vel && ctrl) {
            // Reset velocity
            vel->x = 0;
            vel->y = 0;

            // Apply input
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
                vel->y = -ctrl->speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
                vel->y = ctrl->speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
                vel->x = -ctrl->speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
                vel->x = ctrl->speed;
        }
    }
}
