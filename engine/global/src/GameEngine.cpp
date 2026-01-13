/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "GameEngine.hpp"
#include "Serialization.hpp"
#include "net_data_packets.hpp"
#include <raylib.h>
#include <filesystem>

rtype::engine::GameEngine::GameEngine(const EngineMode &mode, const std::string &configFilePath, const std::string &serverIP, const unsigned short &port):
    _registry(),
    _mode(mode),
    _configFilePath(configFilePath),
    _configLoader(this->_registry),
    _scriptManager(this->_registry, this->_mode != rtype::engine::GameEngine::EngineMode::CLIENT, this->_configLoader),
    _server(this->_registry, port),
    _client(this->_registry, serverIP, port)
{
    // Register components.
    this->registerComponents();

    // Register systems.
    this->registerSystems();

    // Spawn entities.
    this->spawnEntities();

    // Initialize controllable entities pool for server mode
    if (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER) {
        this->_server.initControllableEntities(this->_registry);
    }
}

void rtype::engine::GameEngine::setupEngine(const EngineMode &mode) {
    switch (mode) {
        case rtype::engine::GameEngine::EngineMode::SERVER:
            std::cout << "SERVER: Starting server on port " << this->_server.getPort() << std::endl;
            break;

        case rtype::engine::GameEngine::EngineMode::CLIENT:
            std::cout << "CLIENT: Joining lobby at " << this->_client.getServerIP() << ":" << this->_client.getServerPort() << std::endl;
            this->_client.joinLobby();
            break;

        default:
            break;
    }
}

std::string rtype::engine::GameEngine::getWindowName(const EngineMode &mode) const {
    switch (mode) {
        case rtype::engine::GameEngine::EngineMode::SERVER:
            return "R-Type Server";

        case rtype::engine::GameEngine::EngineMode::CLIENT:
            return "R-Type Client";

        default:
            return "R-Type Engine";
    }
}

void rtype::engine::GameEngine::run() {
    S_CLOCK2::time_point previousTime = S_CLOCK2::now();
    S_CLOCK2::time_point currentTime;
    float frameTime;
    float timeAccumulator = 0.0f;

    // Print engine mode and connect client if needed.
    this->setupEngine(this->_mode);

    SetTraceLogLevel(LOG_WARNING);
    InitWindow(800, 600, this->getWindowName(this->_mode).c_str());

    bool shouldCheckClientClose = (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT);
    while (!WindowShouldClose() && !g_shouldStop && (!shouldCheckClientClose || !this->_client.shouldClose())) {
        currentTime = S_CLOCK::now();
        frameTime = std::chrono::duration<float>(currentTime - previousTime).count();
        previousTime = currentTime;

        // Handle SPACE key to toggle ready in lobby (client only)
        if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT &&
            this->_client.isInLobby() &&
            IsKeyPressed(KEY_SPACE)) {
            this->_client.toggleReady();
        }

        // Only run game logic and simulation when game is active
        // For server: check if game is active (not in lobby)
        // For client: always run (client doesn't have game state control)
        // For NONE (standalone): always run (no lobby, no restrictions)
        bool shouldRunGameSystems = (this->_mode == rtype::engine::GameEngine::EngineMode::NONE) ||
                                    (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT) ||
                                    (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER && this->_server.isGameActive());

        if (shouldRunGameSystems) {
            // Only accumulate time when game systems are running
            timeAccumulator += frameTime;

            while (timeAccumulator >= FIXED_DT) {
                // Run network receive systems first (reconciliation happens here)
                if (this->_mode != rtype::engine::GameEngine::EngineMode::NONE) {
                    this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_RECV, FIXED_DT);
                    if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT && this->_client.shouldClose()) {
                        break;
                    }
                }

                // Run game logic and simulation
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::LOGIC, FIXED_DT);
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, FIXED_DT);

                // Run network send systems last (send inputs and world updates)
                if (this->_mode != rtype::engine::GameEngine::EngineMode::NONE) {
                    this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_SEND, FIXED_DT);
                }

                timeAccumulator -= FIXED_DT;
            }
        } else {
            // Reset time accumulator when game is paused (lobby)
            timeAccumulator = 0.0f;

            // Still need to run network systems in lobby for client
            if (this->_mode != rtype::engine::GameEngine::EngineMode::NONE) {
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK, FIXED_DT);
            }
        }

        BeginDrawing();
        ClearBackground(BLACK);

        // Render lobby UI if client is in lobby
        if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT && this->_client.isInLobby()) {
            // Lobby title
            DrawText("LOBBY - Press SPACE to toggle READY", 200, 50, 30, WHITE);

            const auto& players = this->_client.getLobbyPlayers();
            int x = 200;
            int y = 150;
            int spacing = 150;

            for (const auto& player : players) {
                // Player colors based on ID (matching player.json colors)
                Color playerColor = WHITE;
                switch (player.client_id) {
                    case 1: playerColor = GREEN; break;   // Player 1: green
                    case 2: playerColor = RED; break;     // Player 2: red
                    case 3: playerColor = BLUE; break;    // Player 3: blue
                    case 4: playerColor = YELLOW; break;  // Player 4: yellow
                }

                // Draw player square
                DrawRectangle(x, y, 50, 50, playerColor);
                DrawRectangleLines(x, y, 50, 50, WHITE);

                // Draw player ID
                std::string idText = "P" + std::to_string(player.client_id);
                DrawText(idText.c_str(), x + 15, y + 15, 20, BLACK);

                // Draw ready status
                const char* statusText = player.is_ready ? "READY" : "NOT READY";
                Color statusColor = player.is_ready ? GREEN : RED;
                DrawText(statusText, x - 10, y + 60, 20, statusColor);

                x += spacing;
            }

            DrawText("Waiting for all players to be ready...", 180, 400, 20, GRAY);
        } else {
            // Normal game rendering
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::RENDERING, FIXED_DT);
        }

        EndDrawing();
    }

    // Disconnect client before closing
    if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT && this->_client.isConnected()) {
        std::cout << "CLIENT: Disconnecting from server..." << std::endl;
        this->_client.disconnect();
    }

    // Kick all clients before closing server
    if (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER) {
        std::cout << "SERVER: Shutting down, kicking all clients..." << std::endl;
        this->_server.kickAllClients(rtype::engine::network::Reason::SERVER_CLOSED);
    }

    CloseWindow();
}

