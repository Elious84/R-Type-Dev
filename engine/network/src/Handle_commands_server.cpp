/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Handle_commands_server
*/

#include "Server.hpp"
#include "net_data_reasons.hpp"
#include <iostream>

void rtype::engine::network::Server::handleConnect(const std::string &clientIP, const uint16_t &clientPort) {
    bool success = this->addClient(clientIP, clientPort);

    if (success) {
        uint64_t clientID = this->_clients.back().client_id;

        // Try to assign a controllable entity to the client
        bool entityAssigned = this->assignControllableEntity(clientID);

        if (entityAssigned) {
            // Entity successfully assigned, send ACCEPT
            accept_packet_t acceptPacket;
            acceptPacket.client_id = clientID;
            std::vector<uint8_t> response = this->_serialization.serialize_accept_packet(acceptPacket);
            this->_network.send(response, clientIP, clientPort);

            std::cout << "[SERVER] Client connected: " << clientIP << ":" << clientPort
                      << " (ID: " << static_cast<int>(acceptPacket.client_id) << ")" << std::endl;
        } else {
            // No more controllable entities available, send DENY and remove the client
            deny_packet_t denyPacket;
            denyPacket.reason = rtype::engine::network::Reason::NO_MORE_ENTITY_CONTROLLABLE;
            std::vector<uint8_t> response = this->_serialization.serialize_deny_packet(denyPacket);
            this->_network.send(response, clientIP, clientPort);

            std::cout << "[SERVER] Client denied: " << clientIP << ":" << clientPort
                      << " (Reason: " << reasonsMap.at(denyPacket.reason) << ")" << std::endl;

            // Remove the client since no entity can be assigned
            this->removeClient(clientID);
        }
    } else {
        // Server is full, send DENY with FULL reason
        deny_packet_t denyPacket;
        denyPacket.reason = rtype::engine::network::Reason::FULL;
        std::vector<uint8_t> response = this->_serialization.serialize_deny_packet(denyPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Client denied: " << clientIP << ":" << clientPort
                  << " (Reason: " << reasonsMap.at(denyPacket.reason) << ")" << std::endl;
    }
}

void rtype::engine::network::Server::handleDisconnect(const std::string &clientIP, const uint16_t &clientPort) {
    for (const client_info &client : this->_clients) {
        if (client.ip_address == clientIP && client.port == clientPort) {
            std::cout << "[SERVER] Client disconnected: " << clientIP << ":" << clientPort
                      << " (ID: " << client.client_id << ")" << std::endl;

            // Release the controllable entity assigned to this client
            this->releaseControllableEntity(client.client_id);

            this->removeClient(client.client_id);
            break;
        }
    }
}

void rtype::engine::network::Server::handleKick(const uint64_t &clientID, const Reason &reason) {
    for (const client_info &client : this->_clients) {
        if (client.client_id == clientID) {
            kick_packet_t kickPacket;
            kickPacket.client_id = clientID;
            kickPacket.reason = reason;
            std::vector<uint8_t> buffer = this->_serialization.serialize_kick_packet(kickPacket);
            this->_network.send(buffer, client.ip_address, client.port);

            std::cout << "[SERVER] Kicked client: " << client.ip_address << ":" << client.port
                      << " (ID: " << clientID << ") - Reason: "
                      << reasonsMap.at(reason) << std::endl;

            // Release the controllable entity assigned to this client
            this->releaseControllableEntity(clientID);

            this->removeClient(clientID);
            break;
        }
    }
}

void rtype::engine::network::Server::handlePing(const std::string &clientIP, const uint16_t &clientPort) {
    for (client_info &client : this->_clients) {
        if (client.ip_address == clientIP && client.port == clientPort) {
            client.last_ping_response = std::chrono::steady_clock::now();
            std::cout << "[SERVER] Received PING from client " << clientIP << ":" << clientPort
                      << " (ID: " << client.client_id << ")" << std::endl;
            break;
        }
    }
}

void rtype::engine::network::Server::handleInput(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort) {
    std::optional<client_info> client = this->getClient(clientIP, clientPort);

    if (!client) {
        return;
    }

    Serialization ser;
    std::optional<input_packet_t> packet = ser.deserialize_input_buffer(buffer);

    if (!packet) {
        return;
    }

    size_t entity_id = this->_clientToEntityMap[client.value().client_id];
    rtype::engine::component::velocity &vel = this->_registry.getComponents<rtype::engine::component::velocity>()[entity_id].value();
    rtype::engine::component::controllable &ctrl = this->_registry.getComponents<rtype::engine::component::controllable>()[entity_id].value();

    switch (packet->input) {
        case rtype::engine::network::Input::UP:
            vel.y = -ctrl.speed;
            break;
        case rtype::engine::network::Input::DOWN:
            vel.y = ctrl.speed;
            break;
        case rtype::engine::network::Input::LEFT:
            vel.x = -ctrl.speed;
            break;
        case rtype::engine::network::Input::RIGHT:
            vel.x = ctrl.speed;
            break;
        default:
            break;
    }
}
