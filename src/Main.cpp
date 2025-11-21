/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "Component.hpp"

void position_system(rtype::Registry& registry,
    rtype::sparse_array<component::position> &poss,
    rtype::sparse_array<component::velocity> &vels
) {
    (void)registry;
    float dt = 1.0f / 60.0f;

    for (size_t i = 0; i < poss.size() && i < vels.size(); ++i) {
        auto& pos = poss[i];
        auto& vel = vels[i];

        if (pos && vel) {
            pos->x += vel->vx * dt;
            pos->y += vel->vy * dt;
        }
    }
}

void draw_system(rtype::Registry& registry, sf::RenderWindow& window) {
    auto& positions = registry.get_components<component::position>();
    auto& drawables = registry.get_components<component::drawable>();

    for (size_t i = 0; i < positions.size() && i < drawables.size(); ++i) {
        auto& pos = positions[i];
        auto& draw = drawables[i];

        if (pos && draw) {
            draw->shape.setPosition(pos->x, pos->y);
            window.draw(draw->shape);
        }
    }
}

void control_system(rtype::Registry& registry,
    rtype::sparse_array<component::velocity> &vels,
    rtype::sparse_array<component::controllable> &ctrls)
{
    (void)registry;
    for (size_t i = 0; i < vels.size() && i < ctrls.size(); ++i) {
        auto& vel = vels[i];
        auto& ctrl = ctrls[i];

        if (vel && ctrl) {
            // Reset velocity
            vel->vx = 0;
            vel->vy = 0;

            // Apply input
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
                vel->vy = -ctrl->speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
                vel->vy = ctrl->speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
                vel->vx = -ctrl->speed;
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
                vel->vx = ctrl->speed;
        }
    }
}

int main() {
    // Setup SFML
    sf::RenderWindow window(sf::VideoMode(800, 600), "ECS Demo");
    window.setFramerateLimit(60);

    // Setup ECS
    rtype::Registry registry;
    registry.register_component<component::position>();
    registry.register_component<component::velocity>();
    registry.register_component<component::drawable>();
    registry.register_component<component::controllable>();

    // Register systems
    registry.add_system<component::velocity, component::controllable>(control_system);
    registry.add_system<component::position, component::velocity>(position_system);

    // Create player (controllable)
    rtype::Entity player = registry.spawn_entity();
    registry.add_component(player, component::position{400, 300});
    registry.add_component(player, component::velocity{0, 0});
    registry.add_component(player, component::drawable{{50, 50}, sf::Color::Green});
    registry.add_component(player, component::controllable{200.0f});

    // Create static decorations
    for (int i = 0; i < 5; ++i) {
        rtype::Entity deco = registry.spawn_entity();
        registry.add_component(deco, component::position{100.0f + i * 150.0f, 100.0f});
        registry.add_component(deco, component::drawable{{30, 30}, sf::Color::Red});
    }

    // Create moving enemies
    for (int i = 0; i < 3; ++i) {
        rtype::Entity enemy = registry.spawn_entity();
        registry.add_component(enemy, component::position{200.0f, 200.0f + i * 100.0f});
        registry.add_component(enemy, component::velocity{50.0f + i * 25.0f, 0.0f});
        registry.add_component(enemy, component::drawable{{40, 40}, sf::Color::Yellow});
    }

    // Game loop
    while (window.isOpen()) {
        // Events
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        registry.run_systems();

        // Render
        window.clear();
        draw_system(registry, window);
        window.display();
    }
    return 0;
}
