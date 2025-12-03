/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "GameEngine.hpp"

rtype::engine::GameEngine::GameEngine():
    _registry(),
    _scriptManager(this->_registry)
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
    this->_registry.addSystem<COMPONENT::script>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &, const rtype::engine::sparse_array<COMPONENT::script> &scripts) -> void {
            this->_scriptManager.scripts_system(scripts, FIXED_DT);
        }
    );

    this->spawnEntities();
}

void rtype::engine::GameEngine::run()
{
    sf::RenderWindow window(sf::VideoMode(800, 600), "ECS Demo"); // REMOVE
    sf::Event event; // REMOVE
    S_CLOCK2::time_point previousTime = S_CLOCK2::now();
    S_CLOCK2::time_point currentTime;
    float frameTime;
    float timeAccumulator = 0.0f;

    while (window.isOpen()) {
        while (window.pollEvent(event)) { // REMOVE
            if (event.type == sf::Event::Closed) // REMOVE
                window.close(); // REMOVE
        } // REMOVE

        currentTime = S_CLOCK::now();
        frameTime = std::chrono::duration<float>(currentTime - previousTime).count();
        previousTime = currentTime;
        timeAccumulator += frameTime;

        this->_registry.runSystems(rtype::engine::GameEngine::systemType::LOGIC, FIXED_DT);
        while (timeAccumulator >= FIXED_DT) {
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, FIXED_DT);
            timeAccumulator -= FIXED_DT;
        }
        window.clear(); // REMOVE
        SYSTEM::draw_system(this->_registry, window);
        window.display(); // REMOVE
    }
}

void rtype::engine::GameEngine::spawnEntities()
{
    // Load config files.
    rtype::engine::ConfigLoader configLoader(this->_registry);

    configLoader.loadConfig();
}
