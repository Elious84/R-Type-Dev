/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_elapsed_time_sys
*/

#include "logic_elapsed_time_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            void elapsed_time(const float &deltaTime,
                rtype::engine::Registry &,
                rtype::utils::hybrid_array<rtype::engine::component::elapsed_time> &eTimes)
            {
                for (auto &&[eTime] : rtype::Zipper(eTimes)) {
                    eTime.now += deltaTime;
                }
            }
        }
    }
}
