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
#include <fstream>
#include <nlohmann/json.hpp>

rtype::engine::GameEngine::GameEngine(const EngineMode &mode, const std::string &configFilePath, const std::string &serverIP, const unsigned short &port):
    _registry(),
    _mode(mode),
    _configFilePath(configFilePath),
    _configLoader(this->_registry),
    _scriptManager(this->_registry, this->_mode != rtype::engine::GameEngine::EngineMode::CLIENT, this->_configLoader),
    _server(this->_registry, port),
    _client(this->_registry, serverIP, port)
{
    this->registerComponents(); // Register components.
    this->registerSystems(); // Register systems.
    this->registerEvents(); // Register events.
    this->spawnEntities(); // Spawn entities.

    // Configure lobby renderer from config (for client mode)
    if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT) {
        try {
            // Load the main config to get lobby settings
            std::ifstream configFile(configFilePath);
            if (configFile.is_open()) {
                nlohmann::json configData = nlohmann::json::parse(configFile);
                std::string dirPath;
                size_t lastSlash = configFilePath.rfind('/');
                if (lastSlash != std::string::npos) {
                    dirPath = configFilePath.substr(0, lastSlash + 1);
                } else {
                    dirPath = "./";
                }

                if (configData.contains("lobby")) {
                    rtype::engine::LobbyConfig lobbyConfig;
                    const auto &lobbyData = configData["lobby"];
                    if (lobbyData.contains("sprite_sheet"))
                        lobbyConfig.spriteSheetPath = dirPath + lobbyData["sprite_sheet"].get<std::string>();
                    if (lobbyData.contains("sprite_width"))
                        lobbyConfig.spriteWidth = lobbyData["sprite_width"].get<int>();
                    if (lobbyData.contains("sprite_height"))
                        lobbyConfig.spriteHeight = lobbyData["sprite_height"].get<int>();
                    if (lobbyData.contains("sprites_per_row"))
                        lobbyConfig.spritesPerRow = lobbyData["sprites_per_row"].get<int>();
                    if (lobbyData.contains("scale"))
                        lobbyConfig.scale = lobbyData["scale"].get<float>();
                    this->_lobbyRenderer.configure(lobbyConfig);
                }
            }
        } catch (const std::exception &e) {
            std::cerr << "Failed to load lobby config: " << e.what() << std::endl;
        }
    }

    // Initialize controllable entities pool for server mode
    this->_configLoader.loadScene(1);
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
            std::cout << "CLIENT: Connecting to server at " << this->_client.getServerIP() << ":" << this->_client.getServerPort() << std::endl;
            this->_client.connect();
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
    std::string windowName = this->getWindowName(this->_mode);
    InitWindow(800, 600, windowName.data());
    SetExitKey(KEY_NULL); // Disable ESC to close window - we handle it in pause menu

    bool shouldCheckClientClose = (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT);
    while (!WindowShouldClose() && !g_shouldStop && (!shouldCheckClientClose || !this->_client.shouldClose()) && !SYSTEM::shouldQuitGame(this->_registry)) {
        currentTime = S_CLOCK::now();
        frameTime = std::chrono::duration<float>(currentTime - previousTime).count();
        previousTime = currentTime;

        this->_configLoader.tickStart();
        // Handle SPACE key to toggle ready in lobby (client only)
        if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT &&
            this->_client.isInLobby() &&
            IsKeyPressed(KEY_SPACE)) {
            this->_client.toggleReady();
        }

        // Check pause state before running logic systems
        bool pauseStateBefore = SYSTEM::isGamePaused(this->_registry);

        // Always run UI/pause menu logic systems (even when paused)
        this->_registry.runSystems(rtype::engine::GameEngine::systemType::LOGIC, FIXED_DT);

        // Check pause state after running logic systems
        bool isGamePaused = SYSTEM::isGamePaused(this->_registry);

        // Send pause state to server if pause was toggled locally (CLIENT mode only)
        // Don't send if change came from network to avoid feedback loop
        if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT &&
            !this->_client.isInLobby() &&
            pauseStateBefore != isGamePaused) {
            // Check if change came from network
            auto& pauseStates = this->_registry.getComponents<COMPONENT::pause_state>();
            bool fromNetwork = false;
            for (size_t i = 0; i < pauseStates.size(); ++i) {
                if (pauseStates[i].has_value()) {
                    fromNetwork = pauseStates[i].value().pauseChangedFromNetwork;
                    pauseStates[i].value().pauseChangedFromNetwork = false;  // Reset flag
                    break;
                }
            }
            if (!fromNetwork) {
                this->_client.sendPauseState(isGamePaused);
            }
        }

        // Only run game simulation when game is active AND not paused
        // For server: check if game is active (not in lobby)
        // For client: run only when NOT in lobby, NOT paused, and game has started
        // For NONE (standalone): always run (no lobby, no restrictions), unless paused
        bool isClient = (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT);
        bool clientInLobby = isClient && this->_client.isInLobby();
        bool clientConnected = isClient && this->_client.isConnected();
        // Client game starts after leaving lobby (connected but not in lobby anymore after START_GAME)
        bool clientGameStarted = isClient && clientConnected && !clientInLobby;
        bool shouldRunGameSystems = !isGamePaused && (
                                    (this->_mode == rtype::engine::GameEngine::EngineMode::NONE) ||
                                    (clientGameStarted) ||
                                    (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER && this->_server.isGameActive()));

        // Client connecting or in lobby: run network systems every frame to get updates quickly
        if (isClient && !clientGameStarted) {
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_RECV, FIXED_DT);
            if (this->_client.shouldClose()) {
                goto end_of_loop;
            }
            if (clientInLobby) {
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_SEND, FIXED_DT);
            }
            timeAccumulator = 0.0f;
        } else if (shouldRunGameSystems) {
            // Only accumulate time when game systems are running
            timeAccumulator += frameTime;

            while (timeAccumulator >= FIXED_DT) {
                this->_registry.getLetterBox().swapBuffers();
                this->handleScene();
                // Run network receive systems first (reconciliation happens here)
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_RECV, FIXED_DT);
                if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT && this->_client.shouldClose()) {
                    break;
                }

                // Run game simulation (physics, scripts, etc.)
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::SIMULATION, FIXED_DT);

                // Run network send systems last (send inputs and world updates)
                this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_SEND, FIXED_DT);

                timeAccumulator -= FIXED_DT;
            }
        } else if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT && isGamePaused) {
            // Game is paused on client: still run network receive to get pause updates from other clients
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_RECV, FIXED_DT);
            if (this->_client.shouldClose()) {
                goto end_of_loop;
            }
            timeAccumulator = 0.0f;
        } else if (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER && this->_server.isGameActive() && isGamePaused) {
            // Server paused: still run network to receive unpause commands
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_RECV, FIXED_DT);
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_SEND, FIXED_DT);
            timeAccumulator = 0.0f;
        } else if (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER && !this->_server.isGameActive()) {
            // Server in lobby: run network systems to receive client connections
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_RECV, FIXED_DT);
            this->_registry.runSystems(rtype::engine::GameEngine::systemType::NETWORK_SEND, FIXED_DT);
            timeAccumulator = 0.0f;
        } else {
            // Game is paused (standalone): reset time accumulator
            timeAccumulator = 0.0f;
        }

        end_of_loop:

        BeginDrawing();
        ClearBackground(BLACK);

        // Render lobby UI if client is in lobby
        if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT && this->_client.isInLobby()) {
            this->_lobbyRenderer.render(this->_client.getLobbyPlayers());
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

    // Clear all entities to unload textures BEFORE closing window
    // This prevents segfault from accessing freed OpenGL context
    this->_registry.clearEntities();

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
    this->_registry.registerComponent<COMPONENT::trigger>();
    this->_registry.registerComponent<COMPONENT::static_body>();
    this->_registry.registerComponent<COMPONENT::layer>();
    this->_registry.registerComponent<COMPONENT::mask>();
    this->_registry.registerComponent<COMPONENT::rectangular_hitbox>();
    this->_registry.registerComponent<COMPONENT::circular_hitbox>();
    this->_registry.registerComponent<COMPONENT::script>();
    this->_registry.registerComponent<COMPONENT::elapsed_time>();
    this->_registry.registerComponent<COMPONENT::life_time>();
    this->_registry.registerComponent<COMPONENT::entity_spawner_cmp>();
    this->_registry.registerComponent<COMPONENT::health>();
    this->_registry.registerComponent<COMPONENT::regen>();
    this->_registry.registerComponent<COMPONENT::decay>();
    this->_registry.registerComponent<COMPONENT::name>();
    this->_registry.registerComponent<COMPONENT::group>();
    this->_registry.registerComponent<COMPONENT::score_int>();

    // Graphics components for sprites and backgrounds
    this->_registry.registerComponent<COMPONENT::transform2d>();
    this->_registry.registerComponent<COMPONENT::sprite>();
    this->_registry.registerComponent<COMPONENT::scrolling_background>();
    this->_registry.registerComponent<COMPONENT::shape_renderer>();

    // Particle effects
    this->_registry.registerComponent<COMPONENT::particle_emitter>();

    // UI components
    this->_registry.registerComponent<COMPONENT::ui_panel>();
    this->_registry.registerComponent<COMPONENT::ui_button>();
    this->_registry.registerComponent<COMPONENT::ui_focus>();

    this->_registry.registerComponent<COMPONENT::ui_label>();
    this->_registry.registerComponent<COMPONENT::ui_slider>();

    // Pause menu components
    this->_registry.registerComponent<COMPONENT::pause_state>();
    this->_registry.registerComponent<COMPONENT::ui_menu_tag>();
    this->_registry.registerComponent<COMPONENT::ui_button_action>();
    this->_registry.registerComponent<COMPONENT::ui_slider_binding>();
    this->_registry.registerComponent<COMPONENT::ui_control_binding>();
    this->_registry.registerComponent<COMPONENT::input_mapping>();

    // Audio components
    this->_registry.registerComponent<COMPONENT::audio_mixer>();

    // Game state component (win/lose)
    this->_registry.registerComponent<COMPONENT::game_state>();
}

