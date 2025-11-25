/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UI Components Implementation
*/

#include "graph_ui.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            // ========== health_bar implementation ==========

            health_bar::health_bar(float current, float max)
                : currentHealth(current), maxHealth(max) {}

        } // namespace component
    } // namespace engine
} // namespace rtype
