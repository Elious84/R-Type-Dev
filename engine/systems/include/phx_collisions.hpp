/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** phx_colissions
*/

#ifndef PHX_COLISSIONS_HPP_
#define PHX_COLISSIONS_HPP_

#include "Registry.hpp"
#include "phx_position.hpp"
#include "phx_layer.hpp"
#include "phx_mask.hpp"
#include "phx_rectangular_hitbox.hpp"
#include "phx_collision.hpp"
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
             * @param layers Sparse array of layer components used to organize
             *               entities into collision layers.
             * @param masks Sparse array of mask components defining which layers
             *              each entity can collide with.
             * @param cols Sparse array of collision components where detected
             *             collision results are stored.
             */
            void collision_system(const float &deltaTime,
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<COMPONENT::position> &poss,
                rtype::engine::sparse_array<COMPONENT::rectangular_hitbox> &hbs,
                rtype::engine::sparse_array<COMPONENT::layer> &layers,
                rtype::engine::sparse_array<COMPONENT::mask> &masks,
                rtype::engine::sparse_array<COMPONENT::collision> &cols
            );
        }
    }
}

#endif /* !PHX_COLISSIONS_HPP_ */
