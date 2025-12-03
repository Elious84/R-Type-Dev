/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Test new particle and effect systems
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_layered_render.hpp"
#include "graph_animation_sys.hpp"
#include "graph_effects_sys.hpp"
#include "graph_particle_sys.hpp"
#include <iostream>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    InitWindow(800, 600, "New Effects Test");
    SetTargetFPS(60);

    rtype::engine::Registry registry;

    // Register components
    registry.registerComponent<COMPONENT::transform2d>();
    registry.registerComponent<COMPONENT::shape_renderer>();
    registry.registerComponent<COMPONENT::render_layer>();
    registry.registerComponent<COMPONENT::visible>();
    registry.registerComponent<COMPONENT::particle_emitter>();
    registry.registerComponent<COMPONENT::trail_renderer>();
    registry.registerComponent<COMPONENT::blink>();
    registry.registerComponent<COMPONENT::pulse>();
    registry.registerComponent<COMPONENT::color_cycle>();

    // Register systems
    registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYSTEM::particle_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::trail_renderer>(SYSTEM::trail_system);
    registry.addSystem<COMPONENT::visible, COMPONENT::blink>(SYSTEM::blink_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::pulse>(SYSTEM::pulse_system);
    registry.addSystem<COMPONENT::shape_renderer, COMPONENT::color_cycle>(SYSTEM::color_cycle_system);

    std::cout << "=== New Effects Test ===" << std::endl;

    // 1. Particle emitter (continuous)
    auto emitter1 = registry.spawnEntity();
    registry.addComponent(emitter1, COMPONENT::transform2d{{200, 300}});
    auto& pe1 = registry.addComponent(emitter1, COMPONENT::particle_emitter{});
    pe1->velocity = {0, -50};
    pe1->velocityVariation = {30, 10};
    pe1->gravity = {0, 100};
    pe1->lifetime = 2.0f;
    pe1->startColor = ORANGE;
    pe1->endColor = {255, 0, 0, 0};
    pe1->startSize = 8.0f;
    pe1->endSize = 0.0f;
    pe1->emissionRate = 20.0f;
    pe1->maxParticles = 100;
    std::cout << "✓ Created continuous particle emitter" << std::endl;

    // 2. Trail renderer
    auto trail1 = registry.spawnEntity();
    auto& trailTransform = registry.addComponent(trail1, COMPONENT::transform2d{{400, 300}});
    auto& tr1 = registry.addComponent(trail1, COMPONENT::trail_renderer{});
    tr1->maxPoints = 30;
    tr1->pointLifetime = 1.0f;
    tr1->width = 4.0f;
    tr1->color = SKYBLUE;
    tr1->minDistance = 3.0f;
    std::cout << "✓ Created trail renderer" << std::endl;

    // 3. Blinking shape
    auto blinker = registry.spawnEntity();
    registry.addComponent(blinker, COMPONENT::transform2d{{600, 200}});
    registry.addComponent(blinker, COMPONENT::shape_renderer::circle(20, RED));
    registry.addComponent(blinker, COMPONENT::render_layer{1});
    registry.addComponent(blinker, COMPONENT::visible{true});
    registry.addComponent(blinker, COMPONENT::blink{0.2f, -1}); // Infinite blinks
    std::cout << "✓ Created blinking circle" << std::endl;

    // 4. Pulsing shape
    auto pulser = registry.spawnEntity();
    registry.addComponent(pulser, COMPONENT::transform2d{{200, 500}});
    registry.addComponent(pulser, COMPONENT::shape_renderer::circle(25, YELLOW));
    registry.addComponent(pulser, COMPONENT::render_layer{1});
    registry.addComponent(pulser, COMPONENT::visible{true});
    registry.addComponent(pulser, COMPONENT::pulse{0.7f, 1.3f, 3.0f});
    std::cout << "✓ Created pulsing circle" << std::endl;

    // 5. Color cycling shape
    auto cycler = registry.spawnEntity();
    registry.addComponent(cycler, COMPONENT::transform2d{{600, 500}});
    registry.addComponent(cycler, COMPONENT::shape_renderer{40, 40, RED});
    registry.addComponent(cycler, COMPONENT::render_layer{1});
    registry.addComponent(cycler, COMPONENT::visible{true});
    std::vector<Color> colors = {RED, ORANGE, YELLOW, GREEN, BLUE, PURPLE};
    registry.addComponent(cycler, COMPONENT::color_cycle{colors, 2.0f});
    std::cout << "✓ Created color cycling square" << std::endl;

    std::cout << "\n=== Controls ===" << std::endl;
    std::cout << "SPACE - Trigger particle burst" << std::endl;
    std::cout << "Arrow Keys - Move trail" << std::endl;
    std::cout << "ESC - Exit" << std::endl;

    float angle = 0.0f;

    while (!WindowShouldClose()) {
        float deltaTime = GetFrameTime();
        angle += deltaTime;

        // Move trail in circle
        trailTransform->position.x = 400 + std::cos(angle * 2.0f) * 100.0f;
        trailTransform->position.y = 300 + std::sin(angle * 2.0f) * 100.0f;

        // Trigger burst on SPACE
        if (IsKeyPressed(KEY_SPACE)) {
            auto burst = registry.spawnEntity();
            registry.addComponent(burst, COMPONENT::transform2d{{400, 300}});
            auto& peBurst = registry.addComponent(burst, COMPONENT::particle_emitter{});
            peBurst->velocity = {0, 0};
            peBurst->velocityVariation = {150, 150};
            peBurst->gravity = {0, 200};
            peBurst->lifetime = 1.5f;
            peBurst->startColor = WHITE;
            peBurst->endColor = {255, 100, 0, 0};
            peBurst->startSize = 12.0f;
            peBurst->endSize = 0.0f;
            peBurst->maxParticles = 50;
            peBurst->burst = true;
            peBurst->oneShot = true;
            peBurst->triggerBurst();
            std::cout << "💥 Burst triggered!" << std::endl;
        }

        // Update systems
        registry.runSystems();

        // Render
        BeginDrawing();
        ClearBackground(BLACK);

        // Render shapes
        SYSTEM::layered_shape_render_system(registry);

        // Render particles
        SYSTEM::particle_render_system(registry,
            registry.getComponents<COMPONENT::transform2d>(),
            registry.getComponents<COMPONENT::particle_emitter>());

        // Render trails
        SYSTEM::trail_render_system(registry,
            registry.getComponents<COMPONENT::transform2d>(),
            registry.getComponents<COMPONENT::trail_renderer>());

        // UI
        DrawText("New Effects Test", 10, 10, 20, WHITE);
        DrawText("Orange particles (left) - Continuous emitter", 10, 40, 14, ORANGE);
        DrawText("Blue trail (center) - Moving in circle", 10, 60, 14, SKYBLUE);
        DrawText("Red circle (top right) - Blinking", 10, 80, 14, RED);
        DrawText("Yellow circle (bottom left) - Pulsing", 10, 100, 14, YELLOW);
        DrawText("Rainbow square (bottom right) - Color cycling", 10, 120, 14, GREEN);
        DrawText("Press SPACE for explosion burst!", 10, 150, 14, WHITE);
        DrawFPS(10, 550);

        EndDrawing();
    }

    CloseWindow();
    std::cout << "\n=== Test completed ===" << std::endl;
    return 0;
}
