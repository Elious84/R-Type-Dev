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
#include "sim_circular_hitbox.hpp"
#include "sim_collision.hpp"
#include "sim_proposed_position.hpp"
#include "sim_trigger.hpp"
#include "sim_static_body.hpp"
#include "Zipper.hpp"
#include "Utils.hpp"
#include "Events.hpp"

#include <algorithm>
#include <cmath>

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Processes collisions between entities in the ECS.
             *
             * This system checks for potential collisions between all entities that have
             * position, proposed_position, hitbox, layer, mask, and collision components.
             * It computes the time of impact (TOI) for each collision, determines the
             * collision axis, and updates the collision component for each entity.
             *
             * @param deltaTime The time elapsed since the last frame (currently unused,
             *                  but can be used for velocity-based collision calculations).
             * @param registry  Reference to the entity-component registry.
             * @param poss      Array of current positions for all entities.
             * @param pPoss     Array of proposed positions for all entities (movement intent).
             * @param hbs       Array of rectangular hitboxes for all entities.
             * @param layers    Array of layers for all entities (used for collision filtering).
             * @param masks     Array of collision masks for all entities (used for filtering).
             * @param cols      Array of collision components for all entities (stores TOI
             *                  and collision normals).
             *
             * @note The collision system uses axis-aligned bounding box (AABB) sweep tests
             *       and layer/mask filtering. After processing, each entity's collision
             *       component contains the earliest collision time (toi) and the collision
             *       normal for the first collision encountered.
             */
            void collision_system(const float &deltaTime,
                rtype::engine::Registry &registry,
                const rtype::utils::hybrid_array<COMPONENT::position> &poss,
                const rtype::utils::hybrid_array<COMPONENT::proposed_position> &pPoss,
                const rtype::utils::hybrid_array<COMPONENT::rectangular_hitbox> &hbs,
                const rtype::utils::hybrid_array<COMPONENT::layer> &layers,
                const rtype::utils::hybrid_array<COMPONENT::mask> &masks,
                rtype::utils::hybrid_array<COMPONENT::collision> &cols
            );

            /**
             * @brief Processes circular collisions between entities in the ECS.
             *
             * This system checks for potential collisions between all entities that have
             * position, proposed_position, circular_hitbox, layer, mask, and collision components.
             * It uses circle-circle collision detection and resolves collisions by stopping
             * entities at the point of contact.
             *
             * @param deltaTime The time elapsed since the last frame.
             * @param registry  Reference to the entity-component registry.
             * @param poss      Array of current positions for all entities.
             * @param pPoss     Array of proposed positions for all entities (movement intent).
             * @param hbs       Array of circular hitboxes for all entities.
             * @param layers    Array of layers for all entities (used for collision filtering).
             * @param masks     Array of collision masks for all entities (used for filtering).
             * @param cols      Array of collision components for all entities.
             */
            void circular_collision_system(const float &deltaTime,
                rtype::engine::Registry &registry,
                const rtype::utils::hybrid_array<COMPONENT::position> &poss,
                const rtype::utils::hybrid_array<COMPONENT::proposed_position> &pPoss,
                const rtype::utils::hybrid_array<COMPONENT::circular_hitbox> &hbs,
                const rtype::utils::hybrid_array<COMPONENT::layer> &layers,
                const rtype::utils::hybrid_array<COMPONENT::mask> &masks,
                rtype::utils::hybrid_array<COMPONENT::collision> &cols
            );
        }
    }
}

#endif /* !PHX_COLISSIONS_HPP_ */
