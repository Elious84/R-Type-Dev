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
#include "Velocity.hpp"
#include "Position.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            void position_system(rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::position> &poss,
                rtype::engine::sparse_array<rtype::engine::component::velocity> &vels
            );
        }
    }
}

#endif /* !PHYSICS_HPP_ */
