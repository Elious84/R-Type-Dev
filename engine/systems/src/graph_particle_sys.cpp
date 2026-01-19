/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Particle Systems Implementation
*/

#include "graph_particle_sys.hpp"
#include "Zipper.hpp"
#include <cmath>
#include <rlgl.h>

namespace rtype {
    namespace engine {
        namespace system {

            void particle_system(
                const float &deltaTime,
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::particle_emitter>& emitters
            ) {

                for (auto&& [transform, emitter] : rtype::Zipper(transforms, emitters)) {
                    if (!emitter.active) continue;

                    // Track emitter lifetime
                    emitter.aliveTime += deltaTime;

                    // Update existing particles (optimized)
                    size_t writeIdx = 0;
                    for (size_t readIdx = 0; readIdx < emitter.particles.size(); ++readIdx) {
                        auto& particle = emitter.particles[readIdx];

                        particle.age += deltaTime;

                        // Kill old particles
                        if (particle.age >= particle.lifetime) {
                            continue; // Skip, don't copy to write position
                        }

                        // Update physics
                        particle.velocity.x += emitter.gravity.x * deltaTime;
                        particle.velocity.y += emitter.gravity.y * deltaTime;
                        particle.position.x += particle.velocity.x * deltaTime;
                        particle.position.y += particle.velocity.y * deltaTime;

                        // Keep this particle (copy to write position if needed)
                        if (writeIdx != readIdx) {
                            emitter.particles[writeIdx] = particle;
                        }
                        ++writeIdx;
                    }

                    // Resize to remove dead particles (single operation)
                    emitter.particles.resize(writeIdx);

                    // Emit new particles
                    if (emitter.burst) {
                        // Burst mode: emit all at once
                        const int toEmit = emitter.maxParticles - emitter.particles.size();

                        // Reserve capacity to avoid reallocations
                        emitter.particles.reserve(emitter.particles.size() + toEmit);

                        // Pre-calculate common values
                        const Vector2 pos = transform.position;
                        const float invVariationScale = 0.01f; // 1/100

                        for (int i = 0; i < toEmit; i++) {
                            if (emitter.particles.size() >= (size_t)emitter.maxParticles) break;

                            component::particle p;
                            p.position = pos;

                            // Optimized random velocity
                            const float randX = (GetRandomValue(-100, 100) * invVariationScale);
                            const float randY = (GetRandomValue(-100, 100) * invVariationScale);
                            p.velocity = {
                                emitter.velocity.x + randX * emitter.velocityVariation.x,
                                emitter.velocity.y + randY * emitter.velocityVariation.y
                            };

                            p.lifetime = emitter.lifetime + (GetRandomValue(-100, 100) * invVariationScale) * emitter.lifetimeVariation;
                            p.age = 0.0f;
                            p.startColor = emitter.startColor;
                            p.endColor = emitter.endColor;
                            p.startSize = emitter.startSize;
                            p.endSize = emitter.endSize;
                            p.active = true;

                            emitter.particles.push_back(p);
                        }

                        emitter.burst = false;
                        // Don't set active = false! We need to keep updating existing particles
                        // oneShot just means "don't emit more particles", not "stop updating"
                    } else {
                        // Continuous mode: emit based on rate (optimized)
                        emitter.emissionTimer += deltaTime;
                        const float emissionInterval = 1.0f / emitter.emissionRate;

                        // Calculate how many particles to emit this frame
                        int particlesToEmit = 0;
                        while (emitter.emissionTimer >= emissionInterval &&
                               emitter.particles.size() < (size_t)emitter.maxParticles) {
                            emitter.emissionTimer -= emissionInterval;
                            particlesToEmit++;
                        }

                        if (particlesToEmit > 0) {
                            // Reserve capacity
                            emitter.particles.reserve(emitter.particles.size() + particlesToEmit);

                            // Pre-calculate common values
                            const Vector2 pos = transform.position;
                            const float invVariationScale = 0.01f;

                            for (int i = 0; i < particlesToEmit; i++) {
                                if (emitter.particles.size() >= (size_t)emitter.maxParticles) break;

                                component::particle p;
                                p.position = pos;

                                const float randX = (GetRandomValue(-100, 100) * invVariationScale);
                                const float randY = (GetRandomValue(-100, 100) * invVariationScale);
                                p.velocity = {
                                    emitter.velocity.x + randX * emitter.velocityVariation.x,
                                    emitter.velocity.y + randY * emitter.velocityVariation.y
                                };

                                p.lifetime = emitter.lifetime + (GetRandomValue(-100, 100) * invVariationScale) * emitter.lifetimeVariation;
                                p.age = 0.0f;
                                p.startColor = emitter.startColor;
                                p.endColor = emitter.endColor;
                                p.startSize = emitter.startSize;
                                p.endSize = emitter.endSize;
                                p.active = true;

                                emitter.particles.push_back(p);
                            }
                        }
                    }

                    // Clean up one-shot emitters
                    if (emitter.oneShot && !emitter.burst) {
                        // Calculate maximum possible particle lifetime
                        float maxLifetime = emitter.lifetime + emitter.lifetimeVariation;

                        // Force cleanup if emitter has been alive longer than max particle lifetime
                        // OR if all particles are naturally gone
                        if (emitter.aliveTime > maxLifetime || emitter.particles.empty()) {
                            TraceLog(LOG_INFO, "Marking one-shot emitter as inactive (aliveTime: %.2f, maxLifetime: %.2f, particles: %zu)",
                                    emitter.aliveTime, maxLifetime, emitter.particles.size());
                            emitter.active = false;  // Mark for cleanup
                        }
                    }
                }
            }

