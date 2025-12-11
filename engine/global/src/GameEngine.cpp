/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "GameEngine.hpp"

rtype::engine::GameEngine::GameEngine(const EngineType &type, const std::string &configFilePath, const std::string &serverIP, const unsigned short &port):
    _registry(),
    _scriptManager(this->_registry),
    _type(type),
    _configFilePath(configFilePath),
    _serverIP(serverIP),
    _port(port)
{
    // Register components
    this->_registry.registerComponent<COMPONENT::position>();
    this->_registry.registerComponent<COMPONENT::proposed_position>();
    this->_registry.registerComponent<COMPONENT::velocity>();
    this->_registry.registerComponent<COMPONENT::drawable>();
    this->_registry.registerComponent<COMPONENT::controllable>();
    this->_registry.registerComponent<COMPONENT::collision>();
    this->_registry.registerComponent<COMPONENT::layer>();
    this->_registry.registerComponent<COMPONENT::mask>();
    this->_registry.registerComponent<COMPONENT::rectangular_hitbox>();
    this->_registry.registerComponent<COMPONENT::script>();
    this->_registry.registerComponent<COMPONENT::elapsed_time>();
    this->_registry.registerComponent<COMPONENT::life_time>();
    this->_registry.registerComponent<COMPONENT::entity_spawner_cmp>();
    this->_registry.registerComponent<COMPONENT::net_client_component>();
    this->_registry.registerComponent<COMPONENT::net_server_component>();
    this->_registry.registerComponent<COMPONENT::health>();
    this->_registry.registerComponent<COMPONENT::regen>();
    this->_registry.registerComponent<COMPONENT::decay>();

    // Register systems
    this->_registry.addSystem<COMPONENT::controllable>(SYS_TYPE::LOGIC, SYSTEM::control_system);

    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::elapsed_time, COMPONENT::life_time>(SYS_TYPE::SIMULATION, SYSTEM::time);
    this->_registry.addSystem<COMPONENT::entity_spawner_cmp>(SYS_TYPE::SIMULATION, SYSTEM::entity_spawner);
    this->_registry.addSystem<COMPONENT::health, COMPONENT::regen, COMPONENT::decay>(SYS_TYPE::SIMULATION, SYSTEM::life_system);
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const containers::hybrid_array<COMPONENT::script> &scripts,
            containers::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void
        {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );

    // Register rendering system
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);

    // Initialize network components based on engine type
    if (this->_type == EngineType::CLIENT) {
        auto networkEntity = this->_registry.spawnEntity();
        this->_registry.addComponent(networkEntity, COMPONENT::net_client_component{
            this->_serverIP,
            this->_port,
            0,
            false,
            0.0f
        });
    } else if (this->_type == EngineType::SERVER) {
        auto networkEntity = this->_registry.spawnEntity();
        this->_registry.addComponent(networkEntity, COMPONENT::net_server_component{
            this->_port,
            false,
            4,
            1,
            0,
            {},
            {}
        });
    }

    this->spawnEntities();
}

void rtype::engine::GameEngine::run()
{
    S_CLOCK2::time_point previousTime = S_CLOCK2::now();
    S_CLOCK2::time_point currentTime;
    float frameTime;
    float timeAccumulator = 0.0f;

    InitWindow(800, 600, "R-Type Engine");

    while (!WindowShouldClose()) {
        currentTime = S_CLOCK::now();
        frameTime = std::chrono::duration<float>(currentTime - previousTime).count();
        previousTime = currentTime;
        timeAccumulator += frameTime;

        this->_registry.runSystems(rtype::engine::GameEngine::systemType::LOGIC, FIXED_DT);
        while (timeAccumulator >= FIXED_DT) {
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, FIXED_DT);
            timeAccumulator -= FIXED_DT;
        }

        BeginDrawing();
        ClearBackground(BLACK);
        this->_registry.runSystems(rtype::engine::GameEngine::systemType::RENDERING, FIXED_DT);
        EndDrawing();
    }
    CloseWindow();
}

void rtype::engine::GameEngine::spawnEntities()
{
    // Load config files.
    rtype::engine::ConfigLoader configLoader(this->_registry);

    try {
        configLoader.loadConfig(this->_configFilePath);
    } catch (const std::exception &e) {
        std::cerr << "Failed to load config: " << e.what() << std::endl;
        std::cerr << "Creating default entities instead..." << std::endl;

        // Create a simple test entity if config loading fails
        auto player = this->_registry.spawnEntity();
        this->_registry.addComponent(player, COMPONENT::position{400.0f, 300.0f});
        this->_registry.addComponent(player, COMPONENT::velocity{0.0f, 0.0f});
        this->_registry.addComponent(player, COMPONENT::drawable{50.0f, 50.0f, GREEN});
    }
}
