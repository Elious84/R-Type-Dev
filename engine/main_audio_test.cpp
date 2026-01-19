/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Comprehensive Audio System Test
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "aud_audio.hpp"
#include "aud_audio_sys.hpp"
#include "ui_menu.hpp"
#include "ui_menu_sys.hpp"
#include <raylib.h>
#include <iostream>
#include <vector>
#include <string>

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

// Test state
enum class TestSection {
    MAIN_MENU,
    BASIC_AUDIO,
    MUSIC_STREAMING,
    AUDIO_MIXING,
    ADVANCED_FEATURES,
    SPATIAL_AUDIO
};

TestSection currentSection = TestSection::MAIN_MENU;
bool shouldQuit = false;

// Helper to create a button
rtype::engine::Entity createButton(rtype::engine::Registry &registry,
                                   Rectangle bounds,
                                   const std::string& text,
                                   Color normalColor,
                                   std::function<void()> onClick) {
    auto button = registry.spawnEntity();
    registry.addComponent(button, COMPONENT::ui_button{bounds, text});

    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    auto& btn = *buttons[static_cast<size_t>(button)];
    btn.normalColor = normalColor;
    btn.hoverColor = {
        (unsigned char)std::min(255, normalColor.r + 30),
        (unsigned char)std::min(255, normalColor.g + 30),
        (unsigned char)std::min(255, normalColor.b + 30),
        255
    };
    btn.pressedColor = {
        (unsigned char)std::max(0, normalColor.r - 30),
        (unsigned char)std::max(0, normalColor.g - 30),
        (unsigned char)std::max(0, normalColor.b - 30),
        255
    };
    btn.onClick = onClick;

    return button;
}

// Helper to create a label
rtype::engine::Entity createLabel(rtype::engine::Registry &registry,
                                  Vector2 position,
                                  const std::string& text,
                                  int fontSize = 20,
                                  Color color = WHITE) {
    auto label = registry.spawnEntity();
    registry.addComponent(label, COMPONENT::ui_label{position, text, color, fontSize});
    return label;
}

// Helper to show/hide UI entities
void setUIVisible(rtype::engine::Registry &registry,
                  const std::vector<rtype::engine::Entity>& entities,
                  bool visible) {
    auto& panels = registry.getComponents<COMPONENT::ui_panel>();
    auto& buttons = registry.getComponents<COMPONENT::ui_button>();
    auto& labels = registry.getComponents<COMPONENT::ui_label>();
    auto& sliders = registry.getComponents<COMPONENT::ui_slider>();

    for (const auto& entity : entities) {
        size_t id = static_cast<size_t>(entity);
        if (panels[id]) (*panels[id]).visible = visible;
        if (buttons[id]) (*buttons[id]).visible = visible;
        if (labels[id]) (*labels[id]).visible = visible;
        if (sliders[id]) (*sliders[id]).visible = visible;
    }
}

