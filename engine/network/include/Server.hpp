/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#ifndef SERVER_HPP_
#define SERVER_HPP_

#include <cstdint>
#include <functional>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <chrono>
#include <unordered_map>
#include "Network.hpp"
#include "Serialization.hpp"
#include "Registry.hpp"
#include "sim_velocity.hpp"
#include "graph_drawable.hpp"
#include "logic_controllable.hpp"
#include "Zipper.hpp"
#include "net_data_components.hpp"
#include "Utils.hpp"
#include "utl_script.hpp"
#include "sim_rectangular_hitbox.hpp"
#include "sim_layer.hpp"
#include "sim_mask.hpp"
#include "sim_collision.hpp"
#include "logic_elapsed_time_sys.hpp"
#include "graph_transform.hpp"
#include "graph_sprite.hpp"
#include "graph_animation.hpp"
#include "utl_name.hpp"
#include "utl_group.hpp"
#include "utl_score_int.hpp"

#define MAX_CLIENTS 4
#define PING_INTERVAL_SEC 20
#define INACTIVITY_TIMEOUT_SEC 120
#define COMPONENT rtype::engine::component

namespace rtype::engine::network {
    /**
     * @brief Game state enum
     */
    enum class GameState : uint8_t {
        LOBBY,
        GAME_ACTIVE
    };
    struct client_info {
        /**
         * @brief Client ID
         */
        uint64_t client_id = 0;

        /**
         * @brief Client IP address
         */
        std::string ip_address = "";

        /**
         * @brief Client port
         */
        uint16_t port = 0;

        /**
         * @brief Last ping response time
         */
        std::chrono::steady_clock::time_point last_ping_response;

        /**
         * @brief Is client ready in lobby
         */
        bool is_ready = false;

        /**
         * @brief Last input ID received from this client
         */
        size_t last_input_id = 0;
    };

    /**
     * @brief Game server handling client connections and synchronization.
     *
     * The Server class manages connected clients, handles incoming
     * network commands, synchronizes ECS entities, and assigns
     * controllable entities to clients. It is designed to be updated
     * every tick/frame.
     */
    class Server {
        public:
            /**
             * @brief Construct a new Server object
             *
             * @param port Port of the server
             * @param maxClients Max number of clients acceptable (default: 4)
             */
            Server(Registry &registry, const uint16_t &port, const uint64_t &maxClients = MAX_CLIENTS);

            /**
             * @brief Destroy the Server object
             *
             */
            ~Server() = default;

            /**
             * @brief Add a client to the list of handled clients
             *
             * @param ip IP of the client
             * @param port Port of the client
             * @return true The client has been added successfully
             * @return false The client can't be added because the server is full
             */
            bool addClient(const std::string &ip, const uint16_t &port);

            /**
             * @brief Remove a client
             *
             * @param id ID of the client to remove
             * @return true The client has been removed successfully
             * @return false The client can't be found
             */
            bool removeClient(const uint64_t &id);

            /**
             * @brief Get the server port
             *
             * @return uint16_t Port
             */
            uint16_t getPort() const;

            /**
             * @brief Check if the game is active (not in lobby)
             *
             * @return true Game is active
             * @return false Game is in lobby
             */
            bool isGameActive() const;

            /**
             * @brief Get if the server is running
             *
             * @return true The server is running
             * @return false The server is not running
             */
            bool isRunning() const;

            /**
             * @brief Get the max client acceptable
             *
             * @return uint64_t Max clients
             */
            uint64_t getMaxClients() const;

            /**
             * @brief Get the stack of free client IDs
             *
             * @return const std::stack<uint64_t>& The stack of free client IDs
             */
            const std::stack<uint64_t> &getFreeClientsIds() const;

            /**
             * @brief Get the clients list
             *
             * @return const std::vector<client_info>& Clients list
             */
            const std::vector<client_info> &getClients() const;

