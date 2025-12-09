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
    accept_packet_t packet = this->_serialization.deserialize_accept_buffer(buffer);

    this->_id = packet.client_id;
    this->_isConnected = true;

    std::cout << "Connected to server with ID: " << static_cast<int>(this->_id) << std::endl;
}

void rtype::engine::network::Client::handleDeny(const std::vector<uint8_t> &buffer) {
    deny_packet_t packet = this->_serialization.deserialize_deny_buffer(buffer);

    this->_isConnected = false;

    std::cout << "Connection denied by server. Reason: "
              << reasonsMap.at(packet.reason) << std::endl;
}
