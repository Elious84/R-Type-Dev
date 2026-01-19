/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_entity_spawner_sys
*/

#ifndef LOGIC_ENTITY_SPAWNER_SYS_HPP_
#define LOGIC_ENTITY_SPAWNER_SYS_HPP_

#include "logic_entity_spawner_cmp.hpp"
#include "Registry.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Updates elapsed time components for registered entities.
             *
             * This system function iterates over all entities containing an
             * `entity_spawner_cmp` and (to complete)
             *
             * @param deltaTime    Time elapsed since the previous frame (in seconds).
             * @param registry     Reference to the ECS registry managing all entities and components.
             * @param spawners       Sparse array of `entity_spawner_cmp` components to be updated.
            */
            void entity_spawner(const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::entity_spawner_cmp> &spawners
            );
        }
    }
}

#endif /* !LOGIC_ENTITY_SPAWNER_SYS_HPP_ */
