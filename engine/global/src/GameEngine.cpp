/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "GameEngine.hpp"

rtype::engine::GameEngine::GameEngine()
{
    // Register components
    this->_registry.registerComponent<COMPONENT::position>();
    this->_registry.registerComponent<COMPONENT::velocity>();
    this->_registry.registerComponent<COMPONENT::drawable>();
    this->_registry.registerComponent<COMPONENT::controllable>();
    this->_registry.registerComponent<COMPONENT::collision>();
    this->_registry.registerComponent<COMPONENT::layer>();
    this->_registry.registerComponent<COMPONENT::mask>();
    this->_registry.registerComponent<COMPONENT::rectangular_hitbox>();
    this->_registry.registerComponent<COMPONENT::script>();
    this->_registry.registerComponent<COMPONENT::elapsed_time>();

    // Register systems
    this->_registry.addSystem<COMPONENT::velocity, COMPONENT::controllable, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::control_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time_sys);

    this->spawnEntities();
}

void rtype::engine::GameEngine::run()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "ECS Demo");
    sf::Event event;

    auto previous = std::chrono::steady_clock::now();
    float timeAccumulator = 0.0f;

    rtype::engine::system::Scripts scriptManager(this->_registry);

    this->_registry.addSystem<COMPONENT::script>(
        SYS_TYPE::SIMULATION,
        [&scriptManager](const float &, rtype::engine::Registry &, const rtype::engine::sparse_array<COMPONENT::script> &scripts) -> void {
            scriptManager.scripts_system(scripts, FIXED_DT);
        }
    );

    // Game loop
    while (window.isOpen()) {
        // Events
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        auto currentTime = std::chrono::steady_clock::now();
        float frameTime = std::chrono::duration<float>(currentTime - previous).count();
        previous = currentTime;
        timeAccumulator += frameTime;

        this->_registry.runSystems(rtype::engine::GameEngine::systemType::LOGIC, FIXED_DT);
        while (timeAccumulator >= FIXED_DT) {
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, FIXED_DT);
            timeAccumulator -= FIXED_DT;
        }
        window.clear();
        SYSTEM::draw_system(this->_registry, window);
        window.display();
    }
}

void rtype::engine::GameEngine::spawnEntities()
{
    // Load config files.
    rtype::engine::ConfigLoader configLoader(this->_registry);

    configLoader.loadConfig();
}
