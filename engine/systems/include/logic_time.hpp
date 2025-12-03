/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_elapsed_time_sys
*/

#ifndef LOGIC_ELAPSED_TIME_SYS_HPP_
#define LOGIC_ELAPSED_TIME_SYS_HPP_

#include "Registry.hpp"
#include "logic_elapsed_time.hpp"
#include "logic_life_time.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Updates elapsed time components for registered entities.
             *
             * This system function iterates over all entities containing an
             * `elapsed_time` component and increases their stored time by the
             * provided delta time.
             *
             * @param deltaTime    Time elapsed since the previous frame (in seconds).
             * @param registry     Reference to the ECS registry managing all entities and components.
             * @param eTimes       Sparse array of `elapsed_time` components to be updated.
            */
            void time(const float &deltaTime,
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::elapsed_time> &eTimes,
                containers::hybrid_array<rtype::engine::component::life_time> &lTimes
            );
        }
    }
}

#endif /* !LOGIC_ELAPSED_TIME_SYS_HPP_ */
