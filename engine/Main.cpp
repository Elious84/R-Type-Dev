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
#include "phx_colisions.hpp"

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system

int main() {
    // Setup SFML
    sf::RenderWindow window(sf::VideoMode(800, 600), "ECS Demo");
    window.setFramerateLimit(60);

    // Setup ECS
    rtype::engine::Registry registry;
    registry.registerComponent<COMPONENT::position>();
    registry.registerComponent<COMPONENT::velocity>();
    registry.registerComponent<COMPONENT::drawable>();
    registry.registerComponent<COMPONENT::controllable>();
    registry.registerComponent<COMPONENT::colision>();
    registry.registerComponent<COMPONENT::layer>();
    registry.registerComponent<COMPONENT::mask>();
    registry.registerComponent<COMPONENT::rectangular_hitbox>();

    // Register systems
    registry.addSystem<COMPONENT::velocity, COMPONENT::controllable, COMPONENT::colision>(SYSTEM::control_system);
    registry.addSystem<COMPONENT::position, COMPONENT::velocity>(SYSTEM::position_system);
    registry.addSystem<COMPONENT::position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::colision>(SYSTEM::colision_system);

    std::cout << "systems added" << std::endl;

    // Create player (controllable)
    rtype::engine::Entity player = registry.spawnEntity();
    registry.addComponent(player, COMPONENT::position{400, 300});
    registry.addComponent(player, COMPONENT::velocity{0, 0});
    registry.addComponent(player, COMPONENT::drawable{{50, 50}, sf::Color::Green});
    registry.addComponent(player, COMPONENT::controllable{200.0f});
    registry.addComponent(player, COMPONENT::colision{false, false, false, false});
    registry.addComponent(player, COMPONENT::rectangular_hitbox{50, 50});
    registry.addComponent(player, COMPONENT::layer{1});
    registry.addComponent(player, COMPONENT::mask{std::list<unsigned int>{2}});

    // Create static decorations
    for (int i = 0; i < 5; i++) {
        rtype::engine::Entity deco = registry.spawnEntity();
        registry.addComponent(deco, COMPONENT::position{100.0f + i * 150.0f, 100.0f});
        registry.addComponent(deco, COMPONENT::drawable{{30, 30}, sf::Color::Red});
        registry.addComponent(deco, COMPONENT::rectangular_hitbox{30, 30});
        registry.addComponent(deco, COMPONENT::layer{2});
    }

    // Create moving enemies
    for (int i = 0; i < 3; i++) {
        rtype::engine::Entity enemy = registry.spawnEntity();
        registry.addComponent(enemy, COMPONENT::position{200.0f, 200.0f + i * 100.0f});
        registry.addComponent(enemy, COMPONENT::velocity{50.0f + i * 25.0f, 0.0f});
        registry.addComponent(enemy, COMPONENT::drawable{{40, 40}, sf::Color::Yellow});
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
        SYSTEM::draw_system(registry, window);
        window.display();
    }
    return 0;
}
