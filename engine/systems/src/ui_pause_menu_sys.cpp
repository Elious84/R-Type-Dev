/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pause Menu Systems Implementation - ECS Compliant
*/

#include "ui_pause_menu_sys.hpp"
#include "inp_key_bindings.hpp"
#include "controls_manager.hpp"
#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace system {

            // Global quit flag (set by quit button action)
            static bool g_shouldQuit = false;

            void pause_input_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates)
            {
                (void)delta;
                (void)registry;

                // Get configurable pause key
                auto& keyBindings = KeyBindings::getInstance();
                int pauseKey = keyBindings.getKey("pause");

                bool keyPressed = IsKeyDown(pauseKey);
                bool escPressed = IsKeyPressed(KEY_ESCAPE);

                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (!pauseStates[i].has_value()) continue;

                    auto& state = pauseStates[i].value();

                    // Detect pause key press (rising edge)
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
                rtype::utils::hybrid_array<component::pause_state>& pauseStates,
                rtype::utils::hybrid_array<component::ui_menu_tag>& menuTags,
                rtype::utils::hybrid_array<component::ui_panel>& panels,
                rtype::utils::hybrid_array<component::ui_button>& buttons,
                rtype::utils::hybrid_array<component::ui_label>& labels,
                rtype::utils::hybrid_array<component::ui_slider>& sliders)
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
                rtype::utils::hybrid_array<component::pause_state>& pauseStates,
                rtype::utils::hybrid_array<component::ui_button>& buttons,
                rtype::utils::hybrid_array<component::ui_button_action>& actions)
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

                    // Reset button state immediately to prevent re-triggering
                    button.isPressed = false;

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

                    // Only process one button action per frame
                    return;
                }
            }

            void ui_slider_binding_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::ui_slider>& sliders,
                rtype::utils::hybrid_array<component::ui_slider_binding>& bindings,
                rtype::utils::hybrid_array<component::audio_mixer>& mixers)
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
                rtype::utils::hybrid_array<component::pause_state>& pauseStates)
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

            std::string getKeyName(int keyCode)
            {
                switch (keyCode) {
                    case KEY_UP: return "UP";
                    case KEY_DOWN: return "DOWN";
                    case KEY_LEFT: return "LEFT";
                    case KEY_RIGHT: return "RIGHT";
                    case KEY_SPACE: return "SPACE";
                    case KEY_ENTER: return "ENTER";
                    case KEY_ESCAPE: return "ESC";
                    case KEY_LEFT_SHIFT: return "L-SHIFT";
                    case KEY_RIGHT_SHIFT: return "R-SHIFT";
                    case KEY_LEFT_CONTROL: return "L-CTRL";
                    case KEY_RIGHT_CONTROL: return "R-CTRL";
                    case KEY_LEFT_ALT: return "L-ALT";
                    case KEY_RIGHT_ALT: return "R-ALT";
                    case KEY_TAB: return "TAB";
                    case KEY_BACKSPACE: return "BACKSPACE";
                    case KEY_W: return "W";
                    case KEY_A: return "A";
                    case KEY_S: return "S";
                    case KEY_D: return "D";
                    case KEY_Q: return "Q";
                    case KEY_E: return "E";
                    case KEY_R: return "R";
                    case KEY_F: return "F";
                    case KEY_Z: return "Z";
                    case KEY_X: return "X";
                    case KEY_C: return "C";
                    case KEY_V: return "V";
                    case KEY_P: return "P";
                    case KEY_ONE: return "1";
                    case KEY_TWO: return "2";
                    case KEY_THREE: return "3";
                    case KEY_FOUR: return "4";
                    case KEY_FIVE: return "5";
                    default: return "???";
                }
            }

            // Track which binding is waiting for input
            static int g_waitingBindingIndex = -1;

            void ui_control_rebinding_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates,
                rtype::utils::hybrid_array<component::ui_button>& buttons,
                rtype::utils::hybrid_array<component::ui_control_binding>& controlBindings,
                rtype::utils::hybrid_array<component::input_mapping>& inputMappings)
            {
                (void)delta;
                (void)registry;

                // Check if we're in controls menu
                bool inControlsMenu = false;
                for (size_t i = 0; i < pauseStates.size(); ++i) {
                    if (pauseStates[i].has_value() &&
                        pauseStates[i].value().currentMenu == component::MenuState::SETTINGS_CONTROLS) {
                        inControlsMenu = true;
                        break;
                    }
                }

                if (!inControlsMenu) {
                    g_waitingBindingIndex = -1;
                    return;
                }

                // Find the input mapping component (usually on the player entity)
                component::input_mapping* inputMapping = nullptr;
                for (size_t i = 0; i < inputMappings.size(); ++i) {
                    if (inputMappings[i].has_value()) {
                        inputMapping = &inputMappings[i].value();
                        break;
                    }
                }

                // If we're waiting for input, check for key press
                if (g_waitingBindingIndex >= 0) {
                    // Check for any key press
                    for (int key = KEY_SPACE; key <= KEY_KP_EQUAL; ++key) {
                        if (IsKeyPressed(key)) {
                            // Don't allow binding Escape (reserved for menu navigation)
                            if (key == KEY_ESCAPE) {
                                g_waitingBindingIndex = -1;
                                // Reset waiting state on control binding
                                for (size_t i = 0; i < controlBindings.size(); ++i) {
                                    if (controlBindings[i].has_value()) {
                                        controlBindings[i].value().isWaitingForInput = false;
                                    }
                                }
                                return;
                            }

                            // Find the control binding that was waiting
                            size_t bindingIdx = static_cast<size_t>(g_waitingBindingIndex);
                            if (bindingIdx < controlBindings.size() && controlBindings[bindingIdx].has_value()) {
                                auto& binding = controlBindings[bindingIdx].value();

                                // Update the key code
                                int oldKey = binding.keyCode;
                                binding.keyCode = key;
                                binding.isWaitingForInput = false;

                                // Update the button text
                                if (bindingIdx < buttons.size() && buttons[bindingIdx].has_value()) {
                                    buttons[bindingIdx].value().text = std::string(binding.actionName) + ": " + getKeyName(key);
                                }

                                // Update global key bindings (for Lua scripts)
                                auto& keyBindings = KeyBindings::getInstance();
                                if (binding.actionName == "Move Up") keyBindings.setKey("up", key);
                                else if (binding.actionName == "Move Down") keyBindings.setKey("down", key);
                                else if (binding.actionName == "Move Left") keyBindings.setKey("left", key);
                                else if (binding.actionName == "Move Right") keyBindings.setKey("right", key);
                                else if (binding.actionName == "Shoot") keyBindings.setKey("fire", key);
                                else if (binding.actionName == "Pause") keyBindings.setKey("pause", key);

                                // Save controls to file
                                ControlsManager::saveControls();

                                // Update input mapping if available
                                if (inputMapping) {
                                    // Remove old binding
                                    inputMapping->removeBinding(component::input_device::KEYBOARD, oldKey);

                                    // Determine action mask based on action name
                                    uint16_t actionMask = 0;
                                    if (binding.actionName == "Move Up") actionMask = 1;
                                    else if (binding.actionName == "Move Down") actionMask = 2;
                                    else if (binding.actionName == "Move Left") actionMask = 4;
                                    else if (binding.actionName == "Move Right") actionMask = 8;
                                    else if (binding.actionName == "Shoot") actionMask = 16;
                                    else if (binding.actionName == "Pause") actionMask = 32;

                                    inputMapping->addBinding(component::input_device::KEYBOARD, key, actionMask);
                                }
                            }

                            g_waitingBindingIndex = -1;
                            return;
                        }
                    }
                    return;  // Still waiting
                }

                // Check for button clicks to start rebinding
                for (size_t i = 0; i < controlBindings.size(); ++i) {
                    if (!controlBindings[i].has_value()) continue;
                    if (i >= buttons.size() || !buttons[i].has_value()) continue;

                    auto& button = buttons[i].value();
                    auto& binding = controlBindings[i].value();

                    if (!button.visible) continue;

                    // Check if button was clicked
                    if (button.isPressed) {
                        button.isPressed = false;

                        // Start waiting for input
                        binding.isWaitingForInput = true;
                        g_waitingBindingIndex = static_cast<int>(i);

                        // Update button text to show waiting state
                        button.text = binding.actionName + ": Press a key...";
                        return;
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
