/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Multi-Page Menu System Example
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "ui_menu.hpp"
#include "ui_menu_sys.hpp"
#include <raylib.h>
#include <iostream>
#include <vector>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

enum class GameState {
    MAIN_MENU,
    SETTINGS,
    PLAYING,
    PAUSED
};

GameState currentState = GameState::MAIN_MENU;

// Helper to hide/show entities
void setPageVisible(rtype::engine::Registry& registry, const std::vector<rtype::engine::Entity>& entities, bool visible) {
    auto& panels = registry.getComponents<COMPONENT::ui_panel>();
    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    auto& labels = registry.getComponents<COMPONENT::ui_label>();
    auto& sliders = registry.getComponents<COMPONENT::ui_slider>();
    auto& toggles = registry.getComponents<COMPONENT::ui_toggle>();

    for (const auto& entity : entities) {
        size_t id = entity.getId();
        if (panels[id]) panels[id]->visible = visible;
        if (buttons[id]) buttons[id]->visible = visible;
        if (labels[id]) labels[id]->visible = visible;
        if (sliders[id]) sliders[id]->visible = visible;
        if (toggles[id]) toggles[id]->visible = visible;
    }
}

int main() {
    InitWindow(800, 600, "Multi-Page Menu System");
    SetTargetFPS(60);

    rtype::engine::Registry registry;
    
    registry.registerComponent<COMPONENT::ui_panel>();
    registry.registerComponent<COMPONENT::ui_button>();
    registry.registerComponent<COMPONENT::ui_label>();
    registry.registerComponent<COMPONENT::ui_slider>();
    registry.registerComponent<COMPONENT::ui_toggle>();

    registry.addSystem<COMPONENT::ui_button>(SYSTEM::ui_button_interaction_system);
    registry.addSystem<COMPONENT::ui_slider>(SYSTEM::ui_slider_interaction_system);
    registry.addSystem<COMPONENT::ui_toggle>(SYSTEM::ui_toggle_interaction_system);

    // Track entities per page
    std::vector<rtype::engine::Entity> mainMenuEntities;
    std::vector<rtype::engine::Entity> settingsEntities;
    std::vector<rtype::engine::Entity> pauseEntities;

    // === MAIN MENU PAGE ===
    auto mainPanel = registry.spawnEntity();
    mainMenuEntities.push_back(mainPanel);
    registry.addComponent(mainPanel, COMPONENT::ui_panel{{250, 150, 300, 300}});

    auto mainTitle = registry.spawnEntity();
    mainMenuEntities.push_back(mainTitle);
    registry.addComponent(mainTitle, COMPONENT::ui_label{{320, 180}, "MAIN MENU", YELLOW, 30});

    auto playButton = registry.spawnEntity();
    mainMenuEntities.push_back(playButton);
    auto& playBtn = registry.addComponent(playButton, COMPONENT::ui_button{{300, 250, 200, 40}, "Play"});
    playBtn.onClick = [&]() {
        currentState = GameState::PLAYING;
        setPageVisible(registry, mainMenuEntities, false);
        std::cout << "Starting game..." << std::endl;
    };

    auto settingsButton = registry.spawnEntity();
    mainMenuEntities.push_back(settingsButton);
    auto& settingsBtn = registry.addComponent(settingsButton, COMPONENT::ui_button{{300, 310, 200, 40}, "Settings"});
    settingsBtn.onClick = [&]() {
        currentState = GameState::SETTINGS;
        setPageVisible(registry, mainMenuEntities, false);
        setPageVisible(registry, settingsEntities, true);
    };

    auto quitButton = registry.spawnEntity();
    mainMenuEntities.push_back(quitButton);
    auto& quitBtn = registry.addComponent(quitButton, COMPONENT::ui_button{{300, 370, 200, 40}, "Quit"});
    quitBtn.normalColor = {150, 50, 50, 255};
    quitBtn.onClick = []() { CloseWindow(); };

    // === SETTINGS PAGE ===
    auto settingsPanel = registry.spawnEntity();
    settingsEntities.push_back(settingsPanel);
    registry.addComponent(settingsPanel, COMPONENT::ui_panel{{200, 100, 400, 400}});

    auto settingsTitle = registry.spawnEntity();
    settingsEntities.push_back(settingsTitle);
    registry.addComponent(settingsTitle, COMPONENT::ui_label{{330, 120}, "SETTINGS", YELLOW, 30});

    auto volumeLabel = registry.spawnEntity();
    settingsEntities.push_back(volumeLabel);
    registry.addComponent(volumeLabel, COMPONENT::ui_label{{220, 180}, "Volume: 50", WHITE, 20});

    auto volumeSlider = registry.spawnEntity();
    settingsEntities.push_back(volumeSlider);
    auto& volSlider = registry.addComponent(volumeSlider, COMPONENT::ui_slider{{220, 210, 350, 15}, 0.0f, 100.0f, 50.0f});
    volSlider.onValueChanged = [&registry, volumeLabel](float value) {
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        if (labels[volumeLabel.getId()]) {
            labels[volumeLabel.getId()]->text = "Volume: " + std::to_string((int)value);
        }
    };

    auto fullscreenLabel = registry.spawnEntity();
    settingsEntities.push_back(fullscreenLabel);
    registry.addComponent(fullscreenLabel, COMPONENT::ui_label{{270, 260}, "Fullscreen", WHITE, 20});

    auto fullscreenToggle = registry.spawnEntity();
    settingsEntities.push_back(fullscreenToggle);
    registry.addComponent(fullscreenToggle, COMPONENT::ui_toggle{{220, 260, 40, 20}, false});

    auto settingsBackButton = registry.spawnEntity();
    settingsEntities.push_back(settingsBackButton);
    auto& settingsBackBtn = registry.addComponent(settingsBackButton, COMPONENT::ui_button{{300, 430, 200, 40}, "Back"});
    settingsBackBtn.onClick = [&]() {
        currentState = GameState::MAIN_MENU;
        setPageVisible(registry, settingsEntities, false);
        setPageVisible(registry, mainMenuEntities, true);
    };

    // === PAUSE MENU ===
    auto pausePanel = registry.spawnEntity();
    pauseEntities.push_back(pausePanel);
    registry.addComponent(pausePanel, COMPONENT::ui_panel{{250, 150, 300, 300}, {30, 30, 30, 200}});

    auto pauseTitle = registry.spawnEntity();
    pauseEntities.push_back(pauseTitle);
    registry.addComponent(pauseTitle, COMPONENT::ui_label{{340, 180}, "PAUSED", YELLOW, 30});

    auto resumeButton = registry.spawnEntity();
    pauseEntities.push_back(resumeButton);
    auto& resumeBtn = registry.addComponent(resumeButton, COMPONENT::ui_button{{300, 250, 200, 40}, "Resume"});
    resumeBtn.onClick = [&]() {
        currentState = GameState::PLAYING;
        setPageVisible(registry, pauseEntities, false);
    };

    auto pauseSettingsButton = registry.spawnEntity();
    pauseEntities.push_back(pauseSettingsButton);
    auto& pauseSettingsBtn = registry.addComponent(pauseSettingsButton, COMPONENT::ui_button{{300, 310, 200, 40}, "Settings"});
    pauseSettingsBtn.onClick = [&]() {
        currentState = GameState::SETTINGS;
        setPageVisible(registry, pauseEntities, false);
        setPageVisible(registry, settingsEntities, true);
    };

    auto mainMenuButton = registry.spawnEntity();
    pauseEntities.push_back(mainMenuButton);
    auto& mainMenuBtn = registry.addComponent(mainMenuButton, COMPONENT::ui_button{{300, 370, 200, 40}, "Main Menu"});
    mainMenuBtn.onClick = [&]() {
        currentState = GameState::MAIN_MENU;
        setPageVisible(registry, pauseEntities, false);
        setPageVisible(registry, mainMenuEntities, true);
    };

    // Initialize visibility
    setPageVisible(registry, mainMenuEntities, true);
    setPageVisible(registry, settingsEntities, false);
    setPageVisible(registry, pauseEntities, false);

    // Game loop
    while (!WindowShouldClose()) {
        // Handle ESC key for pause
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (currentState == GameState::PLAYING) {
                currentState = GameState::PAUSED;
                setPageVisible(registry, pauseEntities, true);
            } else if (currentState == GameState::PAUSED) {
                currentState = GameState::PLAYING;
                setPageVisible(registry, pauseEntities, false);
            }
        }

        registry.runSystems();

        BeginDrawing();
        ClearBackground({20, 20, 30, 255});

        // Draw game content when playing
        if (currentState == GameState::PLAYING) {
            DrawText("GAME RUNNING", 300, 250, 40, GREEN);
            DrawText("Press ESC to pause", 300, 300, 20, LIGHTGRAY);
        }

        SYSTEM::render_all_ui(registry);

        // Status display
        const char* stateText = "";
        switch (currentState) {
            case GameState::MAIN_MENU: stateText = "Main Menu"; break;
            case GameState::SETTINGS: stateText = "Settings"; break;
            case GameState::PLAYING: stateText = "Playing"; break;
            case GameState::PAUSED: stateText = "Paused"; break;
        }
        DrawText(TextFormat("State: %s", stateText), 10, 10, 20, LIGHTGRAY);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
