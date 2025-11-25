/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Components
*/

#ifndef GRAPH_UI_HPP_
#define GRAPH_UI_HPP_

#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Health bar component for visual health display
             */
            struct health_bar {
                float currentHealth{100.0f};    ///< Current health value
                float maxHealth{100.0f};        ///< Maximum health value
                Vector2 size{50.0f, 5.0f};     ///< Bar size
                Vector2 offset{0.0f, -20.0f};  ///< Offset from entity position
                Color fillColor{GREEN};         ///< Fill color
                Color backgroundColor{RED};     ///< Background color
                Color borderColor{BLACK};       ///< Border color
                float borderThickness{1.0f};    ///< Border thickness
                bool visible{true};             ///< Is bar visible

                /**
                 * @brief Default constructor
                 */
                health_bar() = default;

                /**
                 * @brief Constructor with health values
                 * @param current Current health
                 * @param max Maximum health
                 */
                health_bar(float current, float max);
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_UI_HPP_ */
