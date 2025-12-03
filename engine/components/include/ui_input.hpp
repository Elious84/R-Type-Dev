/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Input Components
*/

#ifndef UI_INPUT_HPP_
#define UI_INPUT_HPP_

#include "Entity.hpp"
#include <raylib.h>
#include <vector>
#include <functional>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief UI Focus - marks which UI element has keyboard/gamepad focus
             */
            struct ui_focus {
                bool hasFocus;              ///< Does this element have focus
                int tabIndex;               ///< Tab order (lower = earlier)
                bool canReceiveFocus;       ///< Can this element be focused

                ui_focus(bool focus = false, int index = 0)
                    : hasFocus(focus), tabIndex(index), canReceiveFocus(true) {}
            };

            /**
             * @brief Input Context - controls which input systems are active
             */
            struct input_context {
                enum class Context {
                    GAMEPLAY,       ///< Normal game controls active
                    UI_MENU,        ///< Menu navigation active, game controls disabled
                    UI_TEXT_INPUT,  ///< Text input active
                    PAUSED,         ///< Game paused, limited controls
                    CUTSCENE        ///< Cutscene playing, skip only
                };

                Context currentContext;     ///< Current input context
                Context previousContext;    ///< Previous context for restoration
                bool blockGameInput;        ///< Block game controls
                bool blockUIInput;          ///< Block UI controls

                input_context(Context ctx = Context::GAMEPLAY)
                    : currentContext(ctx), previousContext(ctx),
                      blockGameInput(false), blockUIInput(false) {}
            };

            /**
             * @brief Hotkey - keyboard shortcut for actions
             */
            struct hotkey {
                int key;                    ///< Key code (KEY_F1, KEY_ESCAPE, etc.)
                bool requireCtrl;           ///< Requires CTRL modifier
                bool requireShift;          ///< Requires SHIFT modifier
                bool requireAlt;            ///< Requires ALT modifier
                std::function<void()> onPressed; ///< Callback when pressed
                bool enabled;               ///< Is hotkey enabled

                hotkey(int keyCode = KEY_NULL)
                    : key(keyCode), requireCtrl(false), requireShift(false),
                      requireAlt(false), onPressed(nullptr), enabled(true) {}
            };

            /**
             * @brief Custom Cursor - visual cursor state for UI
             */
            struct ui_cursor {
                enum class CursorType {
                    DEFAULT,
                    POINTER,        ///< Hand pointer for clickable
                    TEXT,           ///< I-beam for text input
                    CROSSHAIR,      ///< Crosshair for aiming
                    RESIZE,         ///< Resize arrows
                    WAIT,           ///< Loading/wait
                    DISABLED        ///< Not allowed
                };

                CursorType currentType;     ///< Current cursor type
                bool visible;               ///< Is cursor visible
                Vector2 position;           ///< Cursor position
                Color color;                ///< Cursor color

                ui_cursor()
                    : currentType(CursorType::DEFAULT), visible(true),
                      position{0, 0}, color(WHITE) {}
            };

            /**
             * @brief UI Navigation State - tracks navigation through UI elements
             */
            struct ui_navigation {
                int currentFocusIndex;      ///< Currently focused element index
                int totalFocusableElements; ///< Total number of focusable elements
                bool wrapAround;            ///< Wrap to start/end when navigating
                float navigationCooldown;   ///< Cooldown between navigation inputs
                float cooldownTimer;        ///< Current cooldown timer

                ui_navigation()
                    : currentFocusIndex(0), totalFocusableElements(0),
                      wrapAround(true), navigationCooldown(0.15f), cooldownTimer(0.0f) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !UI_INPUT_HPP_ */
