/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Display
*/

#ifndef DISPLAY_HPP_
#define DISPLAY_HPP_

#include "Registry.hpp"
#include "Position.hpp"
#include "Drawable.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            void draw_system(rtype::engine::Registry& registry, sf::RenderWindow& window);
        }
    }
}

#endif /* !DISPLAY_HPP_ */