            void trail_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>& transforms,
                rtype::utils::hybrid_array<rtype::engine::component::trail_renderer>& trails
            ) {
                float deltaTime = GetFrameTime();

                for (auto&& [transform, trail] : rtype::Zipper(transforms, trails)) {
                    if (!trail.active) continue;

                    // Age existing points
                    for (auto& point : trail.points) {
                        point.age += deltaTime;
                    }

                    // Remove old points
                    while (!trail.points.empty() && trail.points.front().age >= trail.pointLifetime) {
                        trail.points.pop_front();
                    }

                    // Add new point if moved enough
                    bool shouldAdd = trail.points.empty();
                    if (!shouldAdd) {
                        Vector2 lastPos = trail.points.back().position;
                        float dist = std::sqrt(
                            (transform.position.x - lastPos.x) * (transform.position.x - lastPos.x) +
                            (transform.position.y - lastPos.y) * (transform.position.y - lastPos.y)
                        );
                        shouldAdd = dist >= trail.minDistance;
                    }

                    if (shouldAdd) {
                        component::trail_point point;
                        point.position = transform.position;
                        point.age = 0.0f;
                        trail.points.push_back(point);

                        // Limit number of points
                        while (trail.points.size() > (size_t)trail.maxPoints) {
                            trail.points.pop_front();
                        }
                    }
                }
            }

            void particle_render_system(
                const float&,
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>&,
                rtype::utils::hybrid_array<rtype::engine::component::particle_emitter>& emitters
            ) {
                for (auto&& emitter : emitters) {
                    if (!emitter) continue;

                    for (const auto& particle : emitter->particles) {
                        if (!particle.active) continue;

                        // Skip particles that have exceeded their lifetime
                        if (particle.age >= particle.lifetime) continue;

                        // Calculate interpolation factor
                        float t = particle.age / particle.lifetime;

                        // Interpolate color
                        Color color = {
                            (unsigned char)(particle.startColor.r + (particle.endColor.r - particle.startColor.r) * t),
                            (unsigned char)(particle.startColor.g + (particle.endColor.g - particle.startColor.g) * t),
                            (unsigned char)(particle.startColor.b + (particle.endColor.b - particle.startColor.b) * t),
                            (unsigned char)(particle.startColor.a + (particle.endColor.a - particle.startColor.a) * t)
                        };

                        // Interpolate size
                        float size = particle.startSize + (particle.endSize - particle.startSize) * t;

                        // Skip particles that are too small or invisible
                        if (size <= 0.0f || color.a == 0) continue;

                        // Draw particle based on emitter shape
                        switch (emitter->shape) {
                            case component::ParticleShape::CIRCLE:
                                DrawCircleV(particle.position, size, color);
                                break;

                            case component::ParticleShape::RECTANGLE:
                                DrawRectangle(
                                    (int)(particle.position.x - size),
                                    (int)(particle.position.y - size),
                                    (int)(size * 2),
                                    (int)(size * 2),
                                    color
                                );
                                break;

                            case component::ParticleShape::PIXEL:
                                DrawPixelV(particle.position, color);
                                break;

                            case component::ParticleShape::RING:
                                DrawCircleLines(
                                    (int)particle.position.x,
                                    (int)particle.position.y,
                                    size,
                                    color
                                );
                                break;

                            case component::ParticleShape::TRIANGLE: {
                                Vector2 p1 = {particle.position.x, particle.position.y - size};
                                Vector2 p2 = {particle.position.x - size, particle.position.y + size};
                                Vector2 p3 = {particle.position.x + size, particle.position.y + size};
                                DrawTriangle(p1, p2, p3, color);
                                break;
                            }
                        }
                    }
                }
            }

            void trail_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::transform2d>&,
                rtype::utils::hybrid_array<rtype::engine::component::trail_renderer>& trails
            ) {
                for (auto&& trail : trails) {
                    if (!trail || !trail->active || trail->points.size() < 2) continue;

                    // Draw trail as connected line segments
                    for (size_t i = 1; i < trail->points.size(); i++) {
                        const auto& p1 = trail->points[i - 1];
                        const auto& p2 = trail->points[i];

                        // Calculate fade based on age
                        float fade = 1.0f - (p1.age / trail->pointLifetime);

                        Color color = trail->color;
                        color.a = (unsigned char)(trail->color.a * fade);

                        // Draw line segment with thickness
                        DrawLineEx(p1.position, p2.position, trail->width, color);
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
