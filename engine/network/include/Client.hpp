/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Client
*/

#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include <cstdint>
#include <string>
#include <vector>
#include "net_data_opcodes.hpp"
#include "Network.hpp"
#include "Serialization.hpp"

namespace rtype::engine::network {
    class Client {
        public:
            /**
             * @brief Construct a new Client object
             *
             */
            Client(const std::string &serverIP, uint16_t serverPort, Network &network);

            /**
             * @brief Destroy the Client object
             * 
             */
            ~Client() = default;

            /**
             * @brief Get the client ID
             * 
             * @return uint32_t Client ID
             */
            uint32_t getId() const;

            /**
             * @brief Get the server IP
             * 
             * @return const std::string& Server IP
             */
            const std::string &getServerIP() const;

            /**
             * @brief Get the server port
             * 
             * @return uint16_t Server port
             */
            uint16_t getServerPort() const;

            /**
             * @brief Get if the client is connected to the server
             * 
             * @return true Is connected
             * @return false Is not connected
             */
            bool isConnected() const;

            void connect();

            void disconnect();

        private:
            /**
             * @brief Client ID
             * 
             */
            uint32_t _id;

            /**
             * @brief Server IP
             * 
             */
            std::string _serverIP;

            /**
             * @brief Server port
             * 
             */
            uint16_t _serverPort;

            /**
             * @brief Is client connected to the server ?
             *
             */
            bool _isConnected;

            /**
             * @brief Network instance for sending/receiving data
             *
             */
            Network &_network;

            /**
             * @brief Serialization instance for packet serialization
             *
             */
            Serialization _serialization;
    };
}

#endif /* !CLIENT_HPP_ */