void rtype::engine::GameEngine::registerClientSystems() {
    // LOGIC phase: Capture user inputs
    this->_registry.addSystem<COMPONENT::controllable>(SYS_TYPE::LOGIC, SYSTEM::control_system);

    // Pause menu input system (P key detection)
    this->_registry.addSystem<COMPONENT::pause_state>(SYS_TYPE::LOGIC, SYSTEM::pause_input_system);

    // UI button interaction system
    this->_registry.addSystem<COMPONENT::ui_button>(
        SYS_TYPE::LOGIC,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_button>& buttons) {
            SYSTEM::ui_button_interaction_system(reg, buttons);
        }
    );

    // UI slider interaction system
    this->_registry.addSystem<COMPONENT::ui_slider>(
        SYS_TYPE::LOGIC,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_slider>& sliders) {
            SYSTEM::ui_slider_interaction_system(reg, sliders);
        }
    );

    // UI focus navigation system (keyboard navigation for buttons)
    this->_registry.addSystem<COMPONENT::ui_focus, COMPONENT::ui_button>(
        SYS_TYPE::LOGIC,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_focus>& focuses,
           rtype::utils::hybrid_array<COMPONENT::ui_button>& buttons) {
            SYSTEM::ui_focus_navigation_system(reg, focuses, buttons);
        }
    );

    // Pause menu button action system
    this->_registry.addSystem<COMPONENT::pause_state, COMPONENT::ui_button, COMPONENT::ui_button_action>(
        SYS_TYPE::LOGIC, SYSTEM::ui_button_action_system);

    // Pause menu visibility system
    this->_registry.addSystem<COMPONENT::pause_state, COMPONENT::ui_menu_tag, COMPONENT::ui_panel, COMPONENT::ui_button, COMPONENT::ui_label, COMPONENT::ui_slider>(
        SYS_TYPE::LOGIC, SYSTEM::ui_menu_visibility_system);

    // UI slider binding system (volume control)
    this->_registry.addSystem<COMPONENT::ui_slider, COMPONENT::ui_slider_binding, COMPONENT::audio_mixer>(
        SYS_TYPE::LOGIC, SYSTEM::ui_slider_binding_system);

    // Control rebinding system
    this->_registry.addSystem<COMPONENT::pause_state, COMPONENT::ui_button, COMPONENT::ui_control_binding, COMPONENT::input_mapping>(
        SYS_TYPE::LOGIC, SYSTEM::ui_control_rebinding_system);

    // SIMULATION phase: Game logic and physics
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const rtype::utils::hybrid_array<COMPONENT::script> &scripts,
            const rtype::utils::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );
    // Scrolling background system (updates scroll offset)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::SIMULATION, SYSTEM::scrolling_background_system);
    // Physics systems - order matters: movement -> collision -> position
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::circular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::circular_collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    // Sync position with transform2d for sprite rendering
    this->_registry.addSystem<COMPONENT::position, COMPONENT::transform2d>(SYS_TYPE::SIMULATION, SYSTEM::sync_transform_position_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);

    // Particle system update
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYS_TYPE::SIMULATION, SYSTEM::particle_system);

    // Game state system (win/lose transitions)
    this->_registry.addSystem<COMPONENT::game_state>(SYS_TYPE::SIMULATION, SYSTEM::game_state_system);

    // RENDERING phase: Draw everything (drawables first for layer ordering)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::RENDERING, SYSTEM::scrolling_background_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::shape_renderer>(SYS_TYPE::RENDERING, SYSTEM::position_shape_render_system);
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite>(SYS_TYPE::RENDERING, SYSTEM::sprite_render_system);
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYS_TYPE::RENDERING, SYSTEM::particle_render_system);

    // Pause overlay render (draws dark overlay when paused)
    this->_registry.addSystem<COMPONENT::pause_state>(SYS_TYPE::RENDERING, SYSTEM::pause_overlay_render_system);

    // UI rendering systems (on top of game content)
    this->_registry.addSystem<COMPONENT::ui_panel>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_panel>& panels) {
            SYSTEM::ui_panel_render_system(reg, panels);
        }
    );
    this->_registry.addSystem<COMPONENT::ui_button>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_button>& buttons) {
            SYSTEM::ui_button_render_system(reg, buttons);
        }
    );
    this->_registry.addSystem<COMPONENT::ui_label>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_label>& labels) {
            SYSTEM::ui_label_render_system(reg, labels);
        }
    );
    this->_registry.addSystem<COMPONENT::ui_slider>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_slider>& sliders) {
            SYSTEM::ui_slider_render_system(reg, sliders);
        }
    );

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
            rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::delete_old_client_inputs_system(this->_client, ctrls);
        }
    );

    // NETWORK_SEND phase: Send inputs to server
    this->_registry.addSystem<COMPONENT::controllable>(
        SYS_TYPE::NETWORK_SEND,
        [this](const float &, rtype::engine::Registry &,
            rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::send_client_inputs_system(this->_client, ctrls);
        }
    );
}

