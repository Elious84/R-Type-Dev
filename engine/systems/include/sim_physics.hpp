/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Physics
*/

#ifndef PHYSICS_HPP_
#define PHYSICS_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "sim_velocity.hpp"
#include "sim_position.hpp"
#include "sim_proposed_position.hpp"
#include "sim_collision.hpp"
#include "Zipper.hpp"

#define COMPONENT rtype::engine::component

namespace rtype::engine::system {
    void movement_system(const float &deltaTime,
        rtype::engine::Registry &registry,
        containers::hybrid_array<COMPONENT::position> &poss,
        containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
        containers::hybrid_array<COMPONENT::velocity> &vels
    );

    /**
    * @brief Updates entity positions based on their velocities.
    *
    * This system iterates over all entities that have both a
    * `position` and a `velocity` component. For each valid entity:
    *   - The position is incremented by the corresponding velocity
    *     values, effectively applying movement for the current frame.
    *
    * This system assumes a fixed timestep or that the velocity already
    * represents movement per update call.
    *
    * @param delataTime Reference to the time between two ticks
    * @param registry Reference to the ECS registry (kept to respect
    *        the system signature).
    * @param poss Hybrid array containing position components to update.
    * @param vels Hybrid array containing velocity components used to
    *        compute new positions.
    */
    void position_system(const float &deltaTime,
        rtype::engine::Registry &registry,
        containers::hybrid_array<COMPONENT::position> &poss,
        containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
        containers::hybrid_array<COMPONENT::collision> &cols
    );
}

#endif /* !PHYSICS_HPP_ */
