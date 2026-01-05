/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_bounds_cleanup_sys
*/

#ifndef LOGIC_BOUNDS_CLEANUP_SYS_HPP_
#define LOGIC_BOUNDS_CLEANUP_SYS_HPP_

#include "Registry.hpp"
#include "sim_position.hpp"
#include "HybridArray.hpp"
#include "Zipper.hpp"

namespace rtype::engine::system {
    /**
     * @brief Automatically kills entities that go outside game bounds
     *
     * This system acts as a safety net to prevent entity accumulation
     * when scripts fail to clean up off-screen entities.
     *
     * @param delta Time elapsed since last frame (unused)
     * @param registry The ECS registry
     * @param positions The hybrid array of position components
     */
    void bounds_cleanup_system(
        const float& delta,
        rtype::engine::Registry& registry,
        containers::hybrid_array<rtype::engine::component::position>& positions
    );
}

#endif /* !LOGIC_BOUNDS_CLEANUP_SYS_HPP_ */
