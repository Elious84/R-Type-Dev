/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Input Control Systems Implementation
*/

#include "ui_input_sys.hpp"
#include <algorithm>
#include <vector>

namespace rtype {
    namespace engine {
        namespace system {

            void ui_focus_navigation_system(
                rtype::engine::Registry& registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_focus>& focuses,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            ) {
                // Only run when pause menu is active
                auto& pauseStates = registry.getComponents<rtype::engine::component::pause_state>();
                bool isPaused = false;
                for (size_t i = 0; i < pauseStates.size(); i++) {
                    if (pauseStates[i] && pauseStates[i]->isPaused) {
                        isPaused = true;
                        break;
                    }
                }
                
                if (!isPaused) return;

                // Collect focusable elements (only visible ones)
                std::vector<std::pair<size_t, int>> focusableElements; // <index, tabIndex>
                for (size_t i = 0; i < focuses.size(); i++) {
                    if (focuses[i] && focuses[i]->canReceiveFocus) {
                        // Only include if button is visible
                        if (i < buttons.size() && buttons[i] && buttons[i]->visible) {
                            focusableElements.push_back({i, focuses[i]->tabIndex});
                        }
                    }
                }

                if (focusableElements.empty()) return;

                // Sort by tab index
                std::sort(focusableElements.begin(), focusableElements.end(),
                    [](const auto& a, const auto& b) { return a.second < b.second; });

                // Find current focus
                int currentIndex = -1;
                for (size_t i = 0; i < focusableElements.size(); i++) {
                    if (focuses[focusableElements[i].first]->hasFocus) {
                        currentIndex = i;
                        break;
                    }
                }

                // Handle Tab navigation
                if (IsKeyPressed(KEY_TAB)) {
                    if (currentIndex >= 0) {
                        focuses[focusableElements[currentIndex].first]->hasFocus = false;
                    }

                    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) {
                        // Shift+Tab = previous
                        currentIndex = (currentIndex - 1 + focusableElements.size()) % focusableElements.size();
                    } else {
                        // Tab = next
                        currentIndex = (currentIndex + 1) % focusableElements.size();
                    }

                    focuses[focusableElements[currentIndex].first]->hasFocus = true;
                }

                // Handle arrow key navigation
                if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_RIGHT)) {
                    if (currentIndex >= 0) {
                        focuses[focusableElements[currentIndex].first]->hasFocus = false;
                    }
                    currentIndex = (currentIndex + 1) % focusableElements.size();
                    focuses[focusableElements[currentIndex].first]->hasFocus = true;
                }

