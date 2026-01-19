/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Menu and UI Page Systems Implementation
*/

#include "ui_menu_sys.hpp"
#include <algorithm>

namespace rtype {
    namespace engine {
        namespace system {

            // Static flag to prevent click-through when menu changes
            static bool g_clickConsumed = false;

            void ui_button_interaction_system(
                rtype::engine::Registry& registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            ) {
                Vector2 mousePos = GetMousePosition();
                bool mousePressed = IsMouseButtonPressed(MOUSE_LEFT_BUTTON);
                bool mouseReleased = IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

                // Reset click consumed flag when mouse is released
                if (mouseReleased) {
                    g_clickConsumed = false;
                }

                // Get menu tags to check z-index
                auto& menuTags = registry.getComponents<rtype::engine::component::ui_menu_tag>();

                // Find the topmost button under the cursor
                int topmostIndex = -1;
                int highestZIndex = -999999;

                for (size_t i = 0; i < buttons.size(); i++) {
                    auto& button = buttons[i];
                    if (!button || !button->visible) continue;

                    bool isHovered = CheckCollisionPointRec(mousePos, button->bounds);
                    if (isHovered) {
                        int zIndex = 0;
                        if (i < menuTags.size() && menuTags[i]) {
                            zIndex = menuTags[i]->zIndex;
                        }

                        if (zIndex > highestZIndex) {
                            highestZIndex = zIndex;
                            topmostIndex = i;
                        }
                    }
                }

                // Process only the topmost button
                for (size_t i = 0; i < buttons.size(); i++) {
                    auto& button = buttons[i];
                    if (!button || !button->visible) continue;

                    if ((int)i == topmostIndex) {
                        button->isHovered = true;
                        // Only set pressed on actual click, not continuous hold
                        // And only if click hasn't been consumed already
                        if (mousePressed && !g_clickConsumed) {
                            button->isPressed = true;
                            g_clickConsumed = true;  // Consume the click
                            if (button->onClick) {
                                button->onClick();
                            }
                        } else if (!mousePressed) {
                            button->isPressed = false;
                        }
                    } else {
                        button->isHovered = false;
                        button->isPressed = false;
                    }
                }
            }

            void ui_slider_interaction_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_slider>& sliders
            ) {
                Vector2 mousePos = GetMousePosition();
                bool mouseDown = IsMouseButtonDown(MOUSE_LEFT_BUTTON);
                bool mouseReleased = IsMouseButtonReleased(MOUSE_LEFT_BUTTON);

                for (size_t i = 0; i < sliders.size(); i++) {
                    auto& slider = sliders[i];
                    if (!slider || !slider->visible) continue;

                    // Start dragging
                    if (CheckCollisionPointRec(mousePos, slider->bounds) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        slider->isDragging = true;
                    }

                    // Stop dragging
                    if (mouseReleased) {
                        slider->isDragging = false;
                    }

                    // Update value while dragging
                    if (slider->isDragging && mouseDown) {
                        float normalizedX = (mousePos.x - slider->bounds.x) / slider->bounds.width;
                        normalizedX = std::clamp(normalizedX, 0.0f, 1.0f);

                        float newValue = slider->minValue + normalizedX * (slider->maxValue - slider->minValue);

                        if (newValue != slider->currentValue) {
                            slider->currentValue = newValue;
                            if (slider->onValueChanged) {
                                slider->onValueChanged(newValue);
                            }
                        }
                    }
                }
            }

            void ui_toggle_interaction_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_toggle>& toggles
            ) {
                Vector2 mousePos = GetMousePosition();

                for (size_t i = 0; i < toggles.size(); i++) {
                    auto& toggle = toggles[i];
                    if (!toggle || !toggle->visible) continue;

                    if (CheckCollisionPointRec(mousePos, toggle->bounds) && IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        toggle->isOn = !toggle->isOn;
                        if (toggle->onToggle) {
                            toggle->onToggle(toggle->isOn);
                        }
                    }
                }
            }

