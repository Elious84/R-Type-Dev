/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_life_time_sys
*/

#include "logic_life_time_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            void life_time(const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::life_time> &lTimes)
            {
                for (auto &&[i, lTime] : rtype::IndexedZipper(lTimes)) {
                    lTime.time -= deltaTime;
                    if (lTime.time <= 0) {
                        registry.killEntity(registry.entityFromIndex(i));
                    }
                }
            }
        }
    }
}