void rtype::engine::GameEngine::registerServerSystems() {
    // SIMULATION phase: Game logic and physics
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const rtype::utils::hybrid_array<COMPONENT::script> &scripts,
            rtype::utils::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );
    // Scrolling background system (updates scroll offset)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::SIMULATION, SYSTEM::scrolling_background_system);
    // Physics systems - order matters: movement -> collision -> position
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::circular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::circular_collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    // Sync position with transform2d for sprite rendering
    this->_registry.addSystem<COMPONENT::position, COMPONENT::transform2d>(SYS_TYPE::SIMULATION, SYSTEM::sync_transform_position_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);
    this->_registry.addSystem<COMPONENT::life_time>(SYS_TYPE::SIMULATION, SYSTEM::life_time);
    this->_registry.addSystem<COMPONENT::entity_spawner_cmp>(SYS_TYPE::SIMULATION, SYSTEM::entity_spawner);
    this->_registry.addSystem<COMPONENT::health, COMPONENT::regen, COMPONENT::decay>(SYS_TYPE::SIMULATION, SYSTEM::life_system);
    // Particle system update
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYS_TYPE::SIMULATION, SYSTEM::particle_system);

    // Game state system (win/lose transitions)
    this->_registry.addSystem<COMPONENT::game_state>(SYS_TYPE::SIMULATION, SYSTEM::game_state_system);

    // RENDERING phase: Draw everything (drawables first for layer ordering)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::RENDERING, SYSTEM::scrolling_background_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::shape_renderer>(SYS_TYPE::RENDERING, SYSTEM::position_shape_render_system);
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite>(SYS_TYPE::RENDERING, SYSTEM::sprite_render_system);
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYS_TYPE::RENDERING, SYSTEM::particle_render_system);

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
            rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrls) -> void {
            rtype::engine::system::set_server_last_received_input(this->_server, ctrls);
        }
    );
    this->_registry.addSystem<>(
        SYS_TYPE::NETWORK_SEND,
        [this](const float &, rtype::engine::Registry &) -> void {
            rtype::engine::system::send_world_snapshot_system(this->_server);
        }
    );
}

