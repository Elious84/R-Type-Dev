/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Position
*/

#include "phx_physics.hpp"

void rtype::engine::system::position_system(const float &,
    rtype::engine::Registry&,
    rtype::engine::sparse_array<rtype::engine::component::position> &poss,
    rtype::engine::sparse_array<rtype::engine::component::velocity> &vels
) {
    float dt = 1.0f / 60.0f;

    for (size_t i = 0; i < poss.size() && i < vels.size(); i++) {
        rtype::engine::sparse_array<rtype::engine::component::position>::value_type &pos = poss[i];
        std::optional<rtype::engine::component::velocity> &vel = vels[i];

        if (pos && vel) {
            pos->x += vel->x * dt;
            pos->y += vel->y * dt;
        }
    }
}
