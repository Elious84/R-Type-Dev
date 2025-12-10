/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Position
*/

#include "sim_physics.hpp"

void rtype::engine::system::position_system(const float &,
    rtype::engine::Registry&,
    containers::hybrid_array<rtype::engine::component::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss
)
{
    for (auto &&[pos, ppos] : rtype::Zipper(poss, pPoss)) {
        pos.x = ppos.x;
        pos.y = ppos.y;
    }
}

void rtype::engine::system::movement_system(const float &deltaTime,
    rtype::engine::Registry &,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::velocity> &vels
)
{
    for (auto &&[pos, ppos, vel] : rtype::Zipper(poss, pPoss, vels)) {
        ppos.x += vel.x * deltaTime;
        ppos.y += vel.y * deltaTime;
    }
}