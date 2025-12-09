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

#define MAX_CLIENTS 4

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
    };

    class Server {
        public:
            /**
             * @brief Construct a new Server object
             * 
             * @param port Port of the server
             * @param maxClients Max number of clients acceptable (default: 4)
             */
            Server(const uint16_t &port, const uint64_t &maxClients = MAX_CLIENTS);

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

        private:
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
    };
}

#endif /* !SERVER_HPP_ */
