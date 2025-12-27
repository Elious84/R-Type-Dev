/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Server
*/

#include "Server.hpp"
#include "net_data_reasons.hpp"
#include <iostream>

rtype::engine::network::Server::Server(Registry &registry, const uint16_t &port, const uint64_t &maxClients) :
    _registry(registry),
    _port(port),
    _maxClients(maxClients),
    _io_context(),
    _network(_io_context),
    _serialization(),
    _lastPingSentTime(std::chrono::steady_clock::now()),
    _componentsVersions(),
    _scriptsSent(false)
{
    for (uint64_t i = maxClients; i >= 1; i--) {
        this->_freeClientsIds.push(i);
    }
    this->_isRunning = false;
    this->registerComponent<COMPONENT::position>();
    this->registerComponent<COMPONENT::drawable>();
}

bool rtype::engine::network::Server::addClient(const std::string &ip, const uint16_t &port) {
    if (this->_freeClientsIds.empty()) {
        return false;
    }

    client_info newClient;

    newClient.ip_address = ip;
    newClient.port = port;
    newClient.client_id = this->_freeClientsIds.top();
    newClient.last_ping_response = std::chrono::steady_clock::now();
    this->_freeClientsIds.pop();
    this->_clients.push_back(newClient);
    return true;
}

bool rtype::engine::network::Server::removeClient(const uint64_t &id) {
    for (size_t i = 0; i < this->_clients.size(); i++) {
        if (this->_clients[i].client_id == id) {
            this->_freeClientsIds.push(id);
            this->_clients.erase(this->_clients.begin() + i);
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
        case OpCode::PING:
            this->handlePing(clientIP, clientPort);
            break;
        case OpCode::INPUT:
            // this->handleInput(buffer, clientIP, clientPort);
            break;
        default:
            std::cerr << "Invalid command. Opcode received: " << static_cast<int>(opcode) << std::endl;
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

    // Send PING every 30 seconds and check for inactive clients
    this->sendPingAndCheckInactive();
}

void rtype::engine::network::Server::broadcast(const std::vector<uint8_t> &buffer) {
    std::vector<std::vector<uint8_t>> fragments = this->_network.split_packet(buffer);

    for (const client_info &client : this->_clients) {
        for (const std::vector<uint8_t> &fragment : fragments) {
            this->_network.raw_send(fragment, client.ip_address, client.port);
        }
    }
}

void rtype::engine::network::Server::sendPingAndCheckInactive() {
    std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
    long timeSinceLastPing = std::chrono::duration_cast<std::chrono::seconds>(currentTime - this->_lastPingSentTime).count();

    // Send PING every SECONDE_PING seconds
    if (timeSinceLastPing >= SECONDE_PING) {
        std::cout << "[SERVER] Sending PING to all clients" << std::endl;
        ping_packet_t pingPacket;
        std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::ping_packet_t>(pingPacket);
        this->broadcast(buffer);
        this->_lastPingSentTime = currentTime;

        // Check for inactive clients (no response for more than SECONDE_PING seconds)
        std::vector<uint64_t> clientsToKick;
        for (const client_info &client : this->_clients) {
            long timeSinceLastResponse = std::chrono::duration_cast<std::chrono::seconds>(currentTime - client.last_ping_response).count();
            if (timeSinceLastResponse > SECONDE_PING) {
                clientsToKick.push_back(client.client_id);
            }
        }

        // Kick inactive clients
        for (const uint64_t &clientID : clientsToKick) {
            this->handleKick(clientID, rtype::engine::network::Reason::INACTIVE);
        }
    }
}

void rtype::engine::network::Server::kickAllClients(const Reason &reason) {
    kick_packet_t kickPacket;
    kickPacket.reason = reason;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::kick_packet_t>(kickPacket);

    this->broadcast(buffer);
    std::cout << "[SERVER] Kicked all clients - Reason: " << reasonsMap.at(reason) << std::endl;
    this->_clients.clear();
}

void rtype::engine::network::Server::initControllableEntities(rtype::engine::Registry &registry) {
        const containers::hybrid_array<rtype::engine::component::controllable> &controllables
            = registry.getComponents<rtype::engine::component::controllable>();

        // Iterate through all entities to find controllable ones
        for (size_t entityId = 0; entityId < controllables.size(); entityId++) {
            if (controllables[entityId].has_value()) {
                this->_availableControllableEntities.push(entityId);
            }
        }

        std::cout << "[SERVER] Initialized " << this->_availableControllableEntities.size()
                  << " controllable entities" << std::endl;
    }

bool rtype::engine::network::Server::assignControllableEntity(const uint64_t &clientID) {
    // Check if there are available entities
    if (this->_availableControllableEntities.empty()) {
        std::cout << "[SERVER] No more controllable entities available for client " << clientID << std::endl;
        return false;
    }

    // Get the next available entity
    size_t entityId = this->_availableControllableEntities.front();
    this->_availableControllableEntities.pop();

    // Assign the entity to the client
    this->_clientToEntityMap[clientID] = entityId;

    std::cout << "[SERVER] Assigned entity " << entityId << " to client " << clientID << std::endl;
    return true;
}

void rtype::engine::network::Server::releaseControllableEntity(const uint64_t &clientID) {
    // Check if the client has an assigned entity
    std::unordered_map<uint64_t, size_t>::iterator it = this->_clientToEntityMap.find(clientID);
    if (it != this->_clientToEntityMap.end()) {
        // Release the entity back to the pool
        size_t entityId = it->second;
        this->_availableControllableEntities.push(entityId);
        this->_clientToEntityMap.erase(it);

        std::cout << "[SERVER] Released entity " << entityId << " from client " << clientID << std::endl;
    }
}

std::optional<rtype::engine::network::client_info> rtype::engine::network::Server::getClient(const std::string &clientIP, const uint16_t &clientPort) {
    for (const client_info &client : this->_clients) {
        if (client.ip_address == clientIP && client.port == clientPort) {
            return client;
        }
    }
    std::cerr << "Server: Invalid client (" << clientIP << ":" << clientPort << ")" << std::endl;
    return std::nullopt;
}

void rtype::engine::network::Server::serializeDrawableEntity(std::vector<uint8_t> &compsBuffer, bool versionCheck, size_t entityId, rtype::engine::component::position &pos, rtype::engine::component::drawable &draw) {
    rtype::engine::Registry::VersionedStorage<COMPONENT::position> &posStor = this->_registry.getStorage<COMPONENT::position>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::drawable> &drawStor = this->_registry.getStorage<COMPONENT::drawable>();

    if (this->handleCompVersion<COMPONENT::position>(posStor.versions, entityId, versionCheck)) {
        compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::POSITION, pos.x, pos.y);
    }
    if (this->handleCompVersion<COMPONENT::drawable>(drawStor.versions, entityId, versionCheck)) {
        compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::DRAWABLE, draw.color, draw.height, draw.width);
    }
}

