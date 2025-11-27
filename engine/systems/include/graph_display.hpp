/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Display
*/

#ifndef DISPLAY_HPP_
#define DISPLAY_HPP_

#include "Registry.hpp"
#include "phx_position.hpp"
#include "graph_drawable.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
            * @brief Renders all drawable entities to the given SFML window.
            *
            * This system iterates through the registry and draws every entity
            * that has both:
            *   - a `position` component (world coordinates),
            *   - a `drawable` component (sprite or renderable object).
            *
            * For each valid entity, the drawable object is positioned according
            * to its `position` component before being drawn to the provided
            * `sf::RenderWindow`.
            *
            * @param registry Reference to the ECS registry containing the entities
            *        and their components.
            * @param window Reference to the SFML render window used for drawing.
            */
            void draw_system(rtype::engine::Registry& registry, sf::RenderWindow& window);
        }
    }
}

#endif /* !DISPLAY_HPP_ */
