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
#include "phx_colision.hpp"
#include "Zipper.hpp"
#include <algorithm>

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        namespace system {
            void colision_system(rtype::engine::Registry& registry,
                rtype::engine::sparse_array<COMPONENT::position> &poss,
                rtype::engine::sparse_array<COMPONENT::rectangular_hitbox> &hbs,
                rtype::engine::sparse_array<COMPONENT::layer> &layers,
                rtype::engine::sparse_array<COMPONENT::mask> &masks,
                rtype::engine::sparse_array<COMPONENT::colision> &cols
            );
        }
    }
}

#endif /* !PHX_COLISSIONS_HPP_ */
