/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Input Control Systems
*/

#ifndef UI_INPUT_SYS_HPP_
#define UI_INPUT_SYS_HPP_

#include "Registry.hpp"
#include "ui_input.hpp"
#include "ui_menu.hpp"
#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief UI Focus Navigation System
             *
             * Handles keyboard/gamepad navigation through UI elements using Tab/Arrow keys.
             * Updates focus state and allows Enter/Space to activate focused elements.
             */
            void ui_focus_navigation_system(
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::ui_focus>& focuses,
                containers::hybrid_array<rtype::engine::component::ui_button>& buttons
            );

            /**
             * @brief Input Context Management System
             *
             * Manages input contexts and blocks/unblocks game or UI input based on state.
             * Automatically switches contexts when entering/exiting menus.
             */
            void input_context_system(
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::input_context>& contexts
            );

            /**
             * @brief Hotkey System
             *
             * Processes global hotkeys and triggers their callbacks.
             * Checks for modifier keys (Ctrl, Shift, Alt) and key combinations.
             */
            void hotkey_system(
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::hotkey>& hotkeys
            );

            /**
             * @brief UI Cursor System
             *
             * Updates cursor appearance based on what UI element is being hovered.
             * Changes cursor type for buttons, text fields, etc.
             */
            void ui_cursor_system(
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::ui_cursor>& cursors,
                containers::hybrid_array<rtype::engine::component::ui_button>& buttons
            );

            /**
             * @brief Gamepad UI Navigation System
             *
             * Handles D-pad/analog stick navigation through UI elements.
             * Maps gamepad buttons to UI actions (A = confirm, B = back, etc.)
             */
            void gamepad_ui_navigation_system(
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::ui_navigation>& navigations,
                containers::hybrid_array<rtype::engine::component::ui_button>& buttons
            );

            /**
             * @brief Input Blocker System
             *
             * Blocks game input when UI is active and vice versa.
             * Prevents accidental game actions while in menus.
             */
            void input_blocker_system(
                rtype::engine::Registry& registry,
                containers::hybrid_array<rtype::engine::component::input_context>& contexts,
                containers::hybrid_array<rtype::engine::component::controllable>& controllables
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !UI_INPUT_SYS_HPP_ */
