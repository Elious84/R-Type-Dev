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
        accept_packet_t acceptPacket;
        acceptPacket.client_id = this->_clients.back().client_id;
        std::vector<uint8_t> response = this->_serialization.serialize_accept_packet(acceptPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Client connected: " << clientIP << ":" << clientPort
                  << " (ID: " << static_cast<int>(acceptPacket.client_id) << ")" << std::endl;
    } else {
        deny_packet_t denyPacket;
        denyPacket.reason = rtype::engine::network::Reason::FULL;
        std::vector<uint8_t> response = this->_serialization.serialize_deny_packet(denyPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Client denied: " << clientIP << ":" << clientPort
                  << " (Reason: " << reasonsMap.at(denyPacket.reason) << ")" << std::endl;
    }
}

void rtype::engine::network::Server::handleDisconnect(const std::string &clientIP, const uint16_t &clientPort) {
    for (const auto &client : this->_clients) {
        if (client.ip_address == clientIP && client.port == clientPort) {
            std::cout << "[SERVER] Client disconnected: " << clientIP << ":" << clientPort
                      << " (ID: " << static_cast<int>(client.client_id) << ")" << std::endl;
            this->removeClient(client.client_id);
            break;
        }
    }
}
