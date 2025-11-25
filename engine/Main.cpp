/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#include "Entity.hpp"
#include "Registry.hpp"
#include "utl_controllable.hpp"
#include "graph_drawable.hpp"
#include "phx_position.hpp"
#include "phx_velocity.hpp"
#include "graph_display.hpp"
#include "utl_inputs.hpp"
#include "phx_physics.hpp"

int main() {
    // Setup SFML
    sf::RenderWindow window(sf::VideoMode(800, 600), "ECS Demo");
    window.setFramerateLimit(60);

    // Setup ECS
    rtype::engine::Registry registry;
    registry.registerComponent<rtype::engine::component::position>();
    registry.registerComponent<rtype::engine::component::velocity>();
    registry.registerComponent<rtype::engine::component::drawable>();
    registry.registerComponent<rtype::engine::component::controllable>();

    // Register systems
    registry.addSystem<rtype::engine::component::velocity, rtype::engine::component::controllable>(rtype::engine::system::control_system);
    registry.addSystem<rtype::engine::component::position, rtype::engine::component::velocity>(rtype::engine::system::position_system);

    // Create player (controllable)
    rtype::engine::Entity player = registry.spawnEntity();
    registry.addComponent(player, rtype::engine::component::position{400, 300});
    registry.addComponent(player, rtype::engine::component::velocity{0, 0});
    registry.addComponent(player, rtype::engine::component::drawable{{50, 50}, sf::Color::Green});
    registry.addComponent(player, rtype::engine::component::controllable{200.0f});

    // Create static decorations
    for (int i = 0; i < 5; i++) {
        rtype::engine::Entity deco = registry.spawnEntity();
        registry.addComponent(deco, rtype::engine::component::position{100.0f + i * 150.0f, 100.0f});
        registry.addComponent(deco, rtype::engine::component::drawable{{30, 30}, sf::Color::Red});
    }

    // Create moving enemies
    for (int i = 0; i < 3; i++) {
        rtype::engine::Entity enemy = registry.spawnEntity();
        registry.addComponent(enemy, rtype::engine::component::position{200.0f, 200.0f + i * 100.0f});
        registry.addComponent(enemy, rtype::engine::component::velocity{50.0f + i * 25.0f, 0.0f});
        registry.addComponent(enemy, rtype::engine::component::drawable{{40, 40}, sf::Color::Yellow});
    }

    // Game loop
    while (window.isOpen()) {
        // Events
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        registry.runSystems();

        // Render
        window.clear();
        rtype::engine::system::draw_system(registry, window);
        window.display();
    }
    return 0;
}