int main() {
    // Initialize window
    InitWindow(1280, 720, "Audio System - Complete Test");
    SetTargetFPS(60);

    // Initialize audio
    SYSTEM::audio_init_system();

    // Setup ECS
    rtype::engine::Registry registry;

    // Register audio components
    registry.registerComponent<COMPONENT::audio_source>();
    registry.registerComponent<COMPONENT::music_stream>();
    registry.registerComponent<COMPONENT::audio_mixer>();
    registry.registerComponent<COMPONENT::audio_category>();
    registry.registerComponent<COMPONENT::audio_emitter>();
    registry.registerComponent<COMPONENT::audio_listener>();
    registry.registerComponent<COMPONENT::audio_trigger>();
    registry.registerComponent<COMPONENT::audio_pool>();
    registry.registerComponent<COMPONENT::audio_fade>();
    registry.registerComponent<COMPONENT::audio_priority>();
    registry.registerComponent<COMPONENT::audio_variation>();
    registry.registerComponent<COMPONENT::audio_loop_points>();

    // Register UI components
    registry.registerComponent<COMPONENT::ui_panel>();
    registry.registerComponent<COMPONENT::ui_button>();
    registry.registerComponent<COMPONENT::ui_label>();
    registry.registerComponent<COMPONENT::ui_slider>();
    registry.registerComponent<COMPONENT::ui_toggle>();

    // System types
    const unsigned int AUDIO_SYSTEM = 0;
    const unsigned int UI_SYSTEM = 1;

    // Register audio systems (wrapped to match deltaTime signature)
    registry.addSystem<COMPONENT::audio_source>(AUDIO_SYSTEM, 
        [](const float&, auto& reg, auto& sources) { SYSTEM::audio_source_load_system(reg, sources); });
    registry.addSystem<COMPONENT::music_stream>(AUDIO_SYSTEM, 
        [](const float&, auto& reg, auto& music) { SYSTEM::music_stream_load_system(reg, music); });
    registry.addSystem<COMPONENT::audio_source, COMPONENT::audio_category, COMPONENT::audio_mixer>(
        AUDIO_SYSTEM, [](const float&, auto& reg, auto& sources, auto& categories, auto& mixers) { 
            SYSTEM::audio_source_playback_system(reg, sources, categories, mixers); });
    registry.addSystem<COMPONENT::music_stream, COMPONENT::audio_mixer>(
        AUDIO_SYSTEM, [](const float&, auto& reg, auto& music, auto& mixers) { 
            SYSTEM::music_stream_playback_system(reg, music, mixers); });
    registry.addSystem<COMPONENT::audio_pool, COMPONENT::audio_source>(
        AUDIO_SYSTEM, [](const float&, auto& reg, auto& pools, auto& sources) { 
            SYSTEM::audio_pool_system(reg, pools, sources); });
    registry.addSystem<COMPONENT::audio_fade, COMPONENT::audio_source, COMPONENT::music_stream>(
        AUDIO_SYSTEM, [](const float&, auto& reg, auto& fades, auto& sources, auto& music) { 
            SYSTEM::audio_fade_system(reg, fades, sources, music); });
    registry.addSystem<COMPONENT::audio_variation, COMPONENT::audio_source>(
        AUDIO_SYSTEM, [](const float&, auto& reg, auto& variations, auto& sources) { 
            SYSTEM::audio_variation_system(reg, variations, sources); });
    registry.addSystem<COMPONENT::audio_loop_points, COMPONENT::music_stream>(
        AUDIO_SYSTEM, [](const float&, auto& reg, auto& loops, auto& music) { 
            SYSTEM::audio_loop_points_system(reg, loops, music); });

    // Register UI systems (wrapped to match deltaTime signature)
    registry.addSystem<COMPONENT::ui_button>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& buttons) { SYSTEM::ui_button_interaction_system(reg, buttons); });
    registry.addSystem<COMPONENT::ui_slider>(UI_SYSTEM, 
        [](const float&, auto& reg, auto& sliders) { SYSTEM::ui_slider_interaction_system(reg, sliders); });

    // Create audio mixer
    auto mixerEntity = registry.spawnEntity();
    registry.addComponent(mixerEntity, COMPONENT::audio_mixer{});

    std::cout << "\n=== Audio System Test Started ===" << std::endl;
    std::cout << "Note: This test requires audio files in assets/ directory" << std::endl;
    std::cout << "Expected files:" << std::endl;
    std::cout << "  - assets/sounds/click.wav" << std::endl;
    std::cout << "  - assets/sounds/explosion.wav" << std::endl;
    std::cout << "  - assets/sounds/laser.wav" << std::endl;
    std::cout << "  - assets/music/theme.ogg" << std::endl;
    std::cout << "  - assets/music/battle.ogg" << std::endl;

    // Track UI entities per section
    std::vector<rtype::engine::Entity> mainMenuUI;
    std::vector<rtype::engine::Entity> basicAudioUI;
    std::vector<rtype::engine::Entity> musicStreamingUI;
    std::vector<rtype::engine::Entity> mixingUI;
    std::vector<rtype::engine::Entity> advancedUI;
    std::vector<rtype::engine::Entity> spatialUI;

    // ========== MAIN MENU ==========
    auto mainPanel = registry.spawnEntity();
    mainMenuUI.push_back(mainPanel);
    registry.addComponent(mainPanel, COMPONENT::ui_panel{
        {340, 100, 600, 520},
        {30, 30, 50, 230},
        {100, 200, 255, 255},
        3.0f
    });

    auto mainTitle = createLabel(registry, {520, 130}, "AUDIO SYSTEM TEST", 40, {255, 200, 100, 255});
    mainMenuUI.push_back(mainTitle);

    auto mainSubtitle = createLabel(registry, {480, 180}, "Select a test section", 20, LIGHTGRAY);
    mainMenuUI.push_back(mainSubtitle);

    // Test section buttons
    auto basicAudioBtn = createButton(registry, {390, 230, 500, 50}, "1. Basic Audio (SFX)",
        {50, 150, 200, 255}, [&]() {
            currentSection = TestSection::BASIC_AUDIO;
            setUIVisible(registry, mainMenuUI, false);
            std::cout << "\n=== Basic Audio Test ===" << std::endl;
        });
    mainMenuUI.push_back(basicAudioBtn);

    auto musicBtn = createButton(registry, {390, 290, 500, 50}, "2. Music Streaming",
        {150, 50, 200, 255}, [&]() {
            currentSection = TestSection::MUSIC_STREAMING;
            setUIVisible(registry, mainMenuUI, false);
            std::cout << "\n=== Music Streaming Test ===" << std::endl;
        });
    mainMenuUI.push_back(musicBtn);

    auto mixingBtn = createButton(registry, {390, 350, 500, 50}, "3. Audio Mixing & Categories",
        {200, 150, 50, 255}, [&]() {
            currentSection = TestSection::AUDIO_MIXING;
            setUIVisible(registry, mainMenuUI, false);
            setUIVisible(registry, mixingUI, true);
            std::cout << "\n=== Audio Mixing Test ===" << std::endl;
        });
    mainMenuUI.push_back(mixingBtn);

    auto advancedBtn = createButton(registry, {390, 410, 500, 50}, "4. Advanced Features",
        {200, 50, 150, 255}, [&]() {
            currentSection = TestSection::ADVANCED_FEATURES;
            setUIVisible(registry, mainMenuUI, false);
            std::cout << "\n=== Advanced Features Test ===" << std::endl;
        });
    mainMenuUI.push_back(advancedBtn);

    auto spatialBtn = createButton(registry, {390, 470, 500, 50}, "5. 3D Spatial Audio",
        {50, 200, 150, 255}, [&]() {
            currentSection = TestSection::SPATIAL_AUDIO;
            setUIVisible(registry, mainMenuUI, false);
            std::cout << "\n=== Spatial Audio Test ===" << std::endl;
        });
    mainMenuUI.push_back(spatialBtn);

    auto quitBtn = createButton(registry, {390, 550, 500, 50}, "Quit",
        {200, 50, 50, 255}, []() {
            shouldQuit = true;
        });
    mainMenuUI.push_back(quitBtn);

    // ========== BASIC AUDIO SECTION ==========
    // (Will be created when section is entered)

    // Game loop
    float spatialX = 640.0f;
    float spatialY = 360.0f;
    bool showInstructions = true;
    
    // Create some test sound entities
    auto clickSound = registry.spawnEntity();
    registry.addComponent(clickSound, COMPONENT::audio_source{"assets/sounds/click.wav", 0.8f});
    registry.addComponent(clickSound, COMPONENT::audio_category{COMPONENT::audio_category::Category::SFX});
    
    auto explosionSound = registry.spawnEntity();
    registry.addComponent(explosionSound, COMPONENT::audio_source{"assets/sounds/explosion.wav", 0.8f});
    registry.addComponent(explosionSound, COMPONENT::audio_category{COMPONENT::audio_category::Category::SFX});
    
    auto laserSound = registry.spawnEntity();
    registry.addComponent(laserSound, COMPONENT::audio_source{"assets/sounds/laser.wav", 0.8f});
    registry.addComponent(laserSound, COMPONENT::audio_category{COMPONENT::audio_category::Category::SFX});
    
    auto themeMusic = registry.spawnEntity();
    registry.addComponent(themeMusic, COMPONENT::music_stream{"assets/music/theme.ogg", 0.7f, true});
    
    auto battleMusic = registry.spawnEntity();
    registry.addComponent(battleMusic, COMPONENT::music_stream{"assets/music/battle.ogg", 0.7f, true});

    // ========== AUDIO MIXING SECTION UI ==========
    // Create mixer sliders
    auto mixerPanel = registry.spawnEntity();
    mixingUI.push_back(mixerPanel);
    registry.addComponent(mixerPanel, COMPONENT::ui_panel{
        {200, 150, 880, 400},
        {30, 30, 50, 230},
        {100, 200, 255, 255},
        3.0f
    });
    
    auto mixerTitle = createLabel(registry, {520, 180}, "AUDIO MIXER", 32, {255, 200, 100, 255});
    mixingUI.push_back(mixerTitle);
    
    // Master volume
    auto masterLabel = createLabel(registry, {250, 240}, "Master Volume", 20, WHITE);
    mixingUI.push_back(masterLabel);
    
    auto masterSlider = registry.spawnEntity();
    mixingUI.push_back(masterSlider);
    auto& mixerComp = *registry.getComponents<COMPONENT::audio_mixer>()[static_cast<size_t>(mixerEntity)];
    registry.addComponent(masterSlider, COMPONENT::ui_slider{
        {250, 270, 780, 20}, 0.0f, 100.0f, mixerComp.masterVolume * 100.0f
    });
    auto& sliders = registry.getComponents<COMPONENT::ui_slider>();
    (*sliders[static_cast<size_t>(masterSlider)]).onValueChanged = [&mixerComp](float value) {
        mixerComp.masterVolume = value / 100.0f;
    };
    
    // Music volume
    auto musicLabel = createLabel(registry, {250, 320}, "Music Volume", 20, WHITE);
    mixingUI.push_back(musicLabel);
    
    auto musicSlider = registry.spawnEntity();
    mixingUI.push_back(musicSlider);
    registry.addComponent(musicSlider, COMPONENT::ui_slider{
        {250, 350, 780, 20}, 0.0f, 100.0f, mixerComp.musicVolume * 100.0f
    });
    (*sliders[static_cast<size_t>(musicSlider)]).onValueChanged = [&mixerComp](float value) {
        mixerComp.musicVolume = value / 100.0f;
    };
    
    // SFX volume
    auto sfxLabel = createLabel(registry, {250, 400}, "SFX Volume", 20, WHITE);
    mixingUI.push_back(sfxLabel);
    
    auto sfxSlider = registry.spawnEntity();
    mixingUI.push_back(sfxSlider);
    registry.addComponent(sfxSlider, COMPONENT::ui_slider{
        {250, 430, 780, 20}, 0.0f, 100.0f, mixerComp.sfxVolume * 100.0f
    });
    (*sliders[static_cast<size_t>(sfxSlider)]).onValueChanged = [&mixerComp](float value) {
        mixerComp.sfxVolume = value / 100.0f;
    };
    
    // Test button
    auto testSoundBtn = createButton(registry, {490, 490, 300, 40}, "Test Sound",
        {50, 150, 50, 255}, [&, clickSound]() {
            auto& sources = registry.getComponents<COMPONENT::audio_source>();
            if (sources[static_cast<size_t>(clickSound)] && sources[static_cast<size_t>(clickSound)]->isLoaded) {
                PlaySound(sources[static_cast<size_t>(clickSound)]->sound);
            }
        });
    mixingUI.push_back(testSoundBtn);
    
    // Hide mixer UI initially
    setUIVisible(registry, mixingUI, false);

    // Disable ESC to close window
    SetExitKey(0);

    while (!WindowShouldClose() && !shouldQuit) {
        float deltaTime = GetFrameTime();
        
        // Update systems
        registry.runSystems(AUDIO_SYSTEM, deltaTime);
        registry.runSystems(UI_SYSTEM, deltaTime);

        // Handle ESC to return to main menu or quit
        if (IsKeyPressed(KEY_ESCAPE)) {
            if (currentSection != TestSection::MAIN_MENU) {
                currentSection = TestSection::MAIN_MENU;
                setUIVisible(registry, mainMenuUI, true);
                setUIVisible(registry, mixingUI, false);
                std::cout << "Returned to main menu" << std::endl;
            } else {
                // ESC on main menu = quit
                break;
            }
        }

        // Render
        BeginDrawing();
        ClearBackground({15, 15, 25, 255});

        // Draw section-specific content
        switch (currentSection) {
            case TestSection::MAIN_MENU:
                // Render main menu UI
                SYSTEM::render_all_ui(registry);
                break;

            case TestSection::BASIC_AUDIO:
                DrawText("BASIC AUDIO TEST", 450, 50, 30, YELLOW);
                DrawText("Press ESC to return", 1050, 10, 16, GRAY);

                DrawText("Sound Effects:", 50, 120, 24, SKYBLUE);
                DrawText("1 - Play Click Sound", 70, 160, 20, WHITE);
                DrawText("2 - Play Explosion Sound", 70, 190, 20, WHITE);
                DrawText("3 - Play Laser Sound", 70, 220, 20, WHITE);

                DrawText("Controls:", 50, 280, 24, SKYBLUE);
                DrawText("P - Pause all sounds", 70, 320, 20, WHITE);
                DrawText("R - Resume all sounds", 70, 350, 20, WHITE);
                DrawText("S - Stop all sounds", 70, 380, 20, WHITE);

                // Handle input
                if (IsKeyPressed(KEY_ONE)) {
                    std::cout << "Playing click sound" << std::endl;
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    if (sources[static_cast<size_t>(clickSound)] && sources[static_cast<size_t>(clickSound)]->isLoaded) {
                        PlaySound(sources[static_cast<size_t>(clickSound)]->sound);
                    }
                }
                if (IsKeyPressed(KEY_TWO)) {
                    std::cout << "Playing explosion sound" << std::endl;
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    if (sources[static_cast<size_t>(explosionSound)] && sources[static_cast<size_t>(explosionSound)]->isLoaded) {
                        PlaySound(sources[static_cast<size_t>(explosionSound)]->sound);
                    }
                }
                if (IsKeyPressed(KEY_THREE)) {
                    std::cout << "Playing laser sound" << std::endl;
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    if (sources[static_cast<size_t>(laserSound)] && sources[static_cast<size_t>(laserSound)]->isLoaded) {
                        PlaySound(sources[static_cast<size_t>(laserSound)]->sound);
                    }
                }
                if (IsKeyPressed(KEY_P)) {
                    std::cout << "Pausing all sounds" << std::endl;
                    PauseSound(registry.getComponents<COMPONENT::audio_source>()[static_cast<size_t>(clickSound)]->sound);
                }
                if (IsKeyPressed(KEY_R)) {
                    std::cout << "Resuming all sounds" << std::endl;
                    ResumeSound(registry.getComponents<COMPONENT::audio_source>()[static_cast<size_t>(clickSound)]->sound);
                }
                if (IsKeyPressed(KEY_S)) {
                    std::cout << "Stopping all sounds" << std::endl;
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    for (size_t i = 0; i < sources.size(); i++) {
                        if (sources[i] && sources[i]->isLoaded) {
                            StopSound(sources[i]->sound);
                        }
                    }
                }
                break;

            case TestSection::MUSIC_STREAMING: {
                DrawText("MUSIC STREAMING TEST", 420, 50, 30, YELLOW);
                DrawText("Press ESC to return", 1050, 10, 16, GRAY);

                DrawText("Background Music:", 50, 120, 24, SKYBLUE);
                DrawText("M - Play/Stop Menu Music", 70, 160, 20, WHITE);
                DrawText("B - Play/Stop Battle Music", 70, 190, 20, WHITE);
                DrawText("L - Toggle Looping", 70, 220, 20, WHITE);

                DrawText("Volume Control:", 50, 280, 24, SKYBLUE);
                DrawText("UP/DOWN - Adjust music volume", 70, 320, 20, WHITE);
                
                auto& musicStreams = registry.getComponents<COMPONENT::music_stream>();
                float currentVol = musicStreams[static_cast<size_t>(themeMusic)] ? 
                    musicStreams[static_cast<size_t>(themeMusic)]->volume * 100 : 70.0f;
                DrawText(TextFormat("Current Volume: %.0f%%", currentVol), 70, 350, 20, GREEN);
                
                bool themeIsPlaying = musicStreams[static_cast<size_t>(themeMusic)] && 
                    musicStreams[static_cast<size_t>(themeMusic)]->isPlaying;
                bool battleIsPlaying = musicStreams[static_cast<size_t>(battleMusic)] && 
                    musicStreams[static_cast<size_t>(battleMusic)]->isPlaying;
                
                DrawText(TextFormat("Theme Music: %s", themeIsPlaying ? "PLAYING" : "STOPPED"), 70, 400, 20, 
                    themeIsPlaying ? GREEN : RED);
                DrawText(TextFormat("Battle Music: %s", battleIsPlaying ? "PLAYING" : "STOPPED"), 70, 430, 20, 
                    battleIsPlaying ? GREEN : RED);

                // Handle input
                if (IsKeyPressed(KEY_M)) {
                    if (musicStreams[static_cast<size_t>(themeMusic)]) {
                        auto& theme = *musicStreams[static_cast<size_t>(themeMusic)];
                        theme.isPlaying = !theme.isPlaying;
                        std::cout << "Theme music: " << (theme.isPlaying ? "Playing" : "Stopped") << std::endl;
                    }
                }
                if (IsKeyPressed(KEY_B)) {
                    if (musicStreams[static_cast<size_t>(battleMusic)]) {
                        auto& battle = *musicStreams[static_cast<size_t>(battleMusic)];
                        battle.isPlaying = !battle.isPlaying;
                        std::cout << "Battle music: " << (battle.isPlaying ? "Playing" : "Stopped") << std::endl;
                    }
                }
                if (IsKeyDown(KEY_UP)) {
                    if (musicStreams[static_cast<size_t>(themeMusic)]) {
                        musicStreams[static_cast<size_t>(themeMusic)]->volume = 
                            std::min(1.0f, musicStreams[static_cast<size_t>(themeMusic)]->volume + 0.01f);
                    }
                    if (musicStreams[static_cast<size_t>(battleMusic)]) {
                        musicStreams[static_cast<size_t>(battleMusic)]->volume = 
                            std::min(1.0f, musicStreams[static_cast<size_t>(battleMusic)]->volume + 0.01f);
                    }
                }
                if (IsKeyDown(KEY_DOWN)) {
                    if (musicStreams[static_cast<size_t>(themeMusic)]) {
                        musicStreams[static_cast<size_t>(themeMusic)]->volume = 
                            std::max(0.0f, musicStreams[static_cast<size_t>(themeMusic)]->volume - 0.01f);
                    }
                    if (musicStreams[static_cast<size_t>(battleMusic)]) {
                        musicStreams[static_cast<size_t>(battleMusic)]->volume = 
                            std::max(0.0f, musicStreams[static_cast<size_t>(battleMusic)]->volume - 0.01f);
                    }
                }
                break;
            }

            case TestSection::AUDIO_MIXING:
                DrawText("AUDIO MIXING TEST", 450, 50, 30, YELLOW);
                DrawText("Press ESC to return", 1050, 10, 16, GRAY);

                DrawText("Mixer Controls:", 50, 120, 24, SKYBLUE);
                DrawText("Use sliders to adjust volumes", 70, 160, 20, WHITE);

                // Render mixer UI
                SYSTEM::render_all_ui(registry);
                break;

            case TestSection::ADVANCED_FEATURES: {
                DrawText("ADVANCED FEATURES TEST", 400, 50, 30, YELLOW);
                DrawText("Press ESC to return", 1050, 10, 16, GRAY);

                DrawText("Audio Pooling:", 50, 120, 24, SKYBLUE);
                DrawText("SPACE - Rapid fire test (pooling)", 70, 160, 20, WHITE);

                DrawText("Audio Fade:", 50, 240, 24, SKYBLUE);
                DrawText("F - Fade out music", 70, 280, 20, WHITE);
                DrawText("I - Fade in music", 70, 310, 20, WHITE);

                DrawText("Audio Variation:", 50, 370, 24, SKYBLUE);
                DrawText("V - Play sound with random pitch/volume", 70, 410, 20, WHITE);

                DrawText("Note: Audio files must exist in assets/ for sounds to play", 50, 600, 18, GRAY);

                // Handle input
                static float lastFireTime = 0.0f;
                float currentTime = GetTime();
                if (IsKeyDown(KEY_SPACE) && (currentTime - lastFireTime) > 0.1f) {
                    // Rapid fire - tests pooling (limit to 10 per second)
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    if (sources[static_cast<size_t>(laserSound)] && sources[static_cast<size_t>(laserSound)]->isLoaded) {
                        PlaySound(sources[static_cast<size_t>(laserSound)]->sound);
                        lastFireTime = currentTime;
                    }
                }
                if (IsKeyPressed(KEY_F)) {
                    std::cout << "Fading out music" << std::endl;
                    auto& musicStreams = registry.getComponents<COMPONENT::music_stream>();
                    if (musicStreams[static_cast<size_t>(themeMusic)]) {
                        musicStreams[static_cast<size_t>(themeMusic)]->volume = 
                            std::max(0.0f, musicStreams[static_cast<size_t>(themeMusic)]->volume - 0.1f);
                    }
                }
                if (IsKeyPressed(KEY_I)) {
                    std::cout << "Fading in music" << std::endl;
                    auto& musicStreams = registry.getComponents<COMPONENT::music_stream>();
                    if (musicStreams[static_cast<size_t>(themeMusic)]) {
                        musicStreams[static_cast<size_t>(themeMusic)]->volume = 
                            std::min(1.0f, musicStreams[static_cast<size_t>(themeMusic)]->volume + 0.1f);
                    }
                }
                if (IsKeyPressed(KEY_V)) {
                    std::cout << "Playing sound with variation" << std::endl;
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    if (sources[static_cast<size_t>(explosionSound)] && sources[static_cast<size_t>(explosionSound)]->isLoaded) {
                        // Random pitch
                        float randomPitch = 0.8f + (GetRandomValue(0, 40) / 100.0f);
                        SetSoundPitch(sources[static_cast<size_t>(explosionSound)]->sound, randomPitch);
                        PlaySound(sources[static_cast<size_t>(explosionSound)]->sound);
                    }
                }
                break;
            }

            case TestSection::SPATIAL_AUDIO: {
                DrawText("3D SPATIAL AUDIO TEST", 430, 50, 30, YELLOW);
                DrawText("Press ESC to return", 1050, 10, 16, GRAY);

                DrawText("Move the sound source with arrow keys", 450, 100, 20, LIGHTGRAY);
                DrawText("Volume changes based on distance from center", 400, 130, 20, LIGHTGRAY);
                DrawText("Press SPACE to play sound", 480, 160, 20, LIGHTGRAY);

                // Draw listener (center)
                DrawCircle(640, 360, 20, GREEN);
                DrawText("Listener", 600, 390, 16, GREEN);

                // Draw sound source
                DrawCircle(spatialX, spatialY, 15, RED);
                DrawText("Sound", spatialX - 25, spatialY + 20, 16, RED);

                // Calculate distance
                float spatialDistance = sqrt(pow(spatialX - 640, 2) + pow(spatialY - 360, 2));
                
                // Draw distance indicator
                DrawText(TextFormat("Distance: %.0f", spatialDistance), 50, 650, 20, YELLOW);
                DrawText(TextFormat("Volume: %.0f%%", std::max(0.0f, 100.0f - spatialDistance / 3.0f)), 250, 650, 20, YELLOW);

                // Handle movement
                if (IsKeyDown(KEY_LEFT)) spatialX -= 3.0f;
                if (IsKeyDown(KEY_RIGHT)) spatialX += 3.0f;
                if (IsKeyDown(KEY_UP)) spatialY -= 3.0f;
                if (IsKeyDown(KEY_DOWN)) spatialY += 3.0f;

                // Play spatial sound
                if (IsKeyPressed(KEY_SPACE)) {
                    std::cout << "Playing spatial sound at (" << spatialX << ", " << spatialY << ") distance: " << spatialDistance << std::endl;
                    auto& sources = registry.getComponents<COMPONENT::audio_source>();
                    if (sources[static_cast<size_t>(explosionSound)] && sources[static_cast<size_t>(explosionSound)]->isLoaded) {
                        // Calculate volume based on distance (max 300 pixels)
                        float volumeMult = std::max(0.0f, 1.0f - spatialDistance / 300.0f);
                        std::cout << "  Volume multiplier: " << volumeMult << std::endl;
                        
                        // Only play if volume is above threshold
                        if (volumeMult > 0.01f) {
                            // Update the component's volume (this is what the playback system uses)
                            sources[static_cast<size_t>(explosionSound)]->volume = volumeMult;
                            // The playback system will apply mixer volumes on top of this
                            PlaySound(sources[static_cast<size_t>(explosionSound)]->sound);
                            std::cout << "  Sound played at volume: " << volumeMult << std::endl;
                        } else {
                            std::cout << "  Too far - sound not played" << std::endl;
                        }
                    }
                }
                break;
            }
        }

        // Status bar
        DrawRectangle(0, 0, 1280, 30, {10, 10, 20, 200});
        const std::string sectionName = [currentSection]() -> std::string {
            switch (currentSection) {
                case TestSection::MAIN_MENU: return "Main Menu";
                case TestSection::BASIC_AUDIO: return "Basic Audio";
                case TestSection::MUSIC_STREAMING: return "Music Streaming";
                case TestSection::AUDIO_MIXING: return "Audio Mixing";
                case TestSection::ADVANCED_FEATURES: return "Advanced Features";
                case TestSection::SPATIAL_AUDIO: return "Spatial Audio";
                default: return "";
            }
        }();
        DrawText(TextFormat("Section: %s", sectionName.c_str()), 10, 5, 20, SKYBLUE);
        DrawText(TextFormat("FPS: %d", GetFPS()), 1180, 5, 20, LIME);

        // Instructions
        if (showInstructions && currentSection != TestSection::MAIN_MENU) {
            DrawText("Press ESC to return to menu", 480, 690, 18, GRAY);
        }

        EndDrawing();
    }

    // Cleanup - stop all music first
    auto& sources = registry.getComponents<COMPONENT::audio_source>();
    auto& musicStreams = registry.getComponents<COMPONENT::music_stream>();
    
    // Stop all music before cleanup
    for (size_t i = 0; i < musicStreams.size(); i++) {
        if (musicStreams[i] && musicStreams[i]->isLoaded && musicStreams[i]->isPlaying) {
            StopMusicStream(musicStreams[i]->music);
            musicStreams[i]->isPlaying = false;
        }
    }
    
    SYSTEM::audio_cleanup_system(registry, sources, musicStreams);

    CloseWindow();
    std::cout << "\n=== Audio Test Ended ===" << std::endl;
    return 0;
}
