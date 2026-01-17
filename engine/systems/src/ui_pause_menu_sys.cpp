/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pause Menu Systems Implementation - ECS Compliant
*/

#include "ui_pause_menu_sys.hpp"
#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace system {

            // Global quit flag (set by quit button action)
            static bool g_shouldQuit = false;

            void pause_input_system(
                const float& delta,
                Registry& registry,
                containers::hybrid_array<component::pause_state>& pauseStates)
            {
                (void)delta;
                (void)registry;

                bool keyPressed = IsKeyDown(KEY_P);
                bool escPressed = IsKeyPressed(KEY_ESCAPE);

                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (!pauseStates[i].has_value()) continue;

                    auto& state = pauseStates[i].value();

                    // Detect P key press (rising edge)
                    if (keyPressed && !state.keyWasPressed) {
                        state.isPaused = !state.isPaused;
                        if (state.isPaused) {
                            state.currentMenu = component::MenuState::PAUSE_MAIN;
                            state.previousMenu = component::MenuState::HIDDEN;
                        } else {
                            state.currentMenu = component::MenuState::HIDDEN;
                            state.previousMenu = component::MenuState::HIDDEN;
                        }
                    }
                    state.keyWasPressed = keyPressed;

                    // Handle ESC for back navigation
                    if (escPressed && state.isPaused) {
                        switch (state.currentMenu) {
                            case component::MenuState::PAUSE_MAIN:
                                // ESC on main pause menu closes it
                                state.isPaused = false;
                                state.currentMenu = component::MenuState::HIDDEN;
                                break;
                            case component::MenuState::SETTINGS:
                                state.currentMenu = component::MenuState::PAUSE_MAIN;
                                break;
                            case component::MenuState::SETTINGS_SOUND:
                            case component::MenuState::SETTINGS_CONTROLS:
                                state.currentMenu = component::MenuState::SETTINGS;
                                break;
                            default:
                                break;
                        }
                    }
                }
            }

            void ui_menu_visibility_system(
                const float& delta,
                Registry& registry,
                containers::hybrid_array<component::pause_state>& pauseStates,
                containers::hybrid_array<component::ui_menu_tag>& menuTags,
                containers::hybrid_array<component::ui_panel>& panels,
                containers::hybrid_array<component::ui_button>& buttons,
                containers::hybrid_array<component::ui_label>& labels,
                containers::hybrid_array<component::ui_slider>& sliders)
            {
                (void)delta;

                // Get current menu state
                component::MenuState currentMenu = component::MenuState::HIDDEN;
                component::MenuState previousMenu = component::MenuState::HIDDEN;
                bool isPaused = false;

                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (pauseStates[i].has_value()) {
                        currentMenu = pauseStates[i].value().currentMenu;
                        previousMenu = pauseStates[i].value().previousMenu;
                        isPaused = pauseStates[i].value().isPaused;
                        break;
                    }
                }

                // Check if menu changed
                bool menuChanged = (currentMenu != previousMenu);

                // Update visibility for all tagged UI elements
                auto& focuses = registry.getComponents<component::ui_focus>();
                bool firstButtonFocused = false;
                
                for (size_t i = 0; i < menuTags.size(); ++i) {
                    if (!menuTags[i].has_value()) continue;

                    bool shouldBeVisible = isPaused && (menuTags[i].value().belongsTo == currentMenu);

                    // Update panel visibility
                    if (i < panels.size() && panels[i].has_value()) {
                        panels[i].value().visible = shouldBeVisible;
                    }

                    // Update button visibility and focus
                    if (i < buttons.size() && buttons[i].has_value()) {
                        buttons[i].value().visible = shouldBeVisible;
                        
                        // Reset focus when menu changes
                        if (menuChanged && i < focuses.size() && focuses[i].has_value()) {
                            if (shouldBeVisible && !firstButtonFocused) {
                                focuses[i].value().hasFocus = true;
                                firstButtonFocused = true;
                            } else {
                                focuses[i].value().hasFocus = false;
                            }
                        }
                    }

                    // Update label visibility
                    if (i < labels.size() && labels[i].has_value()) {
                        labels[i].value().visible = shouldBeVisible;
                    }

                    // Update slider visibility
                    if (i < sliders.size() && sliders[i].has_value()) {
                        sliders[i].value().visible = shouldBeVisible;
                    }
                }
                
                // Update previous menu state
                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (pauseStates[i].has_value()) {
                        pauseStates[i].value().previousMenu = currentMenu;
                        break;
                    }
                }
            }

            void ui_button_action_system(
                const float& delta,
                Registry& registry,
                containers::hybrid_array<component::pause_state>& pauseStates,
                containers::hybrid_array<component::ui_button>& buttons,
                containers::hybrid_array<component::ui_button_action>& actions)
            {
                (void)delta;
                (void)registry;

                // Find pause state entity
                component::pause_state* pauseState = nullptr;
                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (pauseStates[i].has_value()) {
                        pauseState = &pauseStates[i].value();
                        break;
                    }
                }

                if (!pauseState || !pauseState->isPaused) return;

                // Check for button clicks with actions
                for (size_t i = 0; i < actions.size(); ++i) {
                    if (!actions[i].has_value()) continue;
                    if (i >= buttons.size() || !buttons[i].has_value()) continue;

                    auto& button = buttons[i].value();
                    auto& action = actions[i].value();

                    // Only process visible, pressed buttons
                    if (!button.visible || !button.isPressed) continue;

                    // Handle actions by ID
                    if (action.actionId == "resume") {
                        pauseState->isPaused = false;
                        pauseState->currentMenu = component::MenuState::HIDDEN;
                    }
                    else if (action.actionId == "settings") {
                        pauseState->previousMenu = pauseState->currentMenu;
                        pauseState->currentMenu = component::MenuState::SETTINGS;
                    }
                    else if (action.actionId == "sound") {
                        pauseState->previousMenu = pauseState->currentMenu;
                        pauseState->currentMenu = component::MenuState::SETTINGS_SOUND;
                    }
                    else if (action.actionId == "controls") {
                        pauseState->previousMenu = pauseState->currentMenu;
                        pauseState->currentMenu = component::MenuState::SETTINGS_CONTROLS;
                    }
                    else if (action.actionId == "back") {
                        // Navigate back based on current menu
                        switch (pauseState->currentMenu) {
                            case component::MenuState::SETTINGS:
                                pauseState->currentMenu = component::MenuState::PAUSE_MAIN;
                                break;
                            case component::MenuState::SETTINGS_SOUND:
                            case component::MenuState::SETTINGS_CONTROLS:
                                pauseState->currentMenu = component::MenuState::SETTINGS;
                                break;
                            default:
                                break;
                        }
                    }
                    else if (action.actionId == "quit") {
                        g_shouldQuit = true;
                    }

                    // Reset button state after processing
                    button.isPressed = false;
                }
            }

            void ui_slider_binding_system(
                const float& delta,
                Registry& registry,
                containers::hybrid_array<component::ui_slider>& sliders,
                containers::hybrid_array<component::ui_slider_binding>& bindings,
                containers::hybrid_array<component::audio_mixer>& mixers)
            {
                (void)delta;
                (void)registry;

                // Find audio mixer
                component::audio_mixer* mixer = nullptr;
                for (size_t i = 0; i < mixers.size(); ++i) {
                    if (mixers[i].has_value()) {
                        mixer = &mixers[i].value();
                        break;
                    }
                }

                if (!mixer) return;

                // Sync sliders with mixer
                for (size_t i = 0; i < bindings.size(); ++i) {
                    if (!bindings[i].has_value()) continue;
                    if (i >= sliders.size() || !sliders[i].has_value()) continue;

                    auto& binding = bindings[i].value();
                    auto& slider = sliders[i].value();

                    if (!slider.visible) continue;

                    // If slider is being dragged, update mixer
                    if (slider.isDragging) {
                        float normalizedValue = (slider.currentValue - slider.minValue) /
                                               (slider.maxValue - slider.minValue);

                        switch (binding.binding) {
                            case component::ui_slider_binding::BindingType::MASTER_VOLUME:
                                mixer->masterVolume = normalizedValue;
                                SetMasterVolume(normalizedValue);
                                break;
                            case component::ui_slider_binding::BindingType::MUSIC_VOLUME:
                                mixer->musicVolume = normalizedValue;
                                break;
                            case component::ui_slider_binding::BindingType::SFX_VOLUME:
                                mixer->sfxVolume = normalizedValue;
                                break;
                            default:
                                break;
                        }
                    }
                }
            }

            void pause_overlay_render_system(
                const float& delta,
                Registry& registry,
                containers::hybrid_array<component::pause_state>& pauseStates)
            {
                (void)delta;
                (void)registry;

                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (!pauseStates[i].has_value()) continue;

                    if (pauseStates[i].value().isPaused) {
                        // Draw semi-transparent overlay
                        DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(),
                                      Color{0, 0, 0, 180});
                        break;
                    }
                }
            }

            bool isGamePaused(Registry& registry)
            {
                auto& pauseStates = registry.getComponents<component::pause_state>();

                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (pauseStates[i].has_value()) {
                        return pauseStates[i].value().isPaused;
                    }
                }
                return false;
            }

            bool shouldQuitGame(Registry& registry)
            {
                (void)registry;
                return g_shouldQuit;
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
