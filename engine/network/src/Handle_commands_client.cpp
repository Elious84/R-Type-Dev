/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Handle_commands_client
*/

#include "Client.hpp"
#include "net_data_reasons.hpp"
#include <iostream>

void rtype::engine::network::Client::handleAccept(const std::vector<uint8_t> &buffer) {
    std::optional<accept_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::accept_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_id = packet->client_id;
    this->_isConnected = true;

    std::cout << "ACCEPT: Connected to server with ID: " << static_cast<int>(this->_id) << std::endl;
}

void rtype::engine::network::Client::handleDeny(const std::vector<uint8_t> &buffer) {
    std::optional<deny_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::deny_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_isConnected = false;
    this->_shouldClose = true;

    std::cout << "DENY: Connection denied by server. Reason: "
              << reasonsMap.at(packet->reason) << std::endl;
}

void rtype::engine::network::Client::handleDisconnect(const std::vector<uint8_t> &) {
    this->_isConnected = false;
    this->_shouldClose = true;

    std::cout << "DISCONNECT: Disconnected from server" << std::endl;
}

void rtype::engine::network::Client::handleKick(const std::vector<uint8_t> &buffer) {
    std::optional<kick_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::kick_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_isConnected = false;
    this->_shouldClose = true;

    std::cout << "KICK: Kicked from server. Reason: "
              << reasonsMap.at(packet->reason) << std::endl;
}

void rtype::engine::network::Client::handlePing(const std::vector<uint8_t> &) {
    std::cout << "[CLIENT] Received PING from server, responding..." << std::endl;

    // Respond to server with PING
    ping_packet_t pingPacket;
    std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::ping_packet_t>(pingPacket);
    this->_network.send(response, this->_serverIP, this->_serverPort);
}

void rtype::engine::network::Client::handleWorldUpdate(const std::vector<uint8_t> &buffer) {
    std::cout << "[CLIENT] Received WORLD_UPDATE" << std::endl;

    this->_serialization.deserialize_world_update_buffer(this->_registry, buffer);
}

void rtype::engine::network::Client::handleEntityUpdate(const std::vector<uint8_t> &buffer) {
    std::cout << "[CLIENT] Received ENTITY_UPDATE" << std::endl;

    this->_serialization.deserialize_entity_update_buffer(this->_registry, buffer);
}

void rtype::engine::network::Client::handleReconciliation(const std::vector<uint8_t> &buffer)
{
    std::optional<rtype::engine::network::input_packet_t> packet =
        this->_serialization.deserialize<rtype::engine::network::input_packet_t>(buffer);

    if (!packet) {
        return;
    }
    std::cout << "[CLIENT] Received INPUT (" << packet->input_id << ")" << std::endl;
    this->_last_input_id = packet->input_id;
}

void rtype::engine::network::Client::handleAcceptLobby(const std::vector<uint8_t> &) {
    // TODO: Implement lobby functionality
    std::cout << "[CLIENT] Received ACCEPT_LOBBY (not implemented)" << std::endl;
}

void rtype::engine::network::Client::handleDenyLobby(const std::vector<uint8_t> &) {
    // TODO: Implement lobby functionality
    std::cout << "[CLIENT] Received DENY_LOBBY (not implemented)" << std::endl;
}

void rtype::engine::network::Client::handleLobbyState(const std::vector<uint8_t> &) {
    // TODO: Implement lobby functionality
    std::cout << "[CLIENT] Received LOBBY_STATE (not implemented)" << std::endl;
}

void rtype::engine::network::Client::handleStartGame(const std::vector<uint8_t> &) {
    // TODO: Implement lobby functionality
    std::cout << "[CLIENT] Received START_GAME (not implemented)" << std::endl;
}

void rtype::engine::network::Client::handleReconciliation(const std::vector<uint8_t> &buffer) {
    std::optional<input_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::input_packet_t>(buffer);

    if (!packet) {
        return;
    }

    // Update last input ID received from server
    this->_lastInputID = packet->input_id;

    std::cout << "[CLIENT] Received reconciliation input ID: " << packet->input_id << std::endl;
}
