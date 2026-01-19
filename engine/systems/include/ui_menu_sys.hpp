/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Menu and UI Page Systems
*/

#ifndef UI_MENU_SYS_HPP_
#define UI_MENU_SYS_HPP_

#include "Registry.hpp"
#include "ui_menu.hpp"
#include "ui_input.hpp"
#include "ui_pause_menu.hpp"
#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace system {

            /**
             * @brief Updates button interactions (hover, click)
             */
            void ui_button_interaction_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            );

            /**
             * @brief Updates slider interactions (drag, value change)
             */
            void ui_slider_interaction_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_slider>& sliders
            );

            /**
             * @brief Updates toggle interactions (click to toggle)
             */
            void ui_toggle_interaction_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_toggle>& toggles
            );

            /**
             * @brief Renders all UI panels
             */
            void ui_panel_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_panel>& panels
            );

            /**
             * @brief Renders all UI buttons
             */
            void ui_button_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_button>& buttons
            );

            /**
             * @brief Renders all UI labels
             */
            void ui_label_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_label>& labels
            );

            /**
             * @brief Renders all UI sliders
             */
            void ui_slider_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_slider>& sliders
            );

            /**
             * @brief Renders all UI toggles
             */
            void ui_toggle_render_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::ui_toggle>& toggles
            );

            /**
             * @brief Unified UI render system - renders all UI elements in correct order
             */
            void render_all_ui(rtype::engine::Registry &registry);

            /**
             * @brief Menu page navigation system
             */
            void menu_page_navigation_system(
                rtype::engine::Registry &registry,
                rtype::utils::hybrid_array<rtype::engine::component::menu_page>& pages
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !UI_MENU_SYS_HPP_ */
