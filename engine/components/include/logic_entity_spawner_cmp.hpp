/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_entity_spawner
*/

#ifndef LOGIC_ENTITY_SPAWNER_HPP_
#define LOGIC_ENTITY_SPAWNER_HPP_

#include <string>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief entity_spawner_cmp component
             *
             */
            struct entity_spawner_cmp {
                std::string entity;
                unsigned int amount;
                unsigned int spawnInterval;
                unsigned int spawnTime;
                // type lastSpawnTime
            };
        }
    }
}

#endif /* !LOGIC_ENTITY_SPAWNER_HPP_ */
