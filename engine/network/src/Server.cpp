/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#include "Server.hpp"

rtype::engine::network::Server::Server(const uint16_t &port, Network &network, const uint64_t &maxClients) :
    _port(port),
    _maxClients(maxClients),
    _network(network)
{
    for (uint64_t i = maxClients; i >= 1; i--) {
        this->_freeClientsIds.push(i);
    }
    this->_isRunning = false;
}

bool rtype::engine::network::Server::addClient(const std::string &ip, const uint16_t &port) {
    if (this->_freeClientsIds.empty()) {
        return false;
    }

    client_info newClient;

    newClient.ip_address = ip;
    newClient.port = port;
    newClient.client_id = this->_freeClientsIds.top();
    this->_freeClientsIds.pop();
    this->_clients.push_back(newClient);
    return true;
}

bool rtype::engine::network::Server::removeClient(const uint64_t &id) {
    for (size_t i = 0; i < this->_clients.size(); i++) {
        if (this->_clients[i].client_id == id) {
            this->_clients.erase(this->_clients.begin() + i);
            this->_freeClientsIds.push(id);
            return true;
        }
    }
    return false;
}

uint16_t rtype::engine::network::Server::getPort() const {
    return this->_port;
}

bool rtype::engine::network::Server::isRunning() const {
    return this->_isRunning;
}

uint64_t rtype::engine::network::Server::getMaxClients() const {
    return this->_maxClients;
}

const std::stack<uint64_t> &rtype::engine::network::Server::getFreeClientsIds() const {
    return this->_freeClientsIds;
}

const std::vector<rtype::engine::network::client_info> &rtype::engine::network::Server::getClients() const {
    return this->_clients;
}

void rtype::engine::network::Server::handleCommand(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort) {
    if (buffer.empty()) {
        return;
    }

    OpCode opcode = this->_serialization.get_opcode(buffer);

    switch (opcode) {
        case OpCode::CONNECT:
            this->handleConnect(clientIP, clientPort);
            break;
        case OpCode::DISCONNECT:
            this->handleDisconnect(clientIP, clientPort);
            break;
        default:
            break;
    }
}

void rtype::engine::network::Server::run() {
    if (!this->_isRunning) {
        this->_network.bind(this->_port);
        this->_isRunning = true;
    }

    this->_network.pollPackets();

    std::string clientIP;
    uint16_t clientPort;
    std::vector<uint8_t> buffer;

    while (!(buffer = this->_network.receive(clientIP, clientPort)).empty()) {
        this->handleCommand(buffer, clientIP, clientPort);
    }
}
