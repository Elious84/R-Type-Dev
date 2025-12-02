/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main - Graphics Systems Test
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_layered_render.hpp"
#include "graph_animation_sys.hpp"
#include "graph_effects_sys.hpp"
#include "graph_particle_sys.hpp"
#include "graph_ui_sys.hpp"
#include "Zipper.hpp"
#include <iostream>
#include <cmath>
#include <vector>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    InitWindow(800, 600, "Graphics Systems Test");
    SetTargetFPS(240);

    rtype::engine::Registry registry;

    // Register all graphics components
    registry.registerComponent<COMPONENT::transform2d>();
    registry.registerComponent<COMPONENT::shape_renderer>();
    registry.registerComponent<COMPONENT::render_layer>();
    registry.registerComponent<COMPONENT::visible>();
    registry.registerComponent<COMPONENT::rotation_speed>();
    registry.registerComponent<COMPONENT::bobbing>();
    registry.registerComponent<COMPONENT::particle_emitter>();
    registry.registerComponent<COMPONENT::trail_renderer>();
    registry.registerComponent<COMPONENT::blink>();
    registry.registerComponent<COMPONENT::pulse>();
    registry.registerComponent<COMPONENT::color_cycle>();

    // Register only particle system (no other effects needed)
    registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYSTEM::particle_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::trail_renderer>(SYSTEM::trail_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::rotation_speed>(SYSTEM::rotation_speed_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::bobbing>(SYSTEM::bobbing_system);
    registry.addSystem<COMPONENT::visible, COMPONENT::blink>(SYSTEM::blink_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::pulse>(SYSTEM::pulse_system);
    registry.addSystem<COMPONENT::shape_renderer, COMPONENT::color_cycle>(SYSTEM::color_cycle_system);

    std::cout << "=== Graphics Systems Test ===" << std::endl;
    std::cout << "Testing: Layered rendering, rotation, bobbing, effects" << std::endl;

    // Layer 0: Background circle (blue)
    auto bg = registry.spawnEntity();
    registry.addComponent(bg, COMPONENT::transform2d{{400, 300}});
    registry.addComponent(bg, COMPONENT::shape_renderer::circle(100, BLUE));
    registry.addComponent(bg, COMPONENT::render_layer{0});
    registry.addComponent(bg, COMPONENT::visible{true});
    std::cout << "✓ Created background (Layer 0)" << std::endl;

    // Layer 1: Rotating square (green)
    auto rotating = registry.spawnEntity();
    auto& rotTransform = registry.addComponent(rotating, COMPONENT::transform2d{{300, 200}});
    rotTransform->origin = {30, 30}; // Rotate around center (half of 60x60)
    registry.addComponent(rotating, COMPONENT::shape_renderer{60, 60, GREEN});
    registry.addComponent(rotating, COMPONENT::render_layer{1});
    registry.addComponent(rotating, COMPONENT::visible{true});
    registry.addComponent(rotating, COMPONENT::rotation_speed{90.0f});
    std::cout << "✓ Created rotating square (Layer 1)" << std::endl;

    // Layer 1: Bobbing circle (yellow) with trail
    auto bobbing = registry.spawnEntity();
    registry.addComponent(bobbing, COMPONENT::transform2d{{500, 200}});
    registry.addComponent(bobbing, COMPONENT::shape_renderer::circle(30, YELLOW));
    registry.addComponent(bobbing, COMPONENT::render_layer{1});
    registry.addComponent(bobbing, COMPONENT::visible{true});
    registry.addComponent(bobbing, COMPONENT::bobbing{20.0f, 2.0f});
    auto& trail = registry.addComponent(bobbing, COMPONENT::trail_renderer{});
    trail->maxPoints = 25;
    trail->pointLifetime = 0.8f;
    trail->width = 3.0f;
    trail->color = YELLOW;
    trail->minDistance = 3.0f;
    std::cout << "✓ Created bobbing circle with trail (Layer 1)" << std::endl;

    // Layer 2: Foreground rectangle (red) - always on top
    auto fg = registry.spawnEntity();
    registry.addComponent(fg, COMPONENT::transform2d{{400, 400}});
    registry.addComponent(fg, COMPONENT::shape_renderer{80, 40, RED});
    registry.addComponent(fg, COMPONENT::render_layer{2});
    registry.addComponent(fg, COMPONENT::visible{true});
    std::cout << "✓ Created foreground rectangle (Layer 2)" << std::endl;

    // Layer 2: Semi-transparent circle (purple) - overlapping blue circle to show transparency
    auto transparent = registry.spawnEntity();
    registry.addComponent(transparent, COMPONENT::transform2d{{400, 300}}); // Same position as blue circle
    auto& shape = registry.addComponent(transparent, COMPONENT::shape_renderer::circle(60, PURPLE));
    shape->color.a = 128; // 50% transparent
    registry.addComponent(transparent, COMPONENT::render_layer{2});
    registry.addComponent(transparent, COMPONENT::visible{true});
    std::cout << "✓ Created transparent circle (Layer 2) - overlapping blue" << std::endl;

    // No continuous emitters - only burst explosions on key press

    std::cout << "\n=== Particle Burst Demo ===" << std::endl;
    std::cout << "Press B for EXPLOSION burst!" << std::endl;
    std::cout << "Press R for ENERGY burst!" << std::endl;
    std::cout << "Press ESC to exit" << std::endl;

    while (!WindowShouldClose()) {
        try {
        // Trigger explosion burst with B at mouse position
        if (IsKeyPressed(KEY_B)) {
            Vector2 mousePos = GetMousePosition();

            auto burst = registry.spawnEntity();
            registry.addComponent(burst, COMPONENT::transform2d{mousePos});
            auto& peBurst = registry.addComponent(burst, COMPONENT::particle_emitter{});
            peBurst->velocity = {0, 0};
            peBurst->velocityVariation = {250, 250};
            peBurst->gravity = {0, 150};
            peBurst->lifetime = 2.0f;  // Much longer
            peBurst->lifetimeVariation = 0.0f;
            peBurst->startColor = {255, 200, 50, 255};
            peBurst->endColor = {255, 50, 0, 180};  // Keep more alpha so they stay visible
            peBurst->startSize = 20.0f;  // Bigger
            peBurst->endSize = 8.0f;  // Don't shrink as much
            peBurst->maxParticles = 200;
            peBurst->shape = COMPONENT::ParticleShape::CIRCLE;
            peBurst->active = true;
            peBurst->burst = true;
            peBurst->oneShot = true;
        }

        // Trigger ring burst with R
        if (IsKeyPressed(KEY_R)) {
            Vector2 mousePos = GetMousePosition();

            auto burst = registry.spawnEntity();
            registry.addComponent(burst, COMPONENT::transform2d{mousePos});
            auto& peBurst = registry.addComponent(burst, COMPONENT::particle_emitter{});
            peBurst->velocity = {0, 0};
            peBurst->velocityVariation = {250, 250};  // More spread
            peBurst->gravity = {0, 80};  // Less gravity
            peBurst->lifetime = 2.0f;  // Longer lifetime
            peBurst->lifetimeVariation = 0.0f;
            peBurst->startColor = {100, 200, 255, 255};  // Bright cyan
            peBurst->endColor = {0, 100, 255, 0};  // Blue fade to transparent
            peBurst->startSize = 18.0f;  // Bigger rings
            peBurst->endSize = 4.0f;
            peBurst->maxParticles = 120;  // More particles
            peBurst->shape = COMPONENT::ParticleShape::RING;
            peBurst->active = true;
            peBurst->burst = true;
            peBurst->oneShot = true;
        }

        // Update systems
        registry.runSystems();

        // Clean up inactive one-shot emitters by removing their components
        auto& emitters = registry.getComponents<COMPONENT::particle_emitter>();
        auto& transforms = registry.getComponents<COMPONENT::transform2d>();
        for (size_t i = 0; i < emitters.size(); ++i) {
            if (emitters[i]) {
                if (emitters[i]->oneShot && !emitters[i]->active) {
                    std::cout << "Cleaning up emitter at index " << i
                              << " (particles: " << emitters[i]->particles.size() << ")" << std::endl;
                    emitters[i].reset();  // Remove particle_emitter component
                    if (i < transforms.size() && transforms[i]) {
                        transforms[i].reset();  // Remove transform component
                    }
                }
            }
        }

        // Render
        BeginDrawing();
        ClearBackground(DARKGRAY);

        // Render everything in correct order
        SYSTEM::render_all(registry);

        // Count active particles (only those that are alive and visible)
        auto& emittersForCount = registry.getComponents<COMPONENT::particle_emitter>();
        int totalParticles = 0;
        for (auto&& emitter : emittersForCount) {
            if (emitter) {
                for (const auto& particle : emitter->particles) {
                    if (particle.active && particle.age < particle.lifetime) {
                        totalParticles++;
                    }
                }
            }
        }

        // Draw UI text
        DrawText("Particle Burst Demo", 10, 10, 24, WHITE);
        DrawText(TextFormat("Active Particles: %d", totalParticles), 10, 40, 16, YELLOW);

        // Debug: Show emitter count
        int activeEmitters = 0;
        for (auto&& emitter : emittersForCount) {
            if (emitter && emitter->active) activeEmitters++;
        }
        DrawText(TextFormat("Active Emitters: %d", activeEmitters), 10, 60, 14, GRAY);

        DrawText("Press B for EXPLOSION!", 10, 90, 14, ORANGE);
        DrawText("Press R for ENERGY BURST!", 10, 110, 14, SKYBLUE);

        // Draw FPS
        DrawFPS(10, 550);

        EndDrawing();
        } catch (const std::bad_optional_access& e) {
            std::cerr << "ERROR: bad_optional_access caught! " << e.what() << std::endl;
            std::cerr << "This likely means accessing a component that doesn't exist" << std::endl;
            CloseWindow();
            return 1;
        }
    }

    CloseWindow();
    std::cout << "\n=== Test completed ===" << std::endl;
    return 0;
}

