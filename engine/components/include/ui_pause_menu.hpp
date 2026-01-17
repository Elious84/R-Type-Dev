/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pause Menu Components - ECS Compliant
*/

#ifndef UI_PAUSE_MENU_HPP_
#define UI_PAUSE_MENU_HPP_

#include <string>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Menu State enumeration for pause menu navigation
             */
            enum class MenuState {
                HIDDEN = 0,
                PAUSE_MAIN = 1,
                SETTINGS = 2,
                SETTINGS_SOUND = 3,
                SETTINGS_CONTROLS = 4
            };

            /**
             * @brief Global pause state component (singleton-like)
             *
             * Attach this to a single entity to track the global pause state.
             * Systems will query this component to determine if game is paused.
             */
            struct pause_state {
                bool isPaused;                  ///< Is the game currently paused
                MenuState currentMenu;          ///< Current active menu
                MenuState previousMenu;         ///< Previous menu for back navigation
                bool keyWasPressed;             ///< Track P key state for edge detection
                bool pauseChangedFromNetwork;   ///< True if last pause change came from network

                pause_state()
                    : isPaused(false),
                      currentMenu(MenuState::HIDDEN),
                      previousMenu(MenuState::HIDDEN),
                      keyWasPressed(false),
                      pauseChangedFromNetwork(false) {}
            };

            /**
             * @brief Tag component to mark which menu an entity belongs to
             *
             * Used by the visibility system to show/hide UI elements
             * based on the current menu state.
             */
            struct ui_menu_tag {
                MenuState belongsTo;            ///< Which menu this entity belongs to
                int zIndex;                     ///< Rendering order (higher = on top)

                ui_menu_tag(MenuState menu = MenuState::PAUSE_MAIN, int z = 0)
                    : belongsTo(menu), zIndex(z) {}
            };

            /**
             * @brief Button action identifier for Lua callback mapping
             */
            struct ui_button_action {
                std::string actionId;           ///< Action identifier (e.g., "resume", "settings", "quit")

                ui_button_action(std::string id = "")
                    : actionId(id) {}
            };

            /**
             * @brief Slider binding for volume control
             */
            struct ui_slider_binding {
                enum class BindingType {
                    MASTER_VOLUME,
                    MUSIC_VOLUME,
                    SFX_VOLUME,
                    CUSTOM
                };

                BindingType binding;            ///< What this slider controls
                std::string customId;           ///< Custom binding identifier

                ui_slider_binding(BindingType type = BindingType::CUSTOM, std::string id = "")
                    : binding(type), customId(id) {}
            };

            /**
             * @brief Control binding display component
             */
            struct ui_control_binding {
                std::string actionName;         ///< Display name of the action
                int keyCode;                    ///< Current key code
                bool isWaitingForInput;         ///< Waiting for rebind

                ui_control_binding(std::string name = "", int key = 0)
                    : actionName(name), keyCode(key), isWaitingForInput(false) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !UI_PAUSE_MENU_HPP_ */
