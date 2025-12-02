/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "GameEngine.hpp"
#include <raylib.h>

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

    // Register systems
    this->_registry.addSystem<COMPONENT::velocity, COMPONENT::controllable, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::control_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);

    this->spawnEntities();
}

void rtype::engine::GameEngine::run()
{
    InitWindow(800, 600, "R-Type Engine");
    SetTargetFPS(60);

    float deltaTime = 0.0f;
    float lastTime = 0.0f;

    rtype::engine::system::Scripts scriptManager(this->_registry);
    this->_registry.addSystem<COMPONENT::script>(
        SYS_TYPE::SIMULATION,
        [&scriptManager](const float &dt, rtype::engine::Registry &, containers::hybrid_array<COMPONENT::script> &scripts) -> void {
            scriptManager.scripts_system(scripts, dt);
        }
    );

    // Game loop
    while (!WindowShouldClose()) {
        float currentTime = GetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        // Update simulation systems
        this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, deltaTime);

        // Render
        BeginDrawing();
        ClearBackground(BLACK);
        this->_registry.runSystems(rtype::engine::GameEngine::systemType::RENDERING, deltaTime);
        EndDrawing();
    }

    CloseWindow();
}

void rtype::engine::GameEngine::spawnEntities()
{
    // Load config files.
    rtype::engine::ConfigLoader configLoader(this->_registry);

    configLoader.loadConfig();
}
