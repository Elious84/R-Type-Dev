/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "utl_controllable.hpp"
#include "phx_position.hpp"
#include "phx_velocity.hpp"
#include "utl_inputs.hpp"
#include "phx_physics.hpp"
#include "phx_colisions.hpp"
#include "graph.hpp"

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    // Setup raylib
    InitWindow(800, 600, "ECS Demo");
    SetTargetFPS(60);

    // Setup ECS
    rtype::engine::Registry registry;
    registry.registerComponent<COMPONENT::position>();
    registry.registerComponent<COMPONENT::velocity>();
    registry.registerComponent<COMPONENT::controllable>();
    registry.registerComponent<COMPONENT::colision>();
    registry.registerComponent<COMPONENT::layer>();
    registry.registerComponent<COMPONENT::mask>();
    registry.registerComponent<COMPONENT::rectangular_hitbox>();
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

    // Register systems
    registry.addSystem<COMPONENT::velocity, COMPONENT::controllable, COMPONENT::colision>(SYSTEM::control_system);
    registry.addSystem<COMPONENT::position, COMPONENT::velocity>(SYSTEM::position_system);
    registry.addSystem<COMPONENT::position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::colision>(SYSTEM::colision_system);
    registry.addSystem<COMPONENT::transform2d, COMPONENT::rotation_speed>(SYSTEM::rotation_speed_system);


    // Sync position to transform2d for rendering
    registry.addSystem<COMPONENT::position, COMPONENT::transform2d>(
        [](rtype::engine::Registry&,
           containers::hybrid_array<COMPONENT::position>& positions,
           containers::hybrid_array<COMPONENT::transform2d>& transforms) {
            for (size_t i = 0; i < positions.size() && i < transforms.size(); i++) {
                auto& pos = positions[i];
                auto& transform = transforms[i];
                if (pos && transform) {
                    transform->position.x = pos->x;
                    transform->position.y = pos->y;
                }
            }
        }
    );

    std::cout << "systems added" << std::endl;

    // Create player (controllable)
    rtype::engine::Entity player = registry.spawnEntity();
    registry.addComponent(player, COMPONENT::transform2d{{400, 300}});
    registry.addComponent(player, COMPONENT::position{400, 300});
    registry.addComponent(player, COMPONENT::velocity{0, 0});
    registry.addComponent(player, COMPONENT::shape_renderer{50.0f, 50.0f, GREEN});
    registry.addComponent(player, COMPONENT::render_layer{1});
    registry.addComponent(player, COMPONENT::visible{true});
    registry.addComponent(player, COMPONENT::controllable{200.0f});
    registry.addComponent(player, COMPONENT::colision{false, false, false, false});
    registry.addComponent(player, COMPONENT::rectangular_hitbox{50, 50});
    registry.addComponent(player, COMPONENT::layer{1});
    registry.addComponent(player, COMPONENT::mask{std::list<unsigned int>{2}});

    // Create static decorations
    for (int i = 0; i < 5; i++) {
        rtype::engine::Entity deco = registry.spawnEntity();
        registry.addComponent(deco, COMPONENT::transform2d{{100.0f + i * 150.0f, 100.0f}});
        registry.addComponent(deco, COMPONENT::position{100.0f + i * 150.0f, 100.0f});
        registry.addComponent(deco, COMPONENT::shape_renderer{30.0f, 30.0f, RED});
        registry.addComponent(deco, COMPONENT::render_layer{0});
        registry.addComponent(deco, COMPONENT::visible{true});
        registry.addComponent(deco, COMPONENT::rectangular_hitbox{30, 30});
        registry.addComponent(deco, COMPONENT::rotation_speed{90.0f});
        registry.addComponent(deco, COMPONENT::layer{2});
    }

    // Create moving enemies
    for (int i = 0; i < 3; i++) {
        rtype::engine::Entity enemy = registry.spawnEntity();
        registry.addComponent(enemy, COMPONENT::transform2d{{200.0f, 200.0f + i * 100.0f}});
        registry.addComponent(enemy, COMPONENT::position{200.0f, 200.0f + i * 100.0f});
        registry.addComponent(enemy, COMPONENT::velocity{50.0f + i * 25.0f, 0.0f});
        registry.addComponent(enemy, COMPONENT::shape_renderer{40.0f, 40.0f, YELLOW});
        registry.addComponent(enemy, COMPONENT::render_layer{1});
        registry.addComponent(enemy, COMPONENT::visible{true});
    }

    // Game loop
    while (!WindowShouldClose()) {
        // Update systems
        registry.runSystems();

        // Render
        BeginDrawing();
        ClearBackground(BLACK);
        SYSTEM::render_all(registry);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}