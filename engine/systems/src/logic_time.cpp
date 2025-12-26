/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_elapsed_time_sys
*/

#include "logic_time.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            void time(const float &deltaTime,
                rtype::engine::Registry &registry,
                containers::hybrid_array<rtype::engine::component::elapsed_time> &eTimes,
                containers::hybrid_array<rtype::engine::component::life_time> &lTimes
            )
            {
                const auto& collisions = registry.getLetterBox().read<rtype::engine::event::collision>();

                for (const auto& ev : collisions) {
                    std::cout << "col ph: " << ev.senderId << std::endl;
                }

                for (auto &&[eTime] : rtype::Zipper(eTimes))
                    eTime.now += deltaTime;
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
