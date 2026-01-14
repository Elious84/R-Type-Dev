/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#ifndef GAMEENGINE_HPP_
#define GAMEENGINE_HPP_

#include <raylib.h>

#include "Config.hpp"
#include "Entity.hpp"
#include "Registry.hpp"
#include "ConfigLoader.hpp"

#include "sim_position.hpp"
#include "sim_velocity.hpp"
#include "sim_physics.hpp"
#include "sim_collisions.hpp"
#include "sim_life.hpp"

#include "logic_elapsed_time_sys.hpp"
#include "logic_life_time_sys.hpp"
#include "logic_entity_spawner_sys.hpp"
#include "logic_control.hpp"

#include "utl_scripts_sys.hpp"

#include "graph_drawable.hpp"
#include "graph_drawable_sys.hpp"
#include "graph_comp.hpp"
#include "graph_render_sys.hpp"
#include "graph_animation_sys.hpp"

#include "net_client_running_sys.hpp"
#include "net_delete_old_client_inputs_sys.hpp"
#include "net_send_client_inputs_sys.hpp"
#include "net_server_running_sys.hpp"
#include "net_set_server_last_received_input_sys.hpp"
#include "net_world_snapshot_sending_sys.hpp"
#include "clear_input_queues_sys.hpp"

#include "Server.hpp"
#include "Client.hpp"
#include "LobbyRenderer.hpp"
#include <atomic>

#include "net_client_running_sys.hpp"
#include "net_delete_old_client_inputs_sys.hpp"
#include "net_send_client_inputs_sys.hpp"
#include "net_server_running_sys.hpp"
#include "net_set_server_last_received_input_sys.hpp"
#include "net_world_snapshot_sending_sys.hpp"
#include "clear_input_queues_sys.hpp"

extern std::atomic<bool> g_shouldStop;

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system
#define SYS_TYPE rtype::engine::GameEngine::systemType
#define S_CLOCK std::chrono::steady_clock
#define S_CLOCK2 std::chrono::_V2::steady_clock

namespace rtype {
    namespace engine {
        /**
         * @brief Game engine object
         *
         */
        class GameEngine {
            public:
                enum systemType{
                    LOGIC,
                    SIMULATION,
                    RENDERING,
                    NETWORK_RECV,
                    NETWORK_SEND
                };

                /**
                 * @brief Enumeration of types of the engine
                 *
                 */
                enum EngineMode {
                    NONE,
                    CLIENT,
                    SERVER
                };

                /**
                 * @brief Construct a new Game Engine object
                 *
                 * @param type Type of the engine
                 * @param configFilePath Path of the directory containing all the config files
                 * @param serverIP IP address of the server
                 * @param port Port of the server
                 */
                GameEngine(const EngineMode &mode, const std::string &configFilePath, const std::string &serverIP, const unsigned short &port);

                /**
                 * @brief Destroy the Game Engine object
                 *
                 */
                ~GameEngine() = default;

                /**
                 * @brief Run the game engine
                 *
                 */
                void run();

            private:
                /**
                 * @brief Start server or connect client according to the mode
                 * 
                 * @param mode Launch mode of the engine
                 */
                void setupEngine(const EngineMode &mode);

                /**
                 * @brief Determine the window name according to the mode
                 * 
                 * @param mode Launch mode of the engine
                 * @return std::string Window's name
                 */
                std::string getWindowName(const EngineMode &mode) const;

                /**
                 * @brief Components registering
                 * 
                 */
                void registerComponents();

                /**
                 * @brief Systems registering
                 * 
                 */
                void registerSystems();

                /**
                 * @brief Register systems if engine launched in client mode
                 *
                 */
                void registerClientSystems();

                /**
                 * @brief Register systems if engine launched in server mode
                 *
                 */
                void registerServerSystems();

                /**
                 * @brief Register systems if engine launched in local mode
                 * 
                 */
                void registerLocalSystems();

                /**
                 * @brief Generates the entities and affect them their components
                 *
                 */
                void spawnEntities();

                /**
                 * @brief Run server function
                 * 
                 */
                void runServer();

                /**
                 * @brief Run client function
                 * 
                 */
                void runWindowed();

                /**
                 * @brief Registry object
                 *
                 */
                rtype::engine::Registry _registry;

                /**
                 * @brief Type of the engine (server, client or none)
                 *
                 */
                EngineMode _mode;

                /**
                 * @brief Config directory path
                 *
                 */
                std::string _configFilePath;

                rtype::engine::ConfigLoader _configLoader;

                /**
                 * @brief Script Manager object
                 *
                 */
                rtype::engine::system::Scripts _scriptManager;

                /**
                 * @brief Server objet
                 *
                 */
                rtype::engine::network::Server _server;

                /**
                 * @brief Client object (only used in client mode)
                 *
                 */
                rtype::engine::network::Client _client;

                /**
                 * @brief Lobby renderer (only used in client mode)
                 *
                 */
                rtype::engine::LobbyRenderer _lobbyRenderer;
        };
    }
}

#endif /* !GAMEENGINE_HPP_ */