void rtype::engine::GameEngine::registerLocalSystems() {
    // LOGIC phase: Capture user inputs
    this->_registry.addSystem<COMPONENT::controllable>(SYS_TYPE::LOGIC, SYSTEM::control_system);

    // Pause menu input system (P key detection)
    this->_registry.addSystem<COMPONENT::pause_state>(SYS_TYPE::LOGIC, SYSTEM::pause_input_system);

    // UI button interaction system
    this->_registry.addSystem<COMPONENT::ui_button>(
        SYS_TYPE::LOGIC,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_button>& buttons) {
            SYSTEM::ui_button_interaction_system(reg, buttons);
        }
    );

    // UI slider interaction system
    this->_registry.addSystem<COMPONENT::ui_slider>(
        SYS_TYPE::LOGIC,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_slider>& sliders) {
            SYSTEM::ui_slider_interaction_system(reg, sliders);
        }
    );

    // UI focus navigation system (keyboard navigation for buttons)
    this->_registry.addSystem<COMPONENT::ui_focus, COMPONENT::ui_button>(
        SYS_TYPE::LOGIC,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_focus>& focuses,
           rtype::utils::hybrid_array<COMPONENT::ui_button>& buttons) {
            SYSTEM::ui_focus_navigation_system(reg, focuses, buttons);
        }
    );

    // Pause menu button action system
    this->_registry.addSystem<COMPONENT::pause_state, COMPONENT::ui_button, COMPONENT::ui_button_action>(
        SYS_TYPE::LOGIC, SYSTEM::ui_button_action_system);

    // Pause menu visibility system
    this->_registry.addSystem<COMPONENT::pause_state, COMPONENT::ui_menu_tag, COMPONENT::ui_panel, COMPONENT::ui_button, COMPONENT::ui_label, COMPONENT::ui_slider>(
        SYS_TYPE::LOGIC, SYSTEM::ui_menu_visibility_system);

    // UI slider binding system (volume control)
    this->_registry.addSystem<COMPONENT::ui_slider, COMPONENT::ui_slider_binding, COMPONENT::audio_mixer>(
        SYS_TYPE::LOGIC, SYSTEM::ui_slider_binding_system);

    // Control rebinding system
    this->_registry.addSystem<COMPONENT::pause_state, COMPONENT::ui_button, COMPONENT::ui_control_binding, COMPONENT::input_mapping>(
        SYS_TYPE::LOGIC, SYSTEM::ui_control_rebinding_system);

    // Scrolling background system (updates scroll offset)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::SIMULATION, SYSTEM::scrolling_background_system);
    // Sync position with transform2d for sprite rendering
    this->_registry.addSystem<COMPONENT::position, COMPONENT::transform2d>(SYS_TYPE::SIMULATION, SYSTEM::sync_transform_position_system);

    // Rendering systems (background first, drawables, then sprites for layer ordering)
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite, COMPONENT::scrolling_background>(SYS_TYPE::RENDERING, SYSTEM::scrolling_background_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYS_TYPE::RENDERING, SYSTEM::drawable_render_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::shape_renderer>(SYS_TYPE::RENDERING, SYSTEM::position_shape_render_system);
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::sprite>(SYS_TYPE::RENDERING, SYSTEM::sprite_render_system);
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYS_TYPE::RENDERING, SYSTEM::particle_render_system);

    // Pause overlay render (draws dark overlay when paused)
    this->_registry.addSystem<COMPONENT::pause_state>(SYS_TYPE::RENDERING, SYSTEM::pause_overlay_render_system);

    // UI rendering systems (on top of game content)
    this->_registry.addSystem<COMPONENT::ui_panel>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_panel>& panels) {
            SYSTEM::ui_panel_render_system(reg, panels);
        }
    );
    this->_registry.addSystem<COMPONENT::ui_button>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_button>& buttons) {
            SYSTEM::ui_button_render_system(reg, buttons);
        }
    );
    this->_registry.addSystem<COMPONENT::ui_label>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_label>& labels) {
            SYSTEM::ui_label_render_system(reg, labels);
        }
    );
    this->_registry.addSystem<COMPONENT::ui_slider>(
        SYS_TYPE::RENDERING,
        [](const float&, rtype::engine::Registry& reg,
           rtype::utils::hybrid_array<COMPONENT::ui_slider>& sliders) {
            SYSTEM::ui_slider_render_system(reg, sliders);
        }
    );

    // Physics systems - order matters: movement -> collision -> position
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::velocity>(SYS_TYPE::SIMULATION, SYSTEM::movement_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::rectangular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::circular_hitbox, COMPONENT::layer, COMPONENT::mask, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::circular_collision_system);
    this->_registry.addSystem<COMPONENT::position, COMPONENT::proposed_position, COMPONENT::collision>(SYS_TYPE::SIMULATION, SYSTEM::position_system);
    this->_registry.addSystem<COMPONENT::elapsed_time>(SYS_TYPE::SIMULATION, SYSTEM::elapsed_time);
    this->_registry.addSystem<COMPONENT::life_time>(SYS_TYPE::SIMULATION, SYSTEM::life_time);
    this->_registry.addSystem<COMPONENT::entity_spawner_cmp>(SYS_TYPE::SIMULATION, SYSTEM::entity_spawner);
    this->_registry.addSystem<COMPONENT::health, COMPONENT::regen, COMPONENT::decay>(SYS_TYPE::SIMULATION, SYSTEM::life_system);
    // Particle system update
    this->_registry.addSystem<COMPONENT::transform2d, COMPONENT::particle_emitter>(SYS_TYPE::SIMULATION, SYSTEM::particle_system);
    // Scripts system
    this->_registry.addSystem<COMPONENT::script, COMPONENT::controllable>(
        SYS_TYPE::SIMULATION,
        [this](const float &, rtype::engine::Registry &,
            const rtype::utils::hybrid_array<COMPONENT::script> &scripts,
            rtype::utils::hybrid_array<COMPONENT::controllable> &ctrlbs) -> void
        {
            this->_scriptManager.scripts_system(FIXED_DT, scripts, ctrlbs);
        }
    );
    // Game state system (win/lose transitions)
    this->_registry.addSystem<COMPONENT::game_state>(SYS_TYPE::SIMULATION, SYSTEM::game_state_system);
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