                if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_LEFT)) {
                    if (currentIndex >= 0) {
                        focuses[focusableElements[currentIndex].first]->hasFocus = false;
                    }
                    currentIndex = (currentIndex - 1 + focusableElements.size()) % focusableElements.size();
                    focuses[focusableElements[currentIndex].first]->hasFocus = true;
                }

                // Activate focused button with Enter or Space
                if (currentIndex >= 0 && (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))) {
                    size_t focusedIndex = focusableElements[currentIndex].first;
                    if (buttons[focusedIndex] && buttons[focusedIndex]->onClick) {
                        buttons[focusedIndex]->onClick();
                    }
                    // Also trigger button press state for visual feedback
                    if (buttons[focusedIndex]) {
                        buttons[focusedIndex]->isPressed = true;
                    }
                }

                // Visual feedback: highlight focused button
                for (size_t i = 0; i < focusableElements.size(); i++) {
                    size_t idx = focusableElements[i].first;
                    if (buttons[idx]) {
                        if (focuses[idx]->hasFocus) {
                            // Add visual indicator for focused button - brighter hover color
                            buttons[idx]->isHovered = true;
                        }
                    }
                }
            }

            void input_context_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::input_context>& contexts
            ) {
                for (size_t i = 0; i < contexts.size(); i++) {
                    auto& ctx = contexts[i];
                    if (!ctx) continue;

                    // Update blocking flags based on context
                    switch (ctx->currentContext) {
                        case component::input_context::Context::GAMEPLAY:
                            ctx->blockGameInput = false;
                            ctx->blockUIInput = true;
                            break;

                        case component::input_context::Context::UI_MENU:
                        case component::input_context::Context::UI_TEXT_INPUT:
                            ctx->blockGameInput = true;
                            ctx->blockUIInput = false;
                            break;

                        case component::input_context::Context::PAUSED:
                            ctx->blockGameInput = true;
                            ctx->blockUIInput = false;
                            break;

                        case component::input_context::Context::CUTSCENE:
                            ctx->blockGameInput = true;
                            ctx->blockUIInput = true;
                            break;
                    }
                }
            }

            void hotkey_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::hotkey>& hotkeys
            ) {
                bool ctrlDown = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL);
                bool shiftDown = IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT);
                bool altDown = IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT);

                for (size_t i = 0; i < hotkeys.size(); i++) {
                    auto& hotkey = hotkeys[i];
                    if (!hotkey || !hotkey->enabled || !hotkey->onPressed) continue;

                    // Check if key is pressed
                    if (!IsKeyPressed(hotkey->key)) continue;

                    // Check modifiers
                    bool modifiersMatch = true;
                    if (hotkey->requireCtrl && !ctrlDown) modifiersMatch = false;
                    if (hotkey->requireShift && !shiftDown) modifiersMatch = false;
                    if (hotkey->requireAlt && !altDown) modifiersMatch = false;

                    // Trigger callback if all conditions met
                    if (modifiersMatch) {
                        hotkey->onPressed();
                    }
                }
            }

            void ui_cursor_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_cursor>& cursors,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            ) {
                Vector2 mousePos = GetMousePosition();

                for (size_t i = 0; i < cursors.size(); i++) {
                    auto& cursor = cursors[i];
                    if (!cursor || !cursor->visible) continue;

                    cursor->position = mousePos;

                    // Check if hovering over any button
                    bool hoveringButton = false;
                    for (size_t j = 0; j < buttons.size(); j++) {
                        auto& button = buttons[j];
                        if (!button || !button->visible) continue;

                        if (CheckCollisionPointRec(mousePos, button->bounds)) {
                            hoveringButton = true;
                            break;
                        }
                    }

                    // Update cursor type
                    if (hoveringButton) {
                        cursor->currentType = component::ui_cursor::CursorType::POINTER;
                    } else {
                        cursor->currentType = component::ui_cursor::CursorType::DEFAULT;
                    }

                    // Apply cursor type (Raylib cursor modes)
                    switch (cursor->currentType) {
                        case component::ui_cursor::CursorType::DEFAULT:
                            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                            break;
                        case component::ui_cursor::CursorType::POINTER:
                            SetMouseCursor(MOUSE_CURSOR_POINTING_HAND);
                            break;
                        case component::ui_cursor::CursorType::TEXT:
                            SetMouseCursor(MOUSE_CURSOR_IBEAM);
                            break;
                        case component::ui_cursor::CursorType::CROSSHAIR:
                            SetMouseCursor(MOUSE_CURSOR_CROSSHAIR);
                            break;
                        case component::ui_cursor::CursorType::RESIZE:
                            SetMouseCursor(MOUSE_CURSOR_RESIZE_ALL);
                            break;
                        case component::ui_cursor::CursorType::DISABLED:
                            SetMouseCursor(MOUSE_CURSOR_NOT_ALLOWED);
                            break;
                        default:
                            SetMouseCursor(MOUSE_CURSOR_DEFAULT);
                            break;
                    }
                }
            }

            void gamepad_ui_navigation_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_navigation>& navigations,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            ) {
                int gamepadId = 0; // Use first gamepad
                if (!IsGamepadAvailable(gamepadId)) return;

                for (size_t i = 0; i < navigations.size(); i++) {
                    auto& nav = navigations[i];
                    if (!nav) continue;

                    // Update cooldown timer
                    if (nav->cooldownTimer > 0) {
                        nav->cooldownTimer -= GetFrameTime();
                        continue;
                    }

                    // D-pad navigation
                    bool moveDown = IsGamepadButtonPressed(gamepadId, GAMEPAD_BUTTON_LEFT_FACE_DOWN);
                    bool moveUp = IsGamepadButtonPressed(gamepadId, GAMEPAD_BUTTON_LEFT_FACE_UP);
                    bool confirm = IsGamepadButtonPressed(gamepadId, GAMEPAD_BUTTON_RIGHT_FACE_DOWN); // A button

                    if (moveDown) {
                        nav->currentFocusIndex++;
                        if (nav->wrapAround && nav->currentFocusIndex >= nav->totalFocusableElements) {
                            nav->currentFocusIndex = 0;
                        }
                        nav->cooldownTimer = nav->navigationCooldown;
                    }

                    if (moveUp) {
                        nav->currentFocusIndex--;
                        if (nav->wrapAround && nav->currentFocusIndex < 0) {
                            nav->currentFocusIndex = nav->totalFocusableElements - 1;
                        }
                        nav->cooldownTimer = nav->navigationCooldown;
                    }

                    // Activate button on confirm
                    if (confirm && nav->currentFocusIndex >= 0 && nav->currentFocusIndex < (int)buttons.size()) {
                        auto& button = buttons[nav->currentFocusIndex];
                        if (button && button->visible && button->onClick) {
                            button->onClick();
                        }
                    }
                }
            }

            void input_blocker_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::input_context>&
            ) {
                // // Check if any context is blocking game input
                // bool blockGame = false;
                // for (size_t i = 0; i < contexts.size(); i++) {
                //     if (contexts[i] && contexts[i]->blockGameInput) {
                //         blockGame = true;
                //         break;
                //     }
                // }

                // // In a real implementation, you would disable controllable components
                // // or set a global flag that control systems check
                // (void)blockGame; // Suppress unused warning
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
