/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Example demonstrating layered rendering with visibility culling
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_layered_render.hpp"
#include "graph_camera_sys.hpp"
#include "graph_animation_sys.hpp"
#include <raylib.h>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    InitWindow(800, 600, "Layered Rendering Demo");
    SetTargetFPS(60);

    rtype::engine::Registry registry;

    // Register all components
    registry.registerComponent<COMPONENT::transform2d>();
    registry.registerComponent<COMPONENT::sprite>();
    registry.registerComponent<COMPONENT::shape_renderer>();
    registry.registerComponent<COMPONENT::render_layer>();
    registry.registerComponent<COMPONENT::visible>();
    registry.registerComponent<COMPONENT::animated_sprite>();
    registry.registerComponent<COMPONENT::rotation_speed>();

    // Register systems
    registry.addSystem<COMPONENT::transform2d, COMPONENT::rotation_speed>(SYSTEM::rotation_speed_system);

    // Create background (layer 0 - drawn first)
    auto bg = registry.spawnEntity();
    registry.addComponent(bg, COMPONENT::transform2d{{100, 100}});
    registry.addComponent(bg, COMPONENT::shape_renderer::circle(80, BLUE));
    registry.addComponent(bg, COMPONENT::render_layer{0});
    registry.addComponent(bg, COMPONENT::visible{true});

    // Create middle layer entity (layer 1)
    auto middle = registry.spawnEntity();
    registry.addComponent(middle, COMPONENT::transform2d{{150, 150}});
    registry.addComponent(middle, COMPONENT::shape_renderer{60, 60, GREEN});
    registry.addComponent(middle, COMPONENT::render_layer{1});
    registry.addComponent(middle, COMPONENT::visible{true});
    registry.addComponent(middle, COMPONENT::rotation_speed{45.0f});

    // Create foreground entity (layer 2 - drawn last, on top)
    auto fg = registry.spawnEntity();
    registry.addComponent(fg, COMPONENT::transform2d{{200, 200}});
    registry.addComponent(fg, COMPONENT::shape_renderer{40, 40, RED});
    registry.addComponent(fg, COMPONENT::render_layer{2});
    registry.addComponent(fg, COMPONENT::visible{true});

    // Create an invisible entity (won't be rendered)
    auto invisible = registry.spawnEntity();
    registry.addComponent(invisible, COMPONENT::transform2d{{300, 300}});
    registry.addComponent(invisible, COMPONENT::shape_renderer{50, 50, YELLOW});
    registry.addComponent(invisible, COMPONENT::render_layer{1});
    registry.addComponent(invisible, COMPONENT::visible{false});

    while (!WindowShouldClose()) {
        // Update systems
        registry.runSystems();

        // Render
        BeginDrawing();
        ClearBackground(RAYWHITE);

        // Use layered rendering system
        SYSTEM::layered_shape_render_system(registry);

        // Draw UI text
        DrawText("Layered Rendering Demo", 10, 10, 20, BLACK);
        DrawText("Blue (Layer 0) - Background", 10, 40, 16, BLUE);
        DrawText("Green (Layer 1) - Middle (rotating)", 10, 60, 16, GREEN);
        DrawText("Red (Layer 2) - Foreground", 10, 80, 16, RED);
        DrawText("Yellow is invisible", 10, 100, 16, GRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