void rtype::engine::GameEngine::registerEvents()
{
    rtype::engine::LetterBox &letterBox = this->_registry.getLetterBox();

    letterBox.registerChannel<rtype::engine::event::collision>();
    letterBox.registerChannel<rtype::engine::event::changeScene>();
    letterBox.registerChannel<rtype::engine::event::scoreInt>();
}

void rtype::engine::GameEngine::spawnEntities()
{
    if (this->_mode == rtype::engine::GameEngine::EngineMode::CLIENT) {
        // Client does not load game entities locally (they come from server)
        // BUT we need to load UI entities like pause menu locally
        try {
            // Extract the directory path from the config file path
            std::string dirPath;
            size_t lastSlash = this->_configFilePath.rfind('/');
            if (lastSlash != std::string::npos) {
                dirPath = this->_configFilePath.substr(0, lastSlash + 1);
            } else {
                // No slash in path, use current directory
                dirPath = "./";
            }
            this->_configLoader.loadEntitiesConfig(dirPath + "entity_files/pause_menu.json");
        } catch (const std::exception &e) {
            std::cerr << "Failed to load config on client: " << e.what() << std::endl;
        }
        return;
    }

    // Server/Local mode: Load all config files (including UI entities).
    try {
        this->_configLoader.loadConfig(this->_configFilePath);
    } catch (const std::exception &e) {
        std::cerr << "Failed to load config: " << e.what() << std::endl;
    }

    // Server also needs pause_state entity to track pause state for simulation
    if (this->_mode == rtype::engine::GameEngine::EngineMode::SERVER) {
        try {
            std::string dirPath;
            size_t lastSlash = this->_configFilePath.rfind('/');
            if (lastSlash != std::string::npos) {
                dirPath = this->_configFilePath.substr(0, lastSlash + 1);
            } else {
                dirPath = "./";
            }
            this->_configLoader.loadEntitiesConfig(dirPath + "entity_files/pause_menu.json");
        } catch (const std::exception &e) {
            std::cerr << "Failed to load pause menu on server: " << e.what() << std::endl;
            // Create a minimal pause_state entity if loading fails
            Entity pauseEntity = this->_registry.spawnEntity();
            this->_registry.addComponent<COMPONENT::pause_state>(pauseEntity, COMPONENT::pause_state{});
        }
    }
}

void rtype::engine::GameEngine::handleScene()
{
    std::vector<rtype::engine::event::changeScene> events = this->_registry.getLetterBox().read<rtype::engine::event::changeScene>();

    if (events.empty())
        return;
    this->_configLoader.loadScene(events[events.size() - 1].sceneId);
}
