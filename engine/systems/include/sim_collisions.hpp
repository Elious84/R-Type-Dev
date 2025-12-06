/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_colissions
*/

#ifndef PHX_COLISSIONS_HPP_
#define PHX_COLISSIONS_HPP_

#include "Registry.hpp"
#include "sim_position.hpp"
#include "sim_layer.hpp"
#include "sim_mask.hpp"
#include "sim_rectangular_hitbox.hpp"
#include "sim_collision.hpp"
#include "Zipper.hpp"
#include <algorithm>

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Processes collision detection and updates collision components.
             *
             * This system iterates over all entities containing a position, hitbox,
             * layer, mask, and collision component. It checks for rectangular
             * axis-aligned bounding box (AABB) intersections between entities,
             * applies layer/mask filtering, and writes collision results into the
             * corresponding `collision` components.
             *
             * The system does not resolve movement; it only detects collisions
             * and reports which entities have collided.
             *
             * @param delataTime Reference to the time between two ticks
             * @param registry Reference to the ECS registry managing all entities.
             * @param poss Sparse array of position components for each entity.
             * @param hbs Sparse array of rectangular hitbox components used for
             *            collision bounds.
             * @param layers Hybrid array of layer components used to organize
             *               entities into collision layers.
             * @param masks Hybrid array of mask components defining which layers
             *              each entity can collide with.
             * @param cols Hybrid array of collision components where detected
             *             collision results are stored.
             */
            void collision_system(const float &deltaTime,
                rtype::engine::Registry& registry,
                containers::hybrid_array<COMPONENT::position> &poss,
                containers::hybrid_array<COMPONENT::rectangular_hitbox> &hbs,
                containers::hybrid_array<COMPONENT::layer> &layers,
                containers::hybrid_array<COMPONENT::mask> &masks,
                containers::hybrid_array<COMPONENT::collision> &cols
            );
        }
    }
}

#endif /* !PHX_COLISSIONS_HPP_ */
