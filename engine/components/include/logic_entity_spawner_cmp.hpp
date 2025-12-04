/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_entity_spawner
*/

#ifndef LOGIC_ENTITY_SPAWNER_HPP_
#define LOGIC_ENTITY_SPAWNER_HPP_

#include <vector>
#include <any>
#include <string>
#include "ConfigLoader.hpp"

namespace rtype {
    namespace engine {
        class ConfigLoader;

        namespace component {
            /**
             * @brief Component defining automatic entity spawning behavior.
             *
             * This component stores parameters used by an entity spawner system.
             * It controls how many entities should be spawned, how frequently they
             * appear, and which components should be assigned to each spawned entity.
             */
            struct entity_spawner_cmp {

                /**
                 * @brief Number of entities to spawn each time a spawn event occurs.
                 */
                unsigned int amount;

                /**
                 * @brief Interval (in seconds) between each spawn event.
                 */
                float spawnInterval;

                /**
                 * @brief Serialized description of the components to assign
                 *        to each newly spawned entity (json).
                 */
                std::string entityComponents;

                /**
                 * @brief Internal timer used to track time since the last spawn.
                 *
                 * This is updated by the spawning system and compared against
                 * `spawnInterval` to determine when to trigger the next spawn.
                 */
                float chrono = 0;
            };
        }
    }
}

#endif /* !LOGIC_ENTITY_SPAWNER_HPP_ */