void rtype::engine::network::Server::serializeEntityScript(std::vector<uint8_t> &compsBuffer, bool versionCheck, size_t entityId, rtype::engine::component::script &script) {
    rtype::engine::Registry::VersionedStorage<COMPONENT::script> &scriptStor = this->_registry.getStorage<COMPONENT::script>();

    if (this->handleCompVersion<COMPONENT::script>(scriptStor.versions, entityId, versionCheck)) {
        for (const char &c : script.filePath) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::SCRIPT, c);
        }
    }
}

void rtype::engine::network::Server::sendWorldUpdate(bool versionCheck) {
    std::vector<uint8_t> worldUpdateBuffer;
    rtype::engine::Registry::VersionedStorage<COMPONENT::position> &posStor = this->_registry.getStorage<COMPONENT::position>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::drawable> &drawStor = this->_registry.getStorage<COMPONENT::drawable>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::script> &scriptStor = this->_registry.getStorage<COMPONENT::script>();

    for (auto &&[entityId, pos, draw, script] : rtype::IndexedOrZipper(posStor.components, drawStor.components, scriptStor.components)) {
        std::vector<uint8_t> compsBuffer;

        // Serialize drawable entities.
        if (pos.has_value() && draw.has_value()) {
            this->serializeDrawableEntity(compsBuffer, versionCheck, entityId, *pos, *draw);
        }
        // Serialize entity's script only if it has not already been sent.
        if (script.has_value() && !this->_scriptsSent) {
            this->serializeEntityScript(compsBuffer, versionCheck, entityId, *script);
        }
        if (!compsBuffer.empty()) {
            worldUpdateBuffer += this->_serialization.serialize_entity(entityId, compsBuffer);
        }
    }
    if (!worldUpdateBuffer.empty()) {
        worldUpdateBuffer = this->_serialization.serialize_world_update_packet(worldUpdateBuffer);
        this->broadcast(worldUpdateBuffer);
    }
    this->_scriptsSent = true;
}

void rtype::engine::network::Server::sendClientEntityControlled(const client_info &client) {
    size_t affectedEntityId = this->_clientToEntityMap[client.client_id];
    std::vector<uint8_t> controllableBuffer = this->_serialization.serialize_component(rtype::engine::network::Component::CONTROLLABLE);
    std::vector<uint8_t> entityBuffer = this->_serialization.serialize_entity(affectedEntityId, controllableBuffer);
    std::vector<uint8_t> entityUpdateBuffer = this->_serialization.serialize_entity_update_packet(entityBuffer);

    this->_network.send(entityUpdateBuffer, client.ip_address, client.port);
}
