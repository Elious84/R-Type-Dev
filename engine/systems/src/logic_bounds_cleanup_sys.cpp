/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** logic_bounds_cleanup_sys
*/

#include "logic_bounds_cleanup_sys.hpp"

// Game world boundaries with padding for off-screen buffer
constexpr float MIN_X = -100.0f;
constexpr float MAX_X = 900.0f;
constexpr float MIN_Y = -100.0f;
constexpr float MAX_Y = 700.0f;

void rtype::engine::system::bounds_cleanup_system(
    const float&,
    rtype::engine::Registry& registry,
    containers::hybrid_array<rtype::engine::component::position>& positions
)
{
    for (auto&& [entityId, pos] : rtype::IndexedZipper(positions)) {
        // Check if entity is outside game bounds
        if (pos.x < MIN_X || pos.x > MAX_X || pos.y < MIN_Y || pos.y > MAX_Y) {
            // Kill the entity - safety net for scripts that forget to clean up
            registry.killEntity(registry.entityFromIndex(entityId));
        }
    }
}
