/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Client
*/

#include "Client.hpp"

rtype::engine::network::Client::Client(const std::string &serverIP, uint16_t serverPort) :
    _id(0),
    _serverIP(serverIP),
    _serverPort(serverPort),
    _isConnected(false)
{
}

uint32_t rtype::engine::network::Client::getId() const {
    return this->_id;
}

const std::string &rtype::engine::network::Client::getServerIP() const {
    return this->_serverIP;
}

uint16_t rtype::engine::network::Client::getServerPort() const {
    return this->_serverPort;
}

bool rtype::engine::network::Client::isConnected() const {
    return this->_isConnected;
}