            /**
             * @brief Handle incoming command from client
             *
             * @param buffer Buffer received from client
             * @param clientIP IP address of the client
             * @param clientPort Port of the client
             */
            void handleCommand(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Run server tick, check for received packets and handle them
             * Call this method every tick/frame
             */
            void run();

            /**
             * @brief Broadcast a packet to all connected clients
             *
             * @param buffer Packet to broadcast
             */
            void broadcast(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle KICK - sends a kick packet to a specific client
             *
             * @param clientID ID of the client to kick
             * @param reason Reason for kicking
             */
            void handleKick(const uint64_t &clientID, const Reason &reason);

            /**
             * @brief Send PING to all clients
             */
            void sendPing();

            /**
             * @brief Kick inactive clients
             */
            void kickInactiveClients();

            /**
             * @brief Kick all connected clients with a specified reason
             *
             * @param reason Reason for kicking all clients
             */
            void kickAllClients(const Reason &reason);

            /**
             * @brief Get all controllable entities
             *
             * @param registry Registry object
             */
            void initControllableEntities(rtype::engine::Registry &registry);

            /**
             * @brief Assign a controllable entity to a client
             *
             * @param clientID ID of the client
             * @return true Entity was successfully assigned
             * @return false No more entities available
             */
            bool assignControllableEntity(const uint64_t &clientID);

            /**
             * @brief Release the controllable entity assigned to a client
             *
             * @param clientID ID of the client
             */
            void releaseControllableEntity(const uint64_t &clientID);

            /**
             * @brief Send updated entity component states to connected clients.
             *
             * Iterates over all registered components to determine
             * which component states need to be synchronized with clients.
             * When version checking is enabled, only components whose version
             * has changed since the last update are sent.
             *
             * @param versionCheck Enable component version comparison to reduce
             *                     network traffic by sending only modified data.
             */
            void sendWorldUpdate(bool versionCheck);

            /**
             * @brief Send to specific client the last input ID received
             *
             */
            void sendLastInputIDReceived();

            /**
             * @brief Send ENTITY_DESTROY packets for recently destroyed entities
             *
             * Broadcasts entity destruction notifications to all clients
             * for entities that have been killed since the last call.
             */
            void sendDestroyedEntities();

            /**
             * @brief Get the client to entity map
             *
             * @return const std::unordered_map<uint64_t, size_t>& Client to entity map
             */
            const std::unordered_map<uint64_t, size_t> &getClientToEntityMap() const;

            /**
             * @brief Get the client from its IP and port
             *
             * @param clientIP Client's IP
             * @param clientPort Client's port
             * @return std::optional<std::reference_wrapper<client_info>> Client infos
             */
            std::optional<std::reference_wrapper<client_info>> getClient(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Get the client from its ID
             *
             * @param clientID Client's ID
             * @return std::optional<std::reference_wrapper<client_info>> Client infos
             */
            std::optional<std::reference_wrapper<client_info>> getClient(uint64_t clientID);

        private:
            /**
             * @brief Handle CONNECT opcode
             *
             * @param clientIP IP address of the client
             * @param clientPort Port of the client
             */
            void handleConnect(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Handle DISCONNECT opcode
             *
             * @param clientIP IP address of the client
             * @param clientPort Port of the client
             */
            void handleDisconnect(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Handle PING opcode (response from client)
             *
             * @param clientIP IP address of the client
             * @param clientPort Port of the client
             */
            void handlePing(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Handle JOIN_LOBBY opcode
             *
             * @param clientIP IP address of the client
             * @param clientPort Port of the client
             */
            void handleJoinLobby(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Handle READY opcode
             *
             * @param clientIP IP address of the client
             * @param clientPort Port of the client
             */
            void handleReady(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Broadcast current lobby state to all clients
             */
            void broadcastLobbyState();

            /**
             * @brief Check if all clients are ready and start game if so
             */
            void checkAndStartGame();

            /**
             * @brief Start the game - assign entities and transition to GAME_ACTIVE
             */
            void startGame();

            /**
             * @brief Send to clients which entity they have control on
             *
             * @param client Client to send
             */
            void sendClientEntityControlled(const client_info &client);

        private:
            /**
             * @brief Inputs handling function
             *
             * @param clientIP IP of the client that sent the request
             * @param clientPort Port of the client that sent the request
             */
            void handleInput(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Handle PAUSE_STATE opcode - broadcast pause to all clients
             *
             * @param buffer Buffer received
             * @param clientIP IP of the client that sent the request
             * @param clientPort Port of the client that sent the request
             */
            void handlePauseState(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Register a component type for version tracking.
             *
             * Initializes an entry in the component version map for the
             * given component type if it does not already exist.
             *
             * @tparam Component Component type to register
             */
            template <typename Component>
            void registerComponent() {
                std::type_index key(typeid(Component));

                if (this->_componentsVersions.find(key) == this->_componentsVersions.end())
                    this->_componentsVersions[key] = rtype::utils::hybrid_array<uint64_t>{};
            }

            /**
             * @brief Set the version of a component for a specific entity.
             *
             * Updates or inserts the version number associated with the
             * given entity ID for the specified component type.
             *
             * @tparam Component Component type
             * @param id Entity ID
             * @param version New component version
             */
            template <typename Component>
            void setCompVersion(size_t id, uint32_t version) {
                this->_componentsVersions[typeid(Component)].insert_at(id, version);
            }

            /**
             * @brief Get or initialize the version of a component for an entity.
             *
             * If the entity or component version does not exist yet, it is
             * initialized to zero.
             *
             * @tparam Component Component type
             * @param id Entity ID
             * @return uint32_t Current component version
             */
            template <typename Component>
            uint32_t getAddCompVersion(size_t id)
            {
                rtype::utils::hybrid_array<uint64_t> &versions =
                    this->_componentsVersions[std::type_index(typeid(Component))];

                if (id >= versions.size())
                    this->setCompVersion<Component>(id, 0);
                if (!versions[id].has_value())
                    versions[id] = 0;

                return versions[id].value();
            }

            /**
             * @brief Check and update a component version for synchronization.
             *
             * Compares the ECS component version with the server stored
             * version for the given entity. If version checking is disabled or
             * the received version is newer, the local version is updated.
             *
             * @tparam Component Component type
             * @param versions ECS component versions array
             * @param entityId Entity ID
             * @param versionCheck Enable version comparison
             * @return true The component needs to be synchronized
             * @return false The component is already up-to-date
             */
            template <typename Component>
            bool handleCompVersion(const rtype::utils::hybrid_array<uint64_t> &versions,
                size_t entityId, bool versionCheck)
            {
                size_t version = versions[entityId].value();

                if (!versionCheck || this->getAddCompVersion<Component>(entityId) < version) {
                    this->setCompVersion<Component>(entityId, version);
                    return true;
                }
                return false;
            }

            /**
             * @brief Registry object
             *
             */
            Registry &_registry;

            /**
             * @brief Server port
             *
             */
            uint16_t _port;

            /**
             * @brief Indicates if the server is running
             *
             */
            bool _isRunning;

            /**
             * @brief Max client acceptable
             *
             */
            uint64_t _maxClients;

            /**
             * @brief Stack of free client IDs
             *
             */
            std::stack<uint64_t> _freeClientsIds;

            /**
             * @brief Clients list
             *
             */
            std::vector<client_info> _clients;

            /**
             * @brief IO context for network operations
             *
             */
            asio::io_context _io_context;

            /**
             * @brief Network instance for sending/receiving data
             *
             */
            Network _network;

            /**
             * @brief Serialization instance for packet serialization
             *
             */
            Serialization _serialization;

            /**
             * @brief Last time a ping was sent to all clients
             */
            std::chrono::steady_clock::time_point _lastPingSentTime;

            /**
             * @brief Stack of available controllable entity IDs
             */
            std::queue<size_t> _availableControllableEntities;

            /**
             * @brief Map of client ID to assigned controllable entity ID
             */
            std::unordered_map<uint64_t, size_t> _clientToEntityMap;

            /**
             * @brief Component version storage used for network synchronization.
             *
             * Maps each component type to an array of version numbers indexed
             * by entity ID. Versions are used to detect changes in components
             * and determine whether updates need to be sent to clients.
             */
            std::unordered_map<std::type_index, rtype::utils::hybrid_array<uint64_t>> _componentsVersions;

            /**
             * @brief Lobby or game active state
             *
             */
            GameState _gameState;

    };
}

#endif /* !SERVER_HPP_ */