void rtype::engine::GameEngine::registerComponents()
{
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
    this->_registry.registerComponent<COMPONENT::health>();
    this->_registry.registerComponent<COMPONENT::regen>();
    this->_registry.registerComponent<COMPONENT::decay>();

    // Graphics components for sprites and backgrounds
    this->_registry.registerComponent<COMPONENT::transform2d>();
    this->_registry.registerComponent<COMPONENT::sprite>();
    this->_registry.registerComponent<COMPONENT::scrolling_background>();
}

void rtype::engine::GameEngine::registerClientSystems() {
    // LOGIC phase: Capture user inputs
    this->_registry.addSystem<COMPONENT::controllable>(SYS_TYPE::LOGIC, SYSTEM::control_system);

    // SIMULATION phase: Game logic and physics
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const containers::hybrid_array<COMPONENT::script> &scripts,
            const containers::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );
    // Scrolling background system (updates scroll offset)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::SIMULATION, SYSTEM::scrolling_background_system);
    // Physics systems - order matters: movement -> collision -> position
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);

    // RENDERING phase: Draw everything
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::RENDERING, SYSTEM::scrolling_background_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);

    // NETWORK_RECV phase: Receive packets and reconciliation
    this->_registry.addSystem<>(
        SYS_TYPE::NETWORK_RECV,
        [this](const float &, rtype::engine::Registry &) -> void {
            rtype::engine::system::run_client_system(this->_client);
        }
    );
    this->_registry.addSystem<COMPONENT::controllable>(
        SYS_TYPE::NETWORK_RECV,
        [this](const float &, rtype::engine::Registry &,
            containers::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::delete_old_client_inputs_system(this->_client, ctrls);
        }
    );

    // NETWORK_SEND phase: Send inputs to server
    this->_registry.addSystem<COMPONENT::controllable>(
        SYS_TYPE::NETWORK_SEND,
        [this](const float &, rtype::engine::Registry &,
            containers::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::send_client_inputs_system(this->_client, ctrls);
        }
    );

    // Legacy NETWORK phase for lobby communication
    this->_registry.addSystem<COMPONENT::controllable>(
        SYS_TYPE::NETWORK,
        [this](const float &, rtype::engine::Registry &,
            const containers::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::client_system(this->_client, ctrls);
        }
    );
}

