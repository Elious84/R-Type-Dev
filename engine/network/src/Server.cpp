/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#include "Server.hpp"

rtype::engine::network::Server::Server(const uint16_t &port, const uint64_t &maxClients) :
    _port(port),
    _maxClients(maxClients)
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
