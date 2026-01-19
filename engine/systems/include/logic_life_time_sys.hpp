/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_life_time_sys
*/

#ifndef LOGIC_LIFE_TIME_SYS_HPP_
#define LOGIC_LIFE_TIME_SYS_HPP_

#include "Registry.hpp"
#include "logic_life_time.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Updates life time components for registered entities and kill them if needed.
             *
             * @param deltaTime    Time elapsed since the previous frame (in seconds).
             * @param registry     Reference to the ECS registry managing all entities and components.
             * @param lTimes       Sparse array of `life_time` components to be updated.
            */
            void life_time(const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::life_time> &lTimes
            );
        }
    }
}

#endif /* !LOGIC_ELAPSED_TIME_SYS_HPP_ */
