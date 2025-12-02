/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Menu and UI Page Components
*/

#ifndef UI_MENU_HPP_
#define UI_MENU_HPP_

#include <raylib.h>
#include <string>
#include <functional>
#include <vector>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief UI Panel - container for UI elements
             */
            struct ui_panel {
                Rectangle bounds;           ///< Panel position and size
                Color backgroundColor;      ///< Background color
                Color borderColor;          ///< Border color
                float borderThickness;      ///< Border thickness
                bool visible;               ///< Is panel visible
                int zIndex;                 ///< Rendering order (higher = on top)

                ui_panel(Rectangle rect = {0, 0, 200, 300},
                        Color bgColor = {30, 30, 30, 200},
                        Color border = WHITE,
                        float thickness = 2.0f)
                    : bounds(rect), backgroundColor(bgColor), borderColor(border),
                      borderThickness(thickness), visible(true), zIndex(0) {}
            };

            /**
             * @brief UI Button - clickable element
             */
            struct ui_button {
                Rectangle bounds;           ///< Button position and size
                std::string text;           ///< Button text
                Color normalColor;          ///< Normal state color
                Color hoverColor;           ///< Hover state color
                Color pressedColor;         ///< Pressed state color
                Color textColor;            ///< Text color
                int fontSize;               ///< Font size
                bool isHovered;             ///< Is mouse hovering
                bool isPressed;             ///< Is button pressed
                bool visible;               ///< Is button visible
                std::function<void()> onClick; ///< Callback when clicked

                ui_button(Rectangle rect = {0, 0, 150, 40},
                         std::string txt = "Button")
                    : bounds(rect), text(txt),
                      normalColor({60, 60, 60, 255}),
                      hoverColor({80, 80, 80, 255}),
                      pressedColor({40, 40, 40, 255}),
                      textColor(WHITE), fontSize(20),
                      isHovered(false), isPressed(false), visible(true),
                      onClick(nullptr) {}
            };

            /**
             * @brief UI Text Label
             */
            struct ui_label {
                Vector2 position;           ///< Label position
                std::string text;           ///< Label text
                Color color;                ///< Text color
                int fontSize;               ///< Font size
                bool visible;               ///< Is label visible

                ui_label(Vector2 pos = {0, 0}, std::string txt = "Label",
                        Color col = WHITE, int size = 20)
                    : position(pos), text(txt), color(col),
                      fontSize(size), visible(true) {}
            };

            /**
             * @brief UI Slider - for adjusting values
             */
            struct ui_slider {
                Rectangle bounds;           ///< Slider position and size
                float minValue;             ///< Minimum value
                float maxValue;             ///< Maximum value
                float currentValue;         ///< Current value
                Color barColor;             ///< Bar color
                Color handleColor;          ///< Handle color
                bool isDragging;            ///< Is being dragged
                bool visible;               ///< Is slider visible
                std::function<void(float)> onValueChanged; ///< Callback when value changes

                ui_slider(Rectangle rect = {0, 0, 200, 20},
                         float min = 0.0f, float max = 100.0f, float current = 50.0f)
                    : bounds(rect), minValue(min), maxValue(max), currentValue(current),
                      barColor({60, 60, 60, 255}), handleColor({100, 100, 255, 255}),
                      isDragging(false), visible(true), onValueChanged(nullptr) {}
            };

            /**
             * @brief UI Toggle/Checkbox
             */
            struct ui_toggle {
                Rectangle bounds;           ///< Toggle position and size
                bool isOn;                  ///< Toggle state
                Color onColor;              ///< Color when on
                Color offColor;             ///< Color when off
                bool visible;               ///< Is toggle visible
                std::function<void(bool)> onToggle; ///< Callback when toggled

                ui_toggle(Rectangle rect = {0, 0, 40, 20}, bool state = false)
                    : bounds(rect), isOn(state),
                      onColor({100, 255, 100, 255}),
                      offColor({60, 60, 60, 255}),
                      visible(true), onToggle(nullptr) {}
            };

            /**
             * @brief Menu Page State - represents different menu screens
             */
            struct menu_page {
                enum class PageType {
                    MAIN_MENU,
                    SETTINGS,
                    PAUSE,
                    GAMEPLAY,
                    CREDITS,
                    CUSTOM
                };

                PageType currentPage;       ///< Current active page
                PageType previousPage;      ///< Previous page for back navigation
                bool isActive;              ///< Is this page active
                std::string customName;     ///< Custom page name

                menu_page(PageType page = PageType::MAIN_MENU)
                    : currentPage(page), previousPage(page),
                      isActive(false), customName("") {}
            };

            /**
             * @brief UI Interactable - marks entity as UI element that can be interacted with
             */
            struct ui_interactable {
                bool canInteract;           ///< Can this be interacted with
                int priority;               ///< Interaction priority (higher = first)

                ui_interactable(bool interact = true, int prio = 0)
                    : canInteract(interact), priority(prio) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !UI_MENU_HPP_ */
