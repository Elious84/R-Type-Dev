/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_life
*/

#include "sim_life.hpp"

static void life_regen(const float &deltaTime, COMPONENT::health &hp, COMPONENT::regen &regen)
{
    if (hp.points >= hp.maxPoints)
        return;
    regen.clock += deltaTime;
    if (regen.clock >= 1) {
        hp.points += regen.rate;
        regen.clock = 0;
    }
}

static void life_decay(const float &deltaTime, COMPONENT::health &hp, COMPONENT::decay &decay)
{
    decay.clock += deltaTime;
    if (decay.clock >= 1) {
        hp.points -= decay.rate;
        decay.clock = 0;
    }
}

void rtype::engine::system::life_system(const float &deltaTime,
    rtype::engine::Registry&,
    rtype::utils::hybrid_array<COMPONENT::health> &hps,
    rtype::utils::hybrid_array<COMPONENT::regen> &regens,
    rtype::utils::hybrid_array<COMPONENT::decay> &decays
)
{
    for (auto &&[hp, regen] : rtype::Zipper(hps, regens))
        life_regen(deltaTime, hp, regen);
    for (auto &&[hp, decay] : rtype::Zipper(hps, decays))
        life_decay(deltaTime, hp, decay);
}
