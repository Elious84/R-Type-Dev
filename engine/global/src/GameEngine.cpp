/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "GameEngine.hpp"

rtype::engine::GameEngine::GameEngine():
    _registry()
{
    // Register components
    this->_registry.registerComponent<COMPONENT::position>();
    this->_registry.registerComponent<COMPONENT::velocity>();
    this->_registry.registerComponent<COMPONENT::drawable>();
    this->_registry.registerComponent<COMPONENT::controllable>();
    this->_registry.registerComponent<COMPONENT::colision>();
    this->_registry.registerComponent<COMPONENT::layer>();
    this->_registry.registerComponent<COMPONENT::mask>();
    this->_registry.registerComponent<COMPONENT::rectangular_hitbox>();

    // Register systems
    this->_registry.addSystem<COMPONENT::velocity, COMPONENT::controllable, COMPONENT::colision>(SYS_TYPE::SIMULATION, SYSTEM::control_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::colision>(SYS_TYPE::SIMULATION, SYSTEM::colision_system);
    this->spawnEntities();
}

rtype::engine::GameEngine::~GameEngine()
{
}

void rtype::engine::GameEngine::run()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "ECS Demo");
    window.setFramerateLimit(60);

    // Game loop
    while (window.isOpen()) {
        // Events
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, 10);

        // Render
        window.clear();
        SYSTEM::draw_system(this->_registry, window);
        window.display();
    }
}

void rtype::engine::GameEngine::spawnEntities()
{
    // Create player (controllable)
    rtype::engine::Entity player = this->_registry.spawnEntity();
    this->_registry.addComponent(player, COMPONENT::position{400, 300});
    this->_registry.addComponent(player, COMPONENT::velocity{0, 0});
    this->_registry.addComponent(player, COMPONENT::drawable{{50, 50}, sf::Color::Green});
    this->_registry.addComponent(player, COMPONENT::controllable{200.0f});
    this->_registry.addComponent(player, COMPONENT::colision{false, false, false, false});
    this->_registry.addComponent(player, COMPONENT::rectangular_hitbox{50, 50});
    this->_registry.addComponent(player, COMPONENT::layer{std::list<unsigned int>{1}});
    this->_registry.addComponent(player, COMPONENT::mask{std::list<unsigned int>{2}});

    // Create static decorations
    for (int i = 0; i < 5; i++) {
        rtype::engine::Entity deco = this->_registry.spawnEntity();
        this->_registry.addComponent(deco, COMPONENT::position{100.0f + i * 150.0f, 100.0f});
        this->_registry.addComponent(deco, COMPONENT::drawable{{30, 30}, sf::Color::Red});
        this->_registry.addComponent(deco, COMPONENT::rectangular_hitbox{30, 30});
        this->_registry.addComponent(deco, COMPONENT::layer{std::list<unsigned int>{2}});
    }

    // Create moving enemies
    for (int i = 0; i < 3; i++) {
        rtype::engine::Entity enemy = this->_registry.spawnEntity();
        this->_registry.addComponent(enemy, COMPONENT::position{200.0f, 200.0f + i * 100.0f});
        this->_registry.addComponent(enemy, COMPONENT::velocity{50.0f + i * 25.0f, 0.0f});
        this->_registry.addComponent(enemy, COMPONENT::drawable{{40, 40}, sf::Color::Yellow});
    }
}