void rtype::engine::GameEngine::registerServerSystems() {
    // SIMULATION phase: Game logic and physics
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const containers::hybrid_array<COMPONENT::script> &scripts,
            containers::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );
    // Scrolling background system (updates scroll offset)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::SIMULATION, SYSTEM::scrolling_background_system);
    // Physics systems - order matters: movement -> collision -> position
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);
    this->_registry.addSystem<COMPONENT::life_time>(SYS_TYPE::SIMULATION, SYSTEM::life_time);
    this->_registry.addSystem<COMPONENT::entity_spawner_cmp>(SYS_TYPE::SIMULATION, SYSTEM::entity_spawner);
    this->_registry.addSystem<COMPONENT::health, COMPONENT::regen, COMPONENT::decay>(SYS_TYPE::SIMULATION, SYSTEM::life_system);

    // RENDERING phase: Draw everything
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::RENDERING, SYSTEM::scrolling_background_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);

    // NETWORK_RECV phase: Clear inputs and receive new ones from clients
    this->_registry.addSystem<COMPONENT::controllable>(SYS_TYPE::NETWORK_RECV, SYSTEM::clear_input_queues);
    this->_registry.addSystem<>(
        SYS_TYPE::NETWORK_RECV,
        [this](const float &, rtype::engine::Registry &) -> void {
            rtype::engine::system::run_server_system(this->_server);
        }
    );

    // NETWORK_SEND phase: Send world state and reconciliation info to clients
    this->_registry.addSystem<COMPONENT::controllable>(
        SYS_TYPE::NETWORK_SEND,
        [this](const float &, rtype::engine::Registry &,
            containers::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::set_server_last_received_input(this->_server, ctrls);
        }
    );
    this->_registry.addSystem<>(
        SYS_TYPE::NETWORK_SEND,
        [this](const float &, rtype::engine::Registry &) -> void {
            rtype::engine::system::send_world_snapshot_system(this->_server);
        }
    );

    // Legacy NETWORK phase for lobby communication
    this->_registry.addSystem<COMPONENT::controllable>(
        SYS_TYPE::NETWORK,
        [this](const float &, rtype::engine::Registry &,
            containers::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void {
            rtype::engine::system::server_system(this->_server, ctrlbs);
        }
    );
}

void rtype::engine::GameEngine::registerLocalSystems() {
    // LOGIC phase: Capture user inputs
    this->_registry.addSystem<COMPONENT::controllable>(SYS_TYPE::LOGIC, SYSTEM::control_system);

    // Scrolling background system (updates scroll offset)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::SIMULATION, SYSTEM::scrolling_background_system);

    // Rendering systems (background first, then other entities)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::RENDERING, SYSTEM::scrolling_background_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);

    // Physics systems - order matters: movement -> collision -> position
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);
    this->_registry.addSystem<COMPONENT::life_time>(SYS_TYPE::SIMULATION, SYSTEM::life_time);
    this->_registry.addSystem<COMPONENT::entity_spawner_cmp>(SYS_TYPE::SIMULATION, SYSTEM::entity_spawner);
    this->_registry.addSystem<COMPONENT::health, COMPONENT::regen, COMPONENT::decay>(SYS_TYPE::SIMULATION, SYSTEM::life_system);
    // Scripts system
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const containers::hybrid_array<COMPONENT::script> &scripts,
            containers::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void
        {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);
    this->_registry.addSystem<COMPONENT::life_time>(SYS_TYPE::SIMULATION, SYSTEM::life_time);
    this->_registry.addSystem<COMPONENT::entity_spawner_cmp>(SYS_TYPE::SIMULATION, SYSTEM::entity_spawner);
    this->_registry.addSystem<COMPONENT::health, COMPONENT::regen, COMPONENT::decay>(SYS_TYPE::SIMULATION, SYSTEM::life_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);
}

void rtype::engine::GameEngine::registerSystems() {
    switch (this->_mode) {
        case rtype::engine::GameEngine::EngineMode::CLIENT:
            this->registerClientSystems();
            return;

        case rtype::engine::GameEngine::EngineMode::SERVER:
            this->registerServerSystems();
            return;

        default:
            this->registerLocalSystems();
            return;
    }
}

void rtype::engine::GameEngine::spawnEntities()
{
    if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT) {
        // Client does not load any entities locally
        // All entities (including backgrounds) are sent by the server via network
        return;
    }

    // Server/Local mode: Load all config files.
    try {
        this->_configLoader.loadConfig(this->_configFilePath);
    } catch (const std::exception &e) {
        std::cerr << "Failed to load config: " << e.what() << std::endl;
    }
}