            void ui_panel_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_panel>& panels
            ) {
                // Collect and sort panels by zIndex
                std::vector<rtype::engine::component::ui_panel*> sortedPanels;
                for (size_t i = 0; i < panels.size(); i++) {
                    if (panels[i] && panels[i]->visible) {
                        sortedPanels.push_back(&(*panels[i]));
                    }
                }

                std::sort(sortedPanels.begin(), sortedPanels.end(),
                    [](const auto* a, const auto* b) { return a->zIndex < b->zIndex; });

                // Render panels
                for (auto* panel : sortedPanels) {
                    DrawRectangleRec(panel->bounds, panel->backgroundColor);
                    DrawRectangleLinesEx(panel->bounds, panel->borderThickness, panel->borderColor);
                }
            }

            void ui_button_render_system(
                rtype::engine::Registry& registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            ) {
                auto& focuses = registry.getComponents<rtype::engine::component::ui_focus>();
                
                for (size_t i = 0; i < buttons.size(); i++) {
                    auto& button = buttons[i];
                    if (!button || !button->visible) continue;

                    // Choose color based on state
                    Color color = button->normalColor;
                    if (button->isPressed) {
                        color = button->pressedColor;
                    } else if (button->isHovered) {
                        color = button->hoverColor;
                    }

                    // Draw button
                    DrawRectangleRec(button->bounds, color);
                    
                    // Draw border - thicker and brighter if focused
                    bool hasFocus = (i < focuses.size() && focuses[i] && focuses[i]->hasFocus);
                    if (hasFocus) {
                        DrawRectangleLinesEx(button->bounds, 3.0f, YELLOW);
                    } else {
                        DrawRectangleLinesEx(button->bounds, 2.0f, WHITE);
                    }

                    // Draw text centered
                    int textWidth = MeasureText(button->text.c_str(), button->fontSize);
                    Vector2 textPos = {
                        button->bounds.x + (button->bounds.width - textWidth) / 2,
                        button->bounds.y + (button->bounds.height - button->fontSize) / 2
                    };
                    DrawText(button->text.c_str(), textPos.x, textPos.y, button->fontSize, button->textColor);
                }
            }

            void ui_label_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_label>& labels
            ) {
                for (size_t i = 0; i < labels.size(); i++) {
                    auto& label = labels[i];
                    if (!label || !label->visible) continue;

                    DrawText(label->text.c_str(), label->position.x, label->position.y,
                            label->fontSize, label->color);
                }
            }

            void ui_slider_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_slider>& sliders
            ) {
                for (size_t i = 0; i < sliders.size(); i++) {
                    auto& slider = sliders[i];
                    if (!slider || !slider->visible) continue;

                    // Draw bar
                    DrawRectangleRec(slider->bounds, slider->barColor);
                    DrawRectangleLinesEx(slider->bounds, 1.0f, WHITE);

                    // Calculate handle position
                    float normalizedValue = (slider->currentValue - slider->minValue) /
                                          (slider->maxValue - slider->minValue);
                    float handleX = slider->bounds.x + normalizedValue * slider->bounds.width;

                    // Draw handle
                    Rectangle handle = {
                        handleX - 5,
                        slider->bounds.y - 2,
                        10,
                        slider->bounds.height + 4
                    };
                    DrawRectangleRec(handle, slider->handleColor);
                    DrawRectangleLinesEx(handle, 1.0f, WHITE);
                }
            }

            void ui_toggle_render_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::ui_toggle>& toggles
            ) {
                for (size_t i = 0; i < toggles.size(); i++) {
                    auto& toggle = toggles[i];
                    if (!toggle || !toggle->visible) continue;

                    Color color = toggle->isOn ? toggle->onColor : toggle->offColor;
                    DrawRectangleRec(toggle->bounds, color);
                    DrawRectangleLinesEx(toggle->bounds, 2.0f, WHITE);

                    // Draw checkmark if on
                    if (toggle->isOn) {
                        DrawText("X", toggle->bounds.x + 8, toggle->bounds.y + 2, 20, BLACK);
                    }
                }
            }

            void render_all_ui(rtype::engine::Registry &registry) {
                // Render in order: panels -> labels -> sliders -> toggles -> buttons (on top)
                auto& panels = registry.getComponents<rtype::engine::component::ui_panel>();
                auto& labels = registry.getComponents<rtype::engine::component::ui_label>();
                auto& sliders = registry.getComponents<rtype::engine::component::ui_slider>();
                auto& toggles = registry.getComponents<rtype::engine::component::ui_toggle>();
                auto& buttons = registry.getComponents<rtype::engine::component::ui_button>();

                ui_panel_render_system(registry, panels);
                ui_label_render_system(registry, labels);
                ui_slider_render_system(registry, sliders);
                ui_toggle_render_system(registry, toggles);
                ui_button_render_system(registry, buttons);
            }

            void menu_page_navigation_system(
                rtype::engine::Registry&,
                rtype::utils::hybrid_array<rtype::engine::component::menu_page>& pages
            ) {
                // Handle ESC key for back navigation
                if (IsKeyPressed(KEY_ESCAPE)) {
                    for (size_t i = 0; i < pages.size(); i++) {
                        auto& page = pages[i];
                        if (page && page->isActive) {
                            page->currentPage = page->previousPage;
                        }
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
