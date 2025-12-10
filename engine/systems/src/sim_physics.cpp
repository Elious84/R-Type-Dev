/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Position
*/

#include "sim_physics.hpp"

static std::optional<COMPONENT::collision> getCollisions(containers::hybrid_array<COMPONENT::collision> &cols, size_t entityI) {
    if (cols.size() > entityI)
        return cols[entityI];
    return std::nullopt;
}

static float computeMove(float pos, float col, float ppos) {
    if (col > 0)
        return pos += col - 1;
    if (col < 0)
        pos += col + 1;
    return ppos;
}

void rtype::engine::system::position_system(const float &,
    rtype::engine::Registry&,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::collision> &cols
)
{
    for (auto &&[entityI, pos, pPos] : rtype::IndexedZipper(poss, pPoss)) {
        std::optional<COMPONENT::collision> colOpt = getCollisions(cols, entityI);

        if (colOpt.has_value()) {
            COMPONENT::collision &col = colOpt.value();

            pos.x = computeMove(pos.x, col.x, pPos.x);
            pos.y = computeMove(pos.y, col.y, pPos.y);
        } else {
            pos.x = pPos.x;
            pos.y = pPos.y;
        }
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