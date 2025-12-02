/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Menu System Example - Settings Page
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "ui_menu.hpp"
#include "ui_menu_sys.hpp"
#include <raylib.h>
#include <iostream>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

// Global settings (in real app, use a proper settings manager)
struct GameSettings {
    float masterVolume = 50.0f;
    float musicVolume = 70.0f;
    float sfxVolume = 80.0f;
    bool fullscreen = false;
    bool vsync = true;
} settings;

int main() {
    // Setup raylib
    InitWindow(800, 600, "ECS Menu System - Settings Page");
    SetTargetFPS(60);

    // Setup ECS
    rtype::engine::Registry registry;
    
    // Register UI components
    registry.registerComponent<COMPONENT::ui_panel>();
    registry.registerComponent<COMPONENT::ui_button>();
    registry.registerComponent<COMPONENT::ui_label>();
    registry.registerComponent<COMPONENT::ui_slider>();
    registry.registerComponent<COMPONENT::ui_toggle>();
    registry.registerComponent<COMPONENT::menu_page>();

    // Register UI systems
    registry.addSystem<COMPONENT::ui_button>(SYSTEM::ui_button_interaction_system);
    registry.addSystem<COMPONENT::ui_slider>(SYSTEM::ui_slider_interaction_system);
    registry.addSystem<COMPONENT::ui_toggle>(SYSTEM::ui_toggle_interaction_system);

    // Create Settings Page Panel
    auto settingsPanel = registry.spawnEntity();
    registry.addComponent(settingsPanel, COMPONENT::ui_panel{
        {200, 50, 400, 500},
        {30, 30, 30, 240},
        WHITE,
        3.0f
    });

    // Title Label
    auto titleLabel = registry.spawnEntity();
    registry.addComponent(titleLabel, COMPONENT::ui_label{
        {350, 70},
        "SETTINGS",
        YELLOW,
        30
    });

    // Audio Section Label
    auto audioLabel = registry.spawnEntity();
    registry.addComponent(audioLabel, COMPONENT::ui_label{
        {220, 120},
        "Audio",
        SKYBLUE,
        24
    });

    // Master Volume Slider
    auto masterVolumeLabel = registry.spawnEntity();
    registry.addComponent(masterVolumeLabel, COMPONENT::ui_label{
        {220, 160},
        "Master Volume: 50",
        WHITE,
        18
    });

    auto masterVolumeSlider = registry.spawnEntity();
    auto& masterSlider = registry.addComponent(masterVolumeSlider, COMPONENT::ui_slider{
        {220, 185, 350, 15},
        0.0f, 100.0f, settings.masterVolume
    });
    masterSlider.onValueChanged = [&registry, masterVolumeLabel](float value) {
        settings.masterVolume = value;
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        if (labels[masterVolumeLabel.getId()]) {
            labels[masterVolumeLabel.getId()]->text = "Master Volume: " + std::to_string((int)value);
        }
        std::cout << "Master Volume: " << value << std::endl;
    };

    // Music Volume Slider
    auto musicVolumeLabel = registry.spawnEntity();
    registry.addComponent(musicVolumeLabel, COMPONENT::ui_label{
        {220, 220},
        "Music Volume: 70",
        WHITE,
        18
    });

    auto musicVolumeSlider = registry.spawnEntity();
    auto& musicSlider = registry.addComponent(musicVolumeSlider, COMPONENT::ui_slider{
        {220, 245, 350, 15},
        0.0f, 100.0f, settings.musicVolume
    });
    musicSlider.onValueChanged = [&registry, musicVolumeLabel](float value) {
        settings.musicVolume = value;
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        if (labels[musicVolumeLabel.getId()]) {
            labels[musicVolumeLabel.getId()]->text = "Music Volume: " + std::to_string((int)value);
        }
    };

    // SFX Volume Slider
    auto sfxVolumeLabel = registry.spawnEntity();
    registry.addComponent(sfxVolumeLabel, COMPONENT::ui_label{
        {220, 280},
        "SFX Volume: 80",
        WHITE,
        18
    });

    auto sfxVolumeSlider = registry.spawnEntity();
    auto& sfxSlider = registry.addComponent(sfxVolumeSlider, COMPONENT::ui_slider{
        {220, 305, 350, 15},
        0.0f, 100.0f, settings.sfxVolume
    });
    sfxSlider.onValueChanged = [&registry, sfxVolumeLabel](float value) {
        settings.sfxVolume = value;
        auto& labels = registry.getComponents<COMPONENT::ui_label>();
        if (labels[sfxVolumeLabel.getId()]) {
            labels[sfxVolumeLabel.getId()]->text = "SFX Volume: " + std::to_string((int)value);
        }
    };

    // Graphics Section Label
    auto graphicsLabel = registry.spawnEntity();
    registry.addComponent(graphicsLabel, COMPONENT::ui_label{
        {220, 350},
        "Graphics",
        SKYBLUE,
        24
    });

    // Fullscreen Toggle
    auto fullscreenLabel = registry.spawnEntity();
    registry.addComponent(fullscreenLabel, COMPONENT::ui_label{
        {270, 390},
        "Fullscreen",
        WHITE,
        18
    });

    auto fullscreenToggle = registry.spawnEntity();
    auto& fsToggle = registry.addComponent(fullscreenToggle, COMPONENT::ui_toggle{
        {220, 390, 40, 20},
        settings.fullscreen
    });
    fsToggle.onToggle = [](bool state) {
        settings.fullscreen = state;
        std::cout << "Fullscreen: " << (state ? "ON" : "OFF") << std::endl;
    };

    // VSync Toggle
    auto vsyncLabel = registry.spawnEntity();
    registry.addComponent(vsyncLabel, COMPONENT::ui_label{
        {270, 425},
        "VSync",
        WHITE,
        18
    });

    auto vsyncToggle = registry.spawnEntity();
    auto& vsToggle = registry.addComponent(vsyncToggle, COMPONENT::ui_toggle{
        {220, 425, 40, 20},
        settings.vsync
    });
    vsToggle.onToggle = [](bool state) {
        settings.vsync = state;
        std::cout << "VSync: " << (state ? "ON" : "OFF") << std::endl;
    };

    // Apply Button
    auto applyButton = registry.spawnEntity();
    auto& applyBtn = registry.addComponent(applyButton, COMPONENT::ui_button{
        {220, 480, 150, 40},
        "Apply"
    });
    applyBtn.normalColor = {50, 150, 50, 255};
    applyBtn.hoverColor = {70, 170, 70, 255};
    applyBtn.pressedColor = {30, 130, 30, 255};
    applyBtn.onClick = []() {
        std::cout << "Settings Applied!" << std::endl;
        std::cout << "  Master Volume: " << settings.masterVolume << std::endl;
        std::cout << "  Music Volume: " << settings.musicVolume << std::endl;
        std::cout << "  SFX Volume: " << settings.sfxVolume << std::endl;
        std::cout << "  Fullscreen: " << (settings.fullscreen ? "ON" : "OFF") << std::endl;
        std::cout << "  VSync: " << (settings.vsync ? "ON" : "OFF") << std::endl;
    };

    // Back Button
    auto backButton = registry.spawnEntity();
    auto& backBtn = registry.addComponent(backButton, COMPONENT::ui_button{
        {390, 480, 150, 40},
        "Back"
    });
    backBtn.normalColor = {150, 50, 50, 255};
    backBtn.hoverColor = {170, 70, 70, 255};
    backBtn.pressedColor = {130, 30, 30, 255};
    backBtn.onClick = []() {
        std::cout << "Back to Main Menu" << std::endl;
    };

    // Game loop
    while (!WindowShouldClose()) {
        // Update systems
        registry.runSystems();

        // Render
        BeginDrawing();
        ClearBackground({20, 20, 30, 255});
        
        // Render UI
        SYSTEM::render_all_ui(registry);
        
        // Instructions
        DrawText("Settings Page Example", 10, 10, 20, LIGHTGRAY);
        DrawText("Use mouse to interact with UI elements", 10, 35, 16, GRAY);
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
