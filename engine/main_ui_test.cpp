/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Comprehensive UI Menu and Input Control Test
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "ui_menu.hpp"
#include "ui_menu_sys.hpp"
#include "ui_input.hpp"
#include "ui_input_sys.hpp"
#include <raylib.h>
#include <iostream>
#include <vector>
#include <string>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

// Game state
enum class GameState {
    MAIN_MENU,
    SETTINGS,
    PLAYING,
    PAUSED
};

GameState currentState = GameState::MAIN_MENU;
bool shouldQuit = false;

// Settings
struct Settings {
    float masterVolume = 75.0f;
    float musicVolume = 60.0f;
    float sfxVolume = 80.0f;
    bool fullscreen = false;
    bool vsync = true;
    bool showFPS = true;
} settings;

// Helper to show/hide page entities
void setPageVisible(rtype::engine::Registry &registry,
                     const std::vector<rtype::engine::Entity>& entities,
                     bool visible) {
    auto& panels = registry.getComponents<COMPONENT::ui_panel>();
    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    auto& labels = registry.getComponents<COMPONENT::ui_label>();
    auto& sliders = registry.getComponents<COMPONENT::ui_slider>();
    auto& toggles = registry.getComponents<COMPONENT::ui_toggle>();
    auto& focuses = registry.getComponents<COMPONENT::ui_focus>();

    for (const auto& entity : entities) {
        size_t id = static_cast<size_t>(entity);
        if (panels[id]) (*panels[id]).visible = visible;
        if (buttons[id]) (*buttons[id]).visible = visible;
        if (labels[id]) (*labels[id]).visible = visible;
        if (sliders[id]) (*sliders[id]).visible = visible;
        if (toggles[id]) (*toggles[id]).visible = visible;
        if (focuses[id]) (*focuses[id]).canReceiveFocus = visible;
    }
}

