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
    rtype::engine::Registry &registry,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::collision> &cols
)
{
    for (auto &&[entityId, pos, pPos] : rtype::IndexedZipper(poss, pPoss)) {
        std::optional<COMPONENT::collision> colOpt = getCollisions(cols, entityId);
        float x;
        float y;

        if (colOpt.has_value()) {
            COMPONENT::collision &col = colOpt.value();

            x = computeMove(pos.x, col.x, pPos.x);
            y = computeMove(pos.y, col.y, pPos.y);
        } else {
            x = pPos.x;
            y = pPos.y;
        }
        if (pos.x != x || pos.y != y) {
            registry.updateComponent<COMPONENT::position>(entityId,
                [x, y](COMPONENT::position &pos)
                {
                    pos.x = x;
                    pos.y = y;
                }
            );
        }
    }
}

void rtype::engine::system::movement_system(const float &deltaTime,
    rtype::engine::Registry &registry,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::velocity> &vels
)
{
    for (auto &&[entityId,pos, ppos, vel] : rtype::IndexedZipper(poss, pPoss, vels)) {
        registry.updateComponent<COMPONENT::proposed_position>(entityId,
            [deltaTime, &vel](COMPONENT::proposed_position &ppos)
            {
                ppos.x += vel.x * deltaTime;
                ppos.y += vel.y * deltaTime;
            }
        );
    }

}
