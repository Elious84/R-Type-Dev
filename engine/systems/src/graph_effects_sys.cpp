/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Visual Effects Systems Implementation
*/

#include "graph_effects_sys.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            void flash_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::flash>& flashes
            ) {
                float deltaTime = GetFrameTime();

                for (size_t i = 0; i < flashes.size(); i++) {
                    auto& flash = flashes[i];
                    if (!flash || !flash->active) continue;

                    flash->timer += deltaTime;
                    if (flash->timer >= flash->duration) {
                        flash->active = false;
                        flash->timer = 0.0f;
                    }
                }
            }

            void shake_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::transform2d>& transforms,
                rtype::engine::sparse_array<rtype::engine::component::shake>& shakes
            ) {
                float deltaTime = GetFrameTime();
                size_t max_size = std::max(transforms.size(), shakes.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= transforms.size() || i >= shakes.size()) break;

                    auto& transform = transforms[i];
                    auto& shake = shakes[i];

                    if (!transform || !shake || !shake->active) continue;

                    shake->timer += deltaTime;

                    if (shake->timer >= shake->duration) {
                        shake->active = false;
                        shake->timer = 0.0f;
                        shake->offset = {0.0f, 0.0f};
                    } else {
                        // Generate random shake offset
                        float intensity = 1.0f - (shake->timer / shake->duration);
                        shake->offset.x = (GetRandomValue(-100, 100) / 100.0f) * shake->amplitude * intensity;
                        shake->offset.y = (GetRandomValue(-100, 100) / 100.0f) * shake->amplitude * intensity;
                    }

                    transform->position.x += shake->offset.x;
                    transform->position.y += shake->offset.y;
                }
            }

            void alpha_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::sprite>& sprites,
                rtype::engine::sparse_array<rtype::engine::component::alpha>& alphas
            ) {
                size_t max_size = std::max(sprites.size(), alphas.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= sprites.size() || i >= alphas.size()) break;

                    auto& sprite = sprites[i];
                    auto& alpha = alphas[i];

                    if (!sprite || !alpha) continue;

                    // Apply opacity to sprite tint
                    sprite->tint.a = static_cast<unsigned char>(alpha->opacity * 255.0f);
                }
            }

            void flip_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::sprite>& sprites,
                rtype::engine::sparse_array<rtype::engine::component::flip>& flips
            ) {
                size_t max_size = std::max(sprites.size(), flips.size());

                for (size_t i = 0; i < max_size; i++) {
                    if (i >= sprites.size() || i >= flips.size()) break;

                    auto& sprite = sprites[i];
                    auto& flip = flips[i];

                    if (!sprite || !flip) continue;

                    // Apply flipping by inverting source rectangle dimensions
                    if (flip->horizontal) {
                        sprite->source.width = -std::abs(sprite->source.width);
                    } else {
                        sprite->source.width = std::abs(sprite->source.width);
                    }

                    if (flip->vertical) {
                        sprite->source.height = -std::abs(sprite->source.height);
                    } else {
                        sprite->source.height = std::abs(sprite->source.height);
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
