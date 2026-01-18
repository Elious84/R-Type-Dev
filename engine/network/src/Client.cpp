/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Client
*/

#include "Client.hpp"

rtype::engine::network::Client::Client(Registry &registry, const std::string &serverIP, uint16_t serverPort) :
    _registry(registry),
    _id(0),
    _serverIP(serverIP),
    _serverPort(serverPort),
    _isConnected(false),
    _shouldClose(false),
    _io_context(),
    _network(_io_context),
    _inLobby(false),
    _isReady(false),
    _lobbyPlayers(),
    _lastInputID(0)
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

bool rtype::engine::network::Client::shouldClose() const {
    return this->_shouldClose;
}

void rtype::engine::network::Client::connect() {
    connect_packet_t packet;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::connect_packet_t>(packet);

    this->_network.send(buffer, this->_serverIP, this->_serverPort);
}

void rtype::engine::network::Client::disconnect() {
    disconnect_packet_t packet;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::disconnect_packet_t>(packet);

    this->_network.send(buffer, this->_serverIP, this->_serverPort);
}

void rtype::engine::network::Client::handleCommand(const std::vector<uint8_t> &buffer) {
    if (buffer.empty()) {
        return;
    }

    OpCode opcode = this->_serialization.get_opcode(buffer);

    switch (opcode) {
        case OpCode::ACCEPT:
            this->handleAccept(buffer);
            break;
        case OpCode::DENY:
            this->handleDeny(buffer);
            break;
        case OpCode::ACCEPT_LOBBY:
            this->handleAcceptLobby(buffer);
            break;
        case OpCode::DENY_LOBBY:
            this->handleDenyLobby(buffer);
            break;
        case OpCode::LOBBY_STATE:
            this->handleLobbyState(buffer);
            break;
        case OpCode::START_GAME:
            this->handleStartGame(buffer);
            break;
        case OpCode::DISCONNECT:
            this->handleDisconnect(buffer);
            break;
        case OpCode::KICK:
            this->handleKick(buffer);
            break;
        case OpCode::PING:
            this->handlePing(buffer);
            break;
        case OpCode::WORLD_UPDATE:
            this->handleWorldUpdate(buffer);
            break;
        case OpCode::ENTITY_UPDATE:
            this->handleEntityUpdate(buffer);
            break;
        case OpCode::ENTITY_DESTROY:
            this->handleEntityDestroy(buffer);
            break;
        case OpCode::INPUT:
            this->handleReconciliation(buffer);
            break;
        case OpCode::PAUSE_STATE:
            this->handlePauseState(buffer);
            break;
        default:
            std::cerr << "Invalid command. Opcode received: " << static_cast<int>(opcode) << std::endl;
            break;
    }
}

void rtype::engine::network::Client::run() {
    this->_network.pollPackets();

    std::string serverIP;
    uint16_t serverPort;
    std::vector<uint8_t> buffer;

    while (!(buffer = this->_network.receive(serverIP, serverPort)).empty()) {
        this->handleCommand(buffer);
    }
}

void rtype::engine::network::Client::sendServer(const std::vector<uint8_t> &buffer) {
    this->_network.send(buffer, this->_serverIP, this->_serverPort);
}

void rtype::engine::network::Client::joinLobby() {
    join_lobby_packet_t packet;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::join_lobby_packet_t>(packet);

    this->_network.send(buffer, this->_serverIP, this->_serverPort);
    std::cout << "[CLIENT] Sent JOIN_LOBBY request" << std::endl;
}

void rtype::engine::network::Client::toggleReady() {
    if (!this->_inLobby) {
        std::cerr << "[CLIENT] Cannot toggle ready - not in lobby" << std::endl;
        return;
    }

    ready_packet_t packet;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::ready_packet_t>(packet);

    this->_network.send(buffer, this->_serverIP, this->_serverPort);
    std::cout << "[CLIENT] Sent READY toggle" << std::endl;
}

bool rtype::engine::network::Client::isInLobby() const {
    return this->_inLobby;
}

bool rtype::engine::network::Client::isReady() const {
    return this->_isReady;
}

const std::vector<rtype::engine::network::player_t>& rtype::engine::network::Client::getLobbyPlayers() const {
    return this->_lobbyPlayers;
}

size_t &rtype::engine::network::Client::getLastinputID() {
    return this->_lastInputID;
}

void rtype::engine::network::Client::sendPauseState(bool isPaused) {
    pause_state_packet_t packet;
    packet.is_paused = isPaused ? 1 : 0;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::pause_state_packet_t>(packet);

    this->_network.send(buffer, this->_serverIP, this->_serverPort);
    std::cout << "[CLIENT] Sent PAUSE_STATE: " << (isPaused ? "PAUSED" : "UNPAUSED") << std::endl;
}
