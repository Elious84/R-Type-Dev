/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Pause Menu Systems - ECS Compliant Stateless Functions
*/

#ifndef UI_PAUSE_MENU_SYS_HPP_
#define UI_PAUSE_MENU_SYS_HPP_

#include "Registry.hpp"
#include "ui_pause_menu.hpp"
#include "ui_menu.hpp"
#include "ui_input.hpp"
#include "aud_audio.hpp"
#include "inp_input_mapping.hpp"

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Pause input system - detects P key and toggles pause state
             *
             * Stateless system that:
             * - Detects P key press (rising edge)
             * - Toggles pause state
             * - Handles ESC for back navigation
             */
            void pause_input_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates
            );

            /**
             * @brief UI visibility system - shows/hides UI elements based on menu state
             *
             * Stateless system that:
             * - Queries current menu state from pause_state component
             * - Shows entities whose ui_menu_tag matches current menu
             * - Hides entities whose ui_menu_tag doesn't match
             */
            void ui_menu_visibility_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates,
                rtype::utils::hybrid_array<component::ui_menu_tag>& menuTags,
                rtype::utils::hybrid_array<component::ui_panel>& panels,
                rtype::utils::hybrid_array<component::ui_button>& buttons,
                rtype::utils::hybrid_array<component::ui_label>& labels,
                rtype::utils::hybrid_array<component::ui_slider>& sliders
            );

            /**
             * @brief UI button action system - handles button clicks and triggers actions
             *
             * Stateless system that:
             * - Detects clicked buttons with ui_button_action component
             * - Triggers navigation or game actions based on actionId
             */
            void ui_button_action_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates,
                rtype::utils::hybrid_array<component::ui_button>& buttons,
                rtype::utils::hybrid_array<component::ui_button_action>& actions
            );

            /**
             * @brief UI slider binding system - syncs sliders with audio mixer
             *
             * Stateless system that:
             * - Updates audio mixer values when sliders change
             * - Syncs slider values from audio mixer on init
             */
            void ui_slider_binding_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::ui_slider>& sliders,
                rtype::utils::hybrid_array<component::ui_slider_binding>& bindings,
                rtype::utils::hybrid_array<component::audio_mixer>& mixers
            );

            /**
             * @brief Pause overlay render system - draws semi-transparent overlay when paused
             */
            void pause_overlay_render_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates
            );

            /**
             * @brief Control rebinding system - handles key rebinding UI
             *
             * Stateless system that:
             * - Detects when a rebind button is clicked
             * - Waits for key input
             * - Updates the control binding
             */
            void ui_control_rebinding_system(
                const float& delta,
                Registry& registry,
                rtype::utils::hybrid_array<component::pause_state>& pauseStates,
                rtype::utils::hybrid_array<component::ui_button>& buttons,
                rtype::utils::hybrid_array<component::ui_control_binding>& controlBindings,
                rtype::utils::hybrid_array<component::input_mapping>& inputMappings
            );

            /**
             * @brief Helper function to get key name from key code
             */
            std::string getKeyName(int keyCode);

            /**
             * @brief Helper function to check if game is currently paused
             */
            bool isGamePaused(Registry& registry);

            /**
             * @brief Helper function to request quit
             */
            bool shouldQuitGame(Registry& registry);

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !UI_PAUSE_MENU_SYS_HPP_ */
