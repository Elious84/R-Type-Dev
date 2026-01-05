/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_entity_spawner_sys
*/

#include "logic_entity_spawner_sys.hpp"

static void spawn_entity(rtype::engine::Registry &registry, const std::string &components, rtype::engine::ConfigLoader &configLoader) {
    rtype::engine::Entity entity = registry.spawnEntity();

    configLoader.loadComponentsConfig(components, entity);
}

static void spawn_entities(const float &deltaTime,
    rtype::engine::Registry &registry,
    containers::hybrid_array<rtype::engine::component::entity_spawner_cmp> &spawners
)
{
    rtype::engine::ConfigLoader configLoader(registry);

    for (auto &&[spawner] : rtype::Zipper(spawners)) {
        spawner.chrono += deltaTime;
        if (spawner.spawnInterval > spawner.chrono)
            continue;  // Fixed: continue to check other spawners, not return
        for (unsigned int i = 0; i < spawner.amount; i++)
            spawn_entity(registry, spawner.entityComponents, configLoader);
        spawner.chrono = 0;
    }
}

void rtype::engine::system::entity_spawner(const float &deltaTime,
    rtype::engine::Registry &registry,
    containers::hybrid_array<rtype::engine::component::entity_spawner_cmp> &spawners
)
{
    if (spawners.begin() != spawners.end())
        spawn_entities(deltaTime, registry, spawners);
}
