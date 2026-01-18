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
#include "Zipper.hpp"

namespace rtype::engine::network {
    class Client {
        public:
            /**
             * @brief Construct a new Client object
             *
             */
            Client(Registry &registry, const std::string &serverIP, uint16_t serverPort);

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

            /**
             * @brief Get if the client should close
             *
             * @return true Should close
             * @return false Should not close
             */
            bool shouldClose() const;

            void connect();

            void disconnect();

            /**
             * @brief Handle incoming command from server
             *
             * @param buffer Buffer received from server
             */
            void handleCommand(const std::vector<uint8_t> &buffer);

            /**
             * @brief Run client tick, check for received packets and handle them
             * Call this method every tick/frame
             */
            void run();

            /**
             * @brief Send a buffer to the server
             *
             * @param buffer Buffer
             */
            void sendServer(const std::vector<uint8_t> &buffer);

            /**
             * @brief Join the lobby
             */
            void joinLobby();

            /**
             * @brief Toggle ready state in lobby
             */
            void toggleReady();

            /**
             * @brief Get if client is in lobby
             *
             * @return true In lobby
             * @return false Not in lobby
             */
            bool isInLobby() const;

            /**
             * @brief Get if client is ready
             *
             * @return true Ready
             * @return false Not ready
             */
            bool isReady() const;

            /**
             * @brief Get current lobby players
             *
             * @return const std::vector<player_t>& Lobby players
             */
            const std::vector<player_t>& getLobbyPlayers() const;

            /**
             * @brief Get last input ID received from server
             *
             * @return size_t& Reference to last input ID
             */
            size_t &getLastinputID();

            /**
             * @brief Send pause state to server
             *
             * @param isPaused True if game should be paused
             */
            void sendPauseState(bool isPaused);

        private:
            /**
             * @brief Handle ACCEPT opcode
             *
             * @param buffer Buffer received
             */
            void handleAccept(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle DENY opcode
             *
             * @param buffer Buffer received
             */
            void handleDeny(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle DISCONNECT opcode
             *
             * @param buffer Buffer received
             */
            void handleDisconnect(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle KICK opcode
             *
             * @param buffer Buffer received
             */
            void handleKick(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle PING opcode
             *
             * @param buffer Buffer received
             */
            void handlePing(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle ACCEPT_LOBBY opcode
             *
             * @param buffer Buffer received
             */
            void handleAcceptLobby(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle DENY_LOBBY opcode
             *
             * @param buffer Buffer received
             */
            void handleDenyLobby(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle LOBBY_STATE opcode
             *
             * @param buffer Buffer received
             */
            void handleLobbyState(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle START_GAME opcode
             *
             * @param buffer Buffer received
             */
            void handleStartGame(const std::vector<uint8_t> &buffer);

        private:
            /**
             * @brief Handle WORLD_UPDATE opcode
             * 
             * @param buffer Buffer received
             */
            void handleWorldUpdate(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle ENTITY_UPDATE opcode
             *
             * @param buffer Buffer received
             */
            void handleEntityUpdate(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle ENTITY_DESTROY opcode
             *
             * @param buffer Buffer received
             */
            void handleEntityDestroy(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle reconciliation (only in network mode)
             *
             * @param buffer Buffer received
             */
            void handleReconciliation(const std::vector<uint8_t> &buffer);

            /**
             * @brief Handle PAUSE_STATE opcode
             *
             * @param buffer Buffer received
             */
            void handlePauseState(const std::vector<uint8_t> &buffer);

            /**
             * @brief Registry object
             * 
             */
            Registry &_registry;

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
             * @brief Should the client close (kicked or disconnected by server)
             *
             */
            bool _shouldClose;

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
             * @brief Is client in lobby
             *
             */
            bool _inLobby;

            /**
             * @brief Is client ready in lobby
             *
             */
            bool _isReady;

            /**
             * @brief Current lobby players
             *
             */
            std::vector<player_t> _lobbyPlayers;

            /**
             * @brief Last input ID received from server
             *
             */
            size_t _lastInputID;
    };
}

#endif /* !CLIENT_HPP_ */
