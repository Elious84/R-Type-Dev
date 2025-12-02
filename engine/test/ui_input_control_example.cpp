/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Input Control Systems Example
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "ui_menu.hpp"
#include "ui_menu_sys.hpp"
#include "ui_input.hpp"
#include "ui_input_sys.hpp"
#include <raylib.h>
#include <iostream>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    InitWindow(800, 600, "UI Input Control Example");
    SetTargetFPS(60);

    rtype::engine::Registry registry;
    
    // Register components
    registry.registerComponent<COMPONENT::ui_panel>();
    registry.registerComponent<COMPONENT::ui_button>();
    registry.registerComponent<COMPONENT::ui_label>();
    registry.registerComponent<COMPONENT::ui_focus>();
    registry.registerComponent<COMPONENT::input_context>();
    registry.registerComponent<COMPONENT::hotkey>();
    registry.registerComponent<COMPONENT::ui_cursor>();

    // Register systems
    registry.addSystem<COMPONENT::ui_button>(SYSTEM::ui_button_interaction_system);
    registry.addSystem<COMPONENT::ui_focus, COMPONENT::ui_button>(SYSTEM::ui_focus_navigation_system);
    registry.addSystem<COMPONENT::input_context>(SYSTEM::input_context_system);
    registry.addSystem<COMPONENT::hotkey>(SYSTEM::hotkey_system);
    registry.addSystem<COMPONENT::ui_cursor, COMPONENT::ui_button>(SYSTEM::ui_cursor_system);

    // Create input context manager
    auto contextManager = registry.spawnEntity();
    auto& ctx = registry.addComponent(contextManager, COMPONENT::input_context{
        COMPONENT::input_context::Context::UI_MENU
    });

    // Create cursor
    auto cursorEntity = registry.spawnEntity();
    registry.addComponent(cursorEntity, COMPONENT::ui_cursor{});

    // Create menu panel
    auto panel = registry.spawnEntity();
    registry.addComponent(panel, COMPONENT::ui_panel{{250, 150, 300, 350}});

    // Title
    auto title = registry.spawnEntity();
    registry.addComponent(title, COMPONENT::ui_label{{300, 170}, "KEYBOARD NAVIGATION", YELLOW, 20});

    // Instructions
    auto instructions = registry.spawnEntity();
    registry.addComponent(instructions, COMPONENT::ui_label{
        {260, 210}, "Use TAB or Arrow Keys", LIGHTGRAY, 16
    });

    auto instructions2 = registry.spawnEntity();
    registry.addComponent(instructions2, COMPONENT::ui_label{
        {260, 230}, "Press ENTER or SPACE to activate", LIGHTGRAY, 16
    });

    // Create focusable buttons
    std::vector<rtype::engine::Entity> buttons;
    const char* buttonLabels[] = {"Button 1", "Button 2", "Button 3", "Button 4"};
    
    for (int i = 0; i < 4; i++) {
        auto button = registry.spawnEntity();
        buttons.push_back(button);

        auto& btn = registry.addComponent(button, COMPONENT::ui_button{
            {300, 270.0f + i * 50.0f, 200, 40},
            buttonLabels[i]
        });
        
        btn.onClick = [i]() {
            std::cout << "Button " << (i + 1) << " clicked!" << std::endl;
        };

        // Add focus component
        auto& focus = registry.addComponent(button, COMPONENT::ui_focus{i == 0, i});
    }

    // Create hotkeys
    auto hotkeyF1 = registry.spawnEntity();
    auto& hk1 = registry.addComponent(hotkeyF1, COMPONENT::hotkey{KEY_F1});
    hk1.onPressed = []() {
        std::cout << "F1 pressed - Help!" << std::endl;
    };

    auto hotkeyCtrlS = registry.spawnEntity();
    auto& hk2 = registry.addComponent(hotkeyCtrlS, COMPONENT::hotkey{KEY_S});
    hk2.requireCtrl = true;
    hk2.onPressed = []() {
        std::cout << "Ctrl+S pressed - Save!" << std::endl;
    };

    auto hotkeyEsc = registry.spawnEntity();
    auto& hk3 = registry.addComponent(hotkeyEsc, COMPONENT::hotkey{KEY_ESCAPE});
    hk3.onPressed = []() {
        std::cout << "ESC pressed - Back!" << std::endl;
    };

    // Hotkey labels
    auto hotkeyLabel = registry.spawnEntity();
    registry.addComponent(hotkeyLabel, COMPONENT::ui_label{
        {260, 480}, "Hotkeys: F1=Help, Ctrl+S=Save, ESC=Back", GRAY, 14
    });

    // Game loop
    while (!WindowShouldClose()) {
        // Update systems
        registry.runSystems();

        // Render
        BeginDrawing();
        ClearBackground({20, 20, 30, 255});

        // Render UI
        SYSTEM::render_all_ui(registry);

        // Draw focus indicator
        auto& focuses = registry.getComponents<COMPONENT::ui_focus>();
        auto& buttonComps = registry.getComponents<COMPONENT::ui_button>();
        
        for (size_t i = 0; i < focuses.size(); i++) {
            if (focuses[i] && focuses[i]->hasFocus && buttonComps[i]) {
                Rectangle bounds = buttonComps[i]->bounds;
                DrawRectangleLinesEx({
                    bounds.x - 4, bounds.y - 4,
                    bounds.width + 8, bounds.height + 8
                }, 3.0f, YELLOW);
            }
        }

        // Status display
        DrawText("UI Input Control Demo", 10, 10, 20, LIGHTGRAY);
        DrawText("Mouse cursor changes on hover", 10, 35, 16, GRAY);
        
        // Show current context
        const char* contextText = "Context: UI Menu";
        DrawText(contextText, 10, 560, 16, GREEN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
