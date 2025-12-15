/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#ifndef SERVER_HPP_
#define SERVER_HPP_

#include <cstdint>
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

#define MAX_CLIENTS 4
#define SECONDE_PING 20
#define COMPONENT rtype::engine::component

namespace rtype::engine::network {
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
    };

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
             * @brief Send PING to all clients and check for inactive clients
             */
            void sendPingAndCheckInactive();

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

            void sendUpdateEntities();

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
             * @brief Send to clients which entity they have control on
             * 
             * @param client Client to send
             */
            void sendClientEntityControlled(const client_info &client);

        private:
            /**
             * @brief Get the client from its IP and port
             * 
             * @param clientIP Client's IP
             * @param clientPort Client's port
             * @return std::optional<client_info> Client infos
             */
            std::optional<client_info> getClient(const std::string &clientIP, const uint16_t &clientPort);

            /**
             * @brief Inputs handling function
             * 
             * @param clientIP IP of the client that sent the request
             * @param clientPort Port of the client that sent the request
             */
            void handleInput(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort);

            template <typename Component>
            void registerComponent() {
                std::type_index key(typeid(Component));

                if (this->_componentsVersions.find(key) == this->_componentsVersions.end())
                    this->_componentsVersions[key] = containers::hybrid_array<uint32_t>{};
            }

            template <typename Component>
            void setCompVersion(size_t id, uint32_t version) {
                this->_componentsVersions[typeid(Component)].insert_at(id, version);
            }

            // template <typename Component>
            // uint32_t getAddCompVersion(size_t id) {
            //     std::type_index key(typeid(Component));
            //     std::optional<uint32_t> version;

            //     if (this->_componentsVersions.find(key) == this->_componentsVersions.end())
            //         this->setCompVersion<Component>(id, 0);
            //     version = this->_componentsVersions[typeid(Component)][id];
            //     if (!version.has_value())
            //         version.value() = 0;
            //     return version.value();
            // }

            template <typename Component>
            uint32_t getAddCompVersion(size_t id)
            {
                auto& versions = _componentsVersions[std::type_index(typeid(Component))];

                if (id >= versions.size())
                    this->setCompVersion<Component>(id, 0);
                auto& version = versions[id];
                if (!version.has_value())
                    version = 0;
                return version.value();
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
            boost::asio::io_context _io_context;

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

            std::unordered_map<std::type_index, containers::hybrid_array<uint32_t>> _componentsVersions;
    };
}

#endif /* !SERVER_HPP_ */
