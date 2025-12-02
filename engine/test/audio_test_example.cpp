/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Audio System Test Example
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "aud_audio.hpp"
#include "aud_audio_sys.hpp"
#include <raylib.h>
#include <iostream>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    InitWindow(800, 600, "Audio System Test");
    SetTargetFPS(60);

    // Initialize audio
    SYSTEM::audio_init_system();

    // Setup ECS
    rtype::engine::Registry registry;

    registry.registerComponent<COMPONENT::audio_source>();
    registry.registerComponent<COMPONENT::music_stream>();
    registry.registerComponent<COMPONENT::audio_mixer>();
    registry.registerComponent<COMPONENT::audio_category>();

    // Register systems
    registry.addSystem<COMPONENT::audio_source>(SYSTEM::audio_source_load_system);
    registry.addSystem<COMPONENT::music_stream>(SYSTEM::music_stream_load_system);
    registry.addSystem<COMPONENT::audio_source, COMPONENT::audio_category, COMPONENT::audio_mixer>(
        SYSTEM::audio_source_playback_system);
    registry.addSystem<COMPONENT::music_stream, COMPONENT::audio_mixer>(
        SYSTEM::music_stream_playback_system);

    // Create audio mixer
    auto mixer = registry.spawnEntity();
    registry.addComponent(mixer, COMPONENT::audio_mixer{});

    std::cout << "Audio test ready!" << std::endl;
    std::cout << "Press SPACE to play sound" << std::endl;
    std::cout << "Press M to toggle music" << std::endl;

    // Game loop
    while (!WindowShouldClose()) {
        registry.runSystems();

        BeginDrawing();
        ClearBackground(BLACK);
        DrawText("Audio System Test", 250, 250, 30, WHITE);
        DrawText("SPACE: Play Sound | M: Toggle Music", 200, 300, 20, GRAY);
        EndDrawing();
    }

    // Cleanup
    auto& sources = registry.getComponents<COMPONENT::audio_source>();
    auto& music = registry.getComponents<COMPONENT::music_stream>();
    SYSTEM::audio_cleanup_system(registry, sources, music);

    CloseWindow();
    return 0;
}
