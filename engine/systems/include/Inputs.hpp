/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Inputs
*/

#ifndef INPUTS_HPP_
#define INPUTS_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "Velocity.hpp"
#include "Controllable.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            void control_system(rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::velocity> &vels,
                rtype::engine::sparse_array<rtype::engine::component::controllable> &ctrls);
        }
    }
}

#endif /* !INPUTS_HPP_ */
