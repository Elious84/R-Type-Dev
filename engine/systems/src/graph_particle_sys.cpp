/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Particle Systems Implementation
*/

#include "graph_particle_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void particle_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::particle_emitter>& emitters
            ) {
                float deltaTime = GetFrameTime();
                size_t max_size = std::max(transforms.size(), emitters.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= emitters.size()) break;

                    auto& transform = transforms[i];
                    auto& emitter = emitters[i];

                    if (!transform || !emitter || !emitter->active) continue;

                    emitter->emissionTimer += deltaTime;

                    // Emit particles based on emission rate
                    float emissionInterval = 1.0f / emitter->emissionRate;
                    while (emitter->emissionTimer >= emissionInterval) {
                        emitter->emissionTimer -= emissionInterval;
                        // Particle emission logic would go here
                        // This is a simplified version - full implementation would spawn particle entities
                    }
                }
            }

            void trail_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::trail_renderer>& trails
            ) {
                size_t max_size = std::max(transforms.size(), trails.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= trails.size()) break;

                    auto& transform = transforms[i];
                    auto& trail = trails[i];

                    if (!transform || !trail || !trail->active) continue;

                    // Trail update logic
                    // Would store current position and render line segments between points
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
