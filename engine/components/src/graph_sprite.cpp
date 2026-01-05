/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Sprite Components Implementation
**
** ECS ARCHITECTURE NOTES:
** =======================
** This file is now nearly empty because sprite components are pure data.
** All resource loading/unloading is handled by ResourceManager.
**
** The old implementation had:
** - Constructor loading textures (bad - side effects in data)
** - Destructor unloading textures (bad - RAII in components)
** - Move semantics complexity (bad - adds cognitive overhead)
**
** Now all that complexity lives in ResourceManager where it belongs.
** Components are just data - no behavior, no side effects.
*/

#include "graph_sprite.hpp"

// No implementation needed - all constructors are now inline in header
// and components are trivially copyable pure data structs.

namespace rtype {
    namespace engine {
        namespace component {

            // sprite, tiled_sprite, alpha, flip, visible, render_layer
            // are all pure data structs with inline constructors.
            // No implementation needed here.

        } // namespace component
    } // namespace engine
} // namespace rtype
