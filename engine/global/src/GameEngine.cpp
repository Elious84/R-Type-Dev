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
    
    // Register rendering system
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);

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

    try {
        configLoader.loadConfig();
    } catch (const std::exception& e) {
        std::cerr << "Failed to load config: " << e.what() << std::endl;
        std::cerr << "Creating default entities instead..." << std::endl;
        
        // Create a simple test entity if config loading fails
        auto player = this->_registry.spawnEntity();
        this->_registry.addComponent(player, COMPONENT::position{400.0f, 300.0f});
        this->_registry.addComponent(player, COMPONENT::velocity{0.0f, 0.0f});
        this->_registry.addComponent(player, COMPONENT::drawable{50.0f, 50.0f, GREEN});
        this->_registry.addComponent(player, COMPONENT::controllable{200.0f});
    }
}