int main() {
    // Initialize window
    InitWindow(1024, 768, "UI Menu & Input Control - Complete Test");
    SetTargetFPS(60);

    // Setup ECS
    rtype::engine::Registry registry;

    // Register all UI components
    registry.registerComponent<COMPONENT::ui_panel>();
    registry.registerComponent<COMPONENT::ui_button>();
    registry.registerComponent<COMPONENT::ui_label>();
    registry.registerComponent<COMPONENT::ui_slider>();
    registry.registerComponent<COMPONENT::ui_toggle>();
    registry.registerComponent<COMPONENT::ui_focus>();
    registry.registerComponent<COMPONENT::input_context>();
    registry.registerComponent<COMPONENT::hotkey>();
    registry.registerComponent<COMPONENT::ui_cursor>();

    // System type
    const unsigned int UI_SYSTEM = 0;

    // Register all systems (wrapped to match deltaTime signature)
    registry.addSystem<COMPONENT::ui_button>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& buttons) { SYSTEM::ui_button_interaction_system(reg, buttons); });
    registry.addSystem<COMPONENT::ui_slider>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& sliders) { SYSTEM::ui_slider_interaction_system(reg, sliders); });
    registry.addSystem<COMPONENT::ui_toggle>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& toggles) { SYSTEM::ui_toggle_interaction_system(reg, toggles); });
    registry.addSystem<COMPONENT::ui_focus, COMPONENT::ui_button>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& focuses, auto& buttons) { SYSTEM::ui_focus_navigation_system(reg, focuses, buttons); });
    registry.addSystem<COMPONENT::input_context>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& contexts) { SYSTEM::input_context_system(reg, contexts); });
    registry.addSystem<COMPONENT::hotkey>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& hotkeys) { SYSTEM::hotkey_system(reg, hotkeys); });
    registry.addSystem<COMPONENT::ui_cursor, COMPONENT::ui_button>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& cursors, auto& buttons) { SYSTEM::ui_cursor_system(reg, cursors, buttons); });

    // Create input context manager
    auto contextManager = registry.spawnEntity();
    registry.addComponent(contextManager, COMPONENT::input_context{
        COMPONENT::input_context::Context::UI_MENU
    });

    // Create cursor
    auto cursorEntity = registry.spawnEntity();
    registry.addComponent(cursorEntity, COMPONENT::ui_cursor{});

    // Track entities per page
    std::vector<rtype::engine::Entity> mainMenuEntities;
    std::vector<rtype::engine::Entity> settingsEntities;
    std::vector<rtype::engine::Entity> pauseEntities;

    // ========== MAIN MENU PAGE ==========
    auto mainPanel = registry.spawnEntity();
    mainMenuEntities.push_back(mainPanel);
    registry.addComponent(mainPanel, COMPONENT::ui_panel{
        {312, 200, 400, 400},
        {20, 20, 40, 230},
        {100, 200, 255, 255},
        3.0f
    });

    auto mainTitle = registry.spawnEntity();
    mainMenuEntities.push_back(mainTitle);
    registry.addComponent(mainTitle, COMPONENT::ui_label{
        {400, 230}, "MAIN MENU", {255, 200, 100, 255}, 36
    });

    auto mainSubtitle = registry.spawnEntity();
    mainMenuEntities.push_back(mainSubtitle);
    registry.addComponent(mainSubtitle, COMPONENT::ui_label{
        {360, 270}, "UI & Input Test Demo", LIGHTGRAY, 18
    });

    // Play button
    auto playButton = registry.spawnEntity();
    mainMenuEntities.push_back(playButton);
    registry.addComponent(playButton, COMPONENT::ui_button{
        {362, 320, 300, 50}, "Play Game"
    });
    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    auto& playBtn = *buttons[static_cast<size_t>(playButton)];
    playBtn.normalColor = {50, 150, 50, 255};
    playBtn.hoverColor = {70, 180, 70, 255};
    playBtn.pressedColor = {30, 120, 30, 255};
    playBtn.fontSize = 24;
    playBtn.onClick = [&]() {
        std::cout << "Starting game..." << std::endl;
        currentState = GameState::PLAYING;
        auto& contexts = registry.getComponents<COMPONENT::input_context>();
        (*contexts[static_cast<size_t>(contextManager)]).currentContext = COMPONENT::input_context::Context::GAMEPLAY;
        setPageVisible(registry, mainMenuEntities, false);
    };
    registry.addComponent(playButton, COMPONENT::ui_focus{true, 0});

    // Settings button
    auto settingsButton = registry.spawnEntity();
    mainMenuEntities.push_back(settingsButton);
    registry.addComponent(settingsButton, COMPONENT::ui_button{
        {362, 390, 300, 50}, "Settings"
    });
    auto& settingsBtn = *buttons[static_cast<size_t>(settingsButton)];
    settingsBtn.normalColor = {50, 100, 200, 255};
    settingsBtn.hoverColor = {70, 120, 220, 255};
    settingsBtn.pressedColor = {30, 80, 180, 255};
    settingsBtn.fontSize = 24;
    settingsBtn.onClick = [&]() {
        std::cout << "Opening settings..." << std::endl;
        currentState = GameState::SETTINGS;
        setPageVisible(registry, mainMenuEntities, false);
        setPageVisible(registry, settingsEntities, true);
    };
    registry.addComponent(settingsButton, COMPONENT::ui_focus{false, 1});

    // Quit button
    auto quitButton = registry.spawnEntity();
    mainMenuEntities.push_back(quitButton);
    registry.addComponent(quitButton, COMPONENT::ui_button{
        {362, 460, 300, 50}, "Quit"
    });
    auto& quitBtn = *buttons[static_cast<size_t>(quitButton)];
    quitBtn.normalColor = {200, 50, 50, 255};
    quitBtn.hoverColor = {220, 70, 70, 255};
    quitBtn.pressedColor = {180, 30, 30, 255};
    quitBtn.fontSize = 24;
    quitBtn.onClick = []() {
        std::cout << "Quitting..." << std::endl;
        shouldQuit = true;
    };
    registry.addComponent(quitButton, COMPONENT::ui_focus{false, 2});

    auto mainHint = registry.spawnEntity();
    mainMenuEntities.push_back(mainHint);
    registry.addComponent(mainHint, COMPONENT::ui_label{
        {330, 540}, "Use TAB/Arrows + ENTER or Mouse", GRAY, 16
    });

    // ========== SETTINGS PAGE ==========
    auto settingsPanel = registry.spawnEntity();
    settingsEntities.push_back(settingsPanel);
    registry.addComponent(settingsPanel, COMPONENT::ui_panel{
        {212, 100, 600, 550},
        {20, 20, 40, 230},
        {100, 200, 255, 255},
        3.0f
    });

    auto settingsTitle = registry.spawnEntity();
    settingsEntities.push_back(settingsTitle);
    registry.addComponent(settingsTitle, COMPONENT::ui_label{
        {440, 130}, "SETTINGS", {255, 200, 100, 255}, 36
    });

    // Audio section
    auto audioLabel = registry.spawnEntity();
    settingsEntities.push_back(audioLabel);
    registry.addComponent(audioLabel, COMPONENT::ui_label{
        {240, 190}, "AUDIO", SKYBLUE, 24
    });

    // Master volume
    auto masterVolLabel = registry.spawnEntity();
    settingsEntities.push_back(masterVolLabel);
    registry.addComponent(masterVolLabel, COMPONENT::ui_label{
        {240, 230}, "Master Volume: " + std::to_string((int)settings.masterVolume), WHITE, 18
    });

    auto masterVolSlider = registry.spawnEntity();
    settingsEntities.push_back(masterVolSlider);
    registry.addComponent(masterVolSlider, COMPONENT::ui_slider{
        {240, 255, 530, 15}, 0.0f, 100.0f, settings.masterVolume
    });
    auto& sliders = registry.getComponents<COMPONENT::ui_slider>();
    (*sliders[static_cast<size_t>(masterVolSlider)]).onValueChanged = [&registry, masterVolLabel](float value) {
        settings.masterVolume = value;
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        size_t labelId = static_cast<size_t>(masterVolLabel);
        if (labels[labelId]) {
            (*labels[labelId]).text = "Master Volume: " + std::to_string((int)value);
        }
    };

    // Music volume
    auto musicVolLabel = registry.spawnEntity();
    settingsEntities.push_back(musicVolLabel);
    registry.addComponent(musicVolLabel, COMPONENT::ui_label{
        {240, 290}, "Music Volume: " + std::to_string((int)settings.musicVolume), WHITE, 18
    });

    auto musicVolSlider = registry.spawnEntity();
    settingsEntities.push_back(musicVolSlider);
    registry.addComponent(musicVolSlider, COMPONENT::ui_slider{
        {240, 315, 530, 15}, 0.0f, 100.0f, settings.musicVolume
    });
    (*sliders[static_cast<size_t>(musicVolSlider)]).onValueChanged = [&registry, musicVolLabel](float value) {
        settings.musicVolume = value;
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        size_t labelId = static_cast<size_t>(musicVolLabel);
        if (labels[labelId]) {
            (*labels[labelId]).text = "Music Volume: " + std::to_string((int)value);
        }
    };

    // SFX volume
    auto sfxVolLabel = registry.spawnEntity();
    settingsEntities.push_back(sfxVolLabel);
    registry.addComponent(sfxVolLabel, COMPONENT::ui_label{
        {240, 350}, "SFX Volume: " + std::to_string((int)settings.sfxVolume), WHITE, 18
    });

    auto sfxVolSlider = registry.spawnEntity();
    settingsEntities.push_back(sfxVolSlider);
    registry.addComponent(sfxVolSlider, COMPONENT::ui_slider{
        {240, 375, 530, 15}, 0.0f, 100.0f, settings.sfxVolume
    });
    (*sliders[static_cast<size_t>(sfxVolSlider)]).onValueChanged = [&registry, sfxVolLabel](float value) {
        settings.sfxVolume = value;
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        size_t labelId = static_cast<size_t>(sfxVolLabel);
        if (labels[labelId]) {
            (*labels[labelId]).text = "SFX Volume: " + std::to_string((int)value);
        }
    };

    // Graphics section
    auto graphicsLabel = registry.spawnEntity();
    settingsEntities.push_back(graphicsLabel);
    registry.addComponent(graphicsLabel, COMPONENT::ui_label{
        {240, 420}, "GRAPHICS", SKYBLUE, 24
    });

    // Fullscreen toggle
    auto fullscreenLabel = registry.spawnEntity();
    settingsEntities.push_back(fullscreenLabel);
    registry.addComponent(fullscreenLabel, COMPONENT::ui_label{
        {290, 465}, "Fullscreen", WHITE, 18
    });

    auto fullscreenToggle = registry.spawnEntity();
    settingsEntities.push_back(fullscreenToggle);
    registry.addComponent(fullscreenToggle, COMPONENT::ui_toggle{
        {240, 465, 40, 20}, settings.fullscreen
    });
    auto& toggles = registry.getComponents<COMPONENT::ui_toggle>();
    (*toggles[static_cast<size_t>(fullscreenToggle)]).onToggle = [](bool state) {
        settings.fullscreen = state;
        std::cout << "Fullscreen: " << (state ? "ON" : "OFF") << std::endl;
    };

    // VSync toggle
    auto vsyncLabel = registry.spawnEntity();
    settingsEntities.push_back(vsyncLabel);
    registry.addComponent(vsyncLabel, COMPONENT::ui_label{
        {290, 500}, "VSync", WHITE, 18
    });

    auto vsyncToggle = registry.spawnEntity();
    settingsEntities.push_back(vsyncToggle);
    registry.addComponent(vsyncToggle, COMPONENT::ui_toggle{
        {240, 500, 40, 20}, settings.vsync
    });
    (*toggles[static_cast<size_t>(vsyncToggle)]).onToggle = [](bool state) {
        settings.vsync = state;
        std::cout << "VSync: " << (state ? "ON" : "OFF") << std::endl;
    };

    // Show FPS toggle
    auto fpsLabel = registry.spawnEntity();
    settingsEntities.push_back(fpsLabel);
    registry.addComponent(fpsLabel, COMPONENT::ui_label{
        {290, 535}, "Show FPS", WHITE, 18
    });

    auto fpsToggle = registry.spawnEntity();
    settingsEntities.push_back(fpsToggle);
    registry.addComponent(fpsToggle, COMPONENT::ui_toggle{
        {240, 535, 40, 20}, settings.showFPS
    });
    (*toggles[static_cast<size_t>(fpsToggle)]).onToggle = [](bool state) {
        settings.showFPS = state;
        std::cout << "Show FPS: " << (state ? "ON" : "OFF") << std::endl;
    };

    // Apply button
    auto applyButton = registry.spawnEntity();
    settingsEntities.push_back(applyButton);
    registry.addComponent(applyButton, COMPONENT::ui_button{
        {262, 590, 200, 40}, "Apply"
    });
    auto& applyBtn = *buttons[static_cast<size_t>(applyButton)];
    applyBtn.normalColor = {50, 150, 50, 255};
    applyBtn.hoverColor = {70, 170, 70, 255};
    applyBtn.pressedColor = {30, 130, 30, 255};
    applyBtn.onClick = []() {
        std::cout << "\n=== Settings Applied ===" << std::endl;
        std::cout << "Master Volume: " << settings.masterVolume << std::endl;
        std::cout << "Music Volume: " << settings.musicVolume << std::endl;
        std::cout << "SFX Volume: " << settings.sfxVolume << std::endl;
        std::cout << "Fullscreen: " << (settings.fullscreen ? "ON" : "OFF") << std::endl;
        std::cout << "VSync: " << (settings.vsync ? "ON" : "OFF") << std::endl;
        std::cout << "Show FPS: " << (settings.showFPS ? "ON" : "OFF") << std::endl;
    };
    registry.addComponent(applyButton, COMPONENT::ui_focus{false, 10});

    // Back button
    auto settingsBackButton = registry.spawnEntity();
    settingsEntities.push_back(settingsBackButton);
    registry.addComponent(settingsBackButton, COMPONENT::ui_button{
        {482, 590, 200, 40}, "Back"
    });
    auto& settingsBackBtn = *buttons[static_cast<size_t>(settingsBackButton)];
    settingsBackBtn.normalColor = {100, 100, 100, 255};
    settingsBackBtn.hoverColor = {120, 120, 120, 255};
    settingsBackBtn.pressedColor = {80, 80, 80, 255};
    settingsBackBtn.onClick = [&]() {
        std::cout << "Back to main menu" << std::endl;
        currentState = GameState::MAIN_MENU;
        setPageVisible(registry, settingsEntities, false);
        setPageVisible(registry, mainMenuEntities, true);
    };
    registry.addComponent(settingsBackButton, COMPONENT::ui_focus{false, 11});

    // ========== PAUSE MENU ==========
    auto pausePanel = registry.spawnEntity();
    pauseEntities.push_back(pausePanel);
    registry.addComponent(pausePanel, COMPONENT::ui_panel{
        {312, 200, 400, 350},
        {20, 20, 40, 240},
        {255, 200, 100, 255},
        3.0f
    });

    auto pauseTitle = registry.spawnEntity();
    pauseEntities.push_back(pauseTitle);
    registry.addComponent(pauseTitle, COMPONENT::ui_label{
        {450, 230}, "PAUSED", {255, 200, 100, 255}, 36
    });

    // Resume button
    auto resumeButton = registry.spawnEntity();
    pauseEntities.push_back(resumeButton);
    registry.addComponent(resumeButton, COMPONENT::ui_button{
        {362, 300, 300, 50}, "Resume"
    });
    auto& resumeBtn = *buttons[static_cast<size_t>(resumeButton)];
    resumeBtn.normalColor = {50, 150, 50, 255};
    resumeBtn.hoverColor = {70, 180, 70, 255};
    resumeBtn.pressedColor = {30, 120, 30, 255};
    resumeBtn.fontSize = 24;
    resumeBtn.onClick = [&]() {
        std::cout << "Resuming game..." << std::endl;
        currentState = GameState::PLAYING;
        auto& contexts = registry.getComponents<COMPONENT::input_context>();
        (*contexts[static_cast<size_t>(contextManager)]).currentContext = COMPONENT::input_context::Context::GAMEPLAY;
        setPageVisible(registry, pauseEntities, false);
    };
    registry.addComponent(resumeButton, COMPONENT::ui_focus{false, 20});

    // Pause settings button
    auto pauseSettingsButton = registry.spawnEntity();
    pauseEntities.push_back(pauseSettingsButton);
    registry.addComponent(pauseSettingsButton, COMPONENT::ui_button{
        {362, 370, 300, 50}, "Settings"
    });
    auto& pauseSettingsBtn = *buttons[static_cast<size_t>(pauseSettingsButton)];
    pauseSettingsBtn.normalColor = {50, 100, 200, 255};
    pauseSettingsBtn.hoverColor = {70, 120, 220, 255};
    pauseSettingsBtn.pressedColor = {30, 80, 180, 255};
    pauseSettingsBtn.fontSize = 24;
    pauseSettingsBtn.onClick = [&]() {
        std::cout << "Opening settings from pause..." << std::endl;
        currentState = GameState::SETTINGS;
        setPageVisible(registry, pauseEntities, false);
        setPageVisible(registry, settingsEntities, true);
    };
    registry.addComponent(pauseSettingsButton, COMPONENT::ui_focus{false, 21});

    // Main menu button
    auto mainMenuButton = registry.spawnEntity();
    pauseEntities.push_back(mainMenuButton);
    registry.addComponent(mainMenuButton, COMPONENT::ui_button{
        {362, 440, 300, 50}, "Main Menu"
    });
    auto& mainMenuBtn = *buttons[static_cast<size_t>(mainMenuButton)];
    mainMenuBtn.normalColor = {200, 50, 50, 255};
    mainMenuBtn.hoverColor = {220, 70, 70, 255};
    mainMenuBtn.pressedColor = {180, 30, 30, 255};
    mainMenuBtn.fontSize = 24;
    mainMenuBtn.onClick = [&]() {
        std::cout << "Returning to main menu..." << std::endl;
        currentState = GameState::MAIN_MENU;
        auto& contexts = registry.getComponents<COMPONENT::input_context>();
        (*contexts[static_cast<size_t>(contextManager)]).currentContext = COMPONENT::input_context::Context::UI_MENU;
        setPageVisible(registry, pauseEntities, false);
        setPageVisible(registry, mainMenuEntities, true);
    };
    registry.addComponent(mainMenuButton, COMPONENT::ui_focus{false, 22});

    // ========== HOTKEYS ==========
    // F1 - Help
    auto hotkeyF1 = registry.spawnEntity();
    registry.addComponent(hotkeyF1, COMPONENT::hotkey{KEY_F1});
    auto& hotkeys = registry.getComponents<COMPONENT::hotkey>();
    (*hotkeys[static_cast<size_t>(hotkeyF1)]).onPressed = []() {
        std::cout << "\n=== HELP ===" << std::endl;
        std::cout << "F1: Show this help" << std::endl;
        std::cout << "ESC: Pause/Back" << std::endl;
        std::cout << "TAB: Navigate UI" << std::endl;
        std::cout << "ENTER/SPACE: Activate button" << std::endl;
        std::cout << "Ctrl+S: Quick save (demo)" << std::endl;
    };

    // Ctrl+S - Save
    auto hotkeyCtrlS = registry.spawnEntity();
    registry.addComponent(hotkeyCtrlS, COMPONENT::hotkey{KEY_S});
    (*hotkeys[static_cast<size_t>(hotkeyCtrlS)]).requireCtrl = true;
    (*hotkeys[static_cast<size_t>(hotkeyCtrlS)]).onPressed = []() {
        std::cout << "Quick save triggered!" << std::endl;
    };

    // ESC - Context-aware back/pause
    auto hotkeyEsc = registry.spawnEntity();
    registry.addComponent(hotkeyEsc, COMPONENT::hotkey{KEY_ESCAPE});
    (*hotkeys[static_cast<size_t>(hotkeyEsc)]).onPressed = [&]() {
        auto& contexts = registry.getComponents<COMPONENT::input_context>();
        if (currentState == GameState::PLAYING) {
            std::cout << "Game paused" << std::endl;
            currentState = GameState::PAUSED;
            (*contexts[static_cast<size_t>(contextManager)]).currentContext = COMPONENT::input_context::Context::PAUSED;
            setPageVisible(registry, pauseEntities, true);
        } else if (currentState == GameState::PAUSED) {
            std::cout << "Resuming..." << std::endl;
            currentState = GameState::PLAYING;
            (*contexts[static_cast<size_t>(contextManager)]).currentContext = COMPONENT::input_context::Context::GAMEPLAY;
            setPageVisible(registry, pauseEntities, false);
        } else if (currentState == GameState::SETTINGS) {
            std::cout << "Back from settings" << std::endl;
            currentState = GameState::MAIN_MENU;
            setPageVisible(registry, settingsEntities, false);
            setPageVisible(registry, mainMenuEntities, true);
        }
    };

    // Initialize visibility
    setPageVisible(registry, mainMenuEntities, true);
    setPageVisible(registry, settingsEntities, false);
    setPageVisible(registry, pauseEntities, false);

    std::cout << "\n=== UI Menu & Input Control Test Started ===" << std::endl;
    std::cout << "Press F1 for help" << std::endl;

    // Game loop
    while (!WindowShouldClose() && !shouldQuit) {
        float deltaTime = GetFrameTime();
        
        // Update systems
        registry.runSystems(UI_SYSTEM, deltaTime);

        // Render
        BeginDrawing();
        ClearBackground({15, 15, 25, 255});

        // Draw game content when playing
        if (currentState == GameState::PLAYING) {
            DrawText("GAME RUNNING", 400, 300, 40, GREEN);
            DrawText("Press ESC to pause", 420, 350, 20, LIGHTGRAY);
            DrawText("Press Ctrl+S to quick save", 390, 380, 20, LIGHTGRAY);

            // Simulate game visuals
            DrawCircle(512, 450, 30, YELLOW);
            DrawRectangle(400, 500, 224, 20, BLUE);
        }

        // Render UI
        SYSTEM::render_all_ui(registry);

        // Draw focus indicators
        auto& focuses = registry.getComponents<COMPONENT::ui_focus>();
        auto& buttons = registry.getComponents<COMPONENT::ui_button>();

        for (size_t i = 0; i < focuses.size(); i++) {
            if (focuses[i] && focuses[i]->hasFocus && focuses[i]->canReceiveFocus && buttons[i] && buttons[i]->visible) {
                Rectangle bounds = buttons[i]->bounds;
                DrawRectangleLinesEx({
                    bounds.x - 5, bounds.y - 5,
                    bounds.width + 10, bounds.height + 10
                }, 3.0f, YELLOW);

                // Draw focus indicator arrows
                DrawText(">", bounds.x - 25, bounds.y + 12, 30, YELLOW);
                DrawText("<", bounds.x + bounds.width + 5, bounds.y + 12, 30, YELLOW);
            }
        }

        // Status bar
        DrawRectangle(0, 0, 1024, 30, {10, 10, 20, 200});

        const std::string stateText = [currentState]() -> std::string {
            switch (currentState) {
                case GameState::MAIN_MENU: return "Main Menu";
                case GameState::SETTINGS: return "Settings";
                case GameState::PLAYING: return "Playing";
                case GameState::PAUSED: return "Paused";
                default: return "";
            }
        }();

        Color stateColor = [currentState]() -> Color {
            switch (currentState) {
                case GameState::MAIN_MENU: return SKYBLUE;
                case GameState::SETTINGS: return ORANGE;
                case GameState::PLAYING: return GREEN;
                case GameState::PAUSED: return YELLOW;
                default: return WHITE;
            }
        }();

        DrawText(TextFormat("State: %s", stateText.c_str()), 10, 5, 20, stateColor);
        DrawText("F1: Help", 900, 5, 20, GRAY);

        // FPS counter
        if (settings.showFPS) {
            DrawText(TextFormat("FPS: %d", GetFPS()), 10, 740, 20, LIME);
        }

        // Input hints
        if (currentState == GameState::MAIN_MENU || currentState == GameState::SETTINGS || currentState == GameState::PAUSED) {
            DrawText("TAB/Arrows: Navigate | ENTER/SPACE: Select | Mouse: Click",
                     250, 740, 16, DARKGRAY);
        }

        EndDrawing();
    }

    CloseWindow();
    std::cout << "\n=== Test Ended ===" << std::endl;
    return 0;
}
