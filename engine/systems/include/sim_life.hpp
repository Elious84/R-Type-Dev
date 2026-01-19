/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_life
*/

#ifndef SIM_LIFE_HPP_
#define SIM_LIFE_HPP_

#include "sim_health.hpp"
#include "sim_regen.hpp"
#include "sim_decay.hpp"
#include "Registry.hpp"
#include "Zipper.hpp"

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Updates health-related components such as regeneration and decay.
             *
             * This system processes all entities that have health-related components.
             * It applies regeneration, decay, and other health modifications based
             * on the elapsed time since the last update. Entities may gain or lose
             * health depending on the presence of `regen` or `decay` components.
             *
             * @param deltaTime  Time elapsed since the previous frame (in seconds).
             * @param registry   Reference to the ECS registry managing entities and components.
             * @param hps        Array of health components to update.
             * @param regens     Array of regeneration components that increment entity health.
             * @param decays     Array of decay components that reduce entity health over time.
             */
            void life_system(const float &deltaTime,
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<COMPONENT::health> &hps,
                rtype::utils::hybrid_array<COMPONENT::regen> &regens,
                rtype::utils::hybrid_array<COMPONENT::decay> &decays
            );
        }
    }
}

#endif /* !SIM_LIFE_HPP_ */
