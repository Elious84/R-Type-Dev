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
    _gameState(GameState::LOBBY)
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

bool rtype::engine::network::Server::isGameActive() const {
    return this->_gameState == GameState::GAME_ACTIVE;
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
        case OpCode::JOIN_LOBBY:
            this->handleJoinLobby(clientIP, clientPort);
            break;
        case OpCode::READY:
            this->handleReady(clientIP, clientPort);
            break;
        case OpCode::INPUT:
            this->handleInput(buffer, clientIP, clientPort);
            break;
        case OpCode::PAUSE_STATE:
            this->handlePauseState(buffer, clientIP, clientPort);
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

    // Send PING every PING_INTERVAL_SEC seconds.
    this->sendPing();

    // Kick clients that did not send PING packet in the last INACTIVITY_TIMEOUT_SEC seconds.
    this->kickInactiveClients();
}

void rtype::engine::network::Server::broadcast(const std::vector<uint8_t> &buffer) {
    std::vector<std::vector<uint8_t>> fragments = this->_network.split_packet(buffer);

    for (const client_info &client : this->_clients) {
        for (const std::vector<uint8_t> &fragment : fragments) {
            this->_network.raw_send(fragment, client.ip_address, client.port);
        }
    }
}

void rtype::engine::network::Server::sendPing() {
    std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();
    long timeSinceLastPing = std::chrono::duration_cast<std::chrono::seconds>(currentTime - this->_lastPingSentTime).count();

    // Send PING every PING_INTERVAL_SEC seconds
    if (timeSinceLastPing >= PING_INTERVAL_SEC) {
        ping_packet_t pingPacket;
        std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::ping_packet_t>(pingPacket);

        std::cout << "[SERVER] Sending PING to all clients" << std::endl;
        this->broadcast(buffer);
        this->_lastPingSentTime = currentTime;
    }
}

void rtype::engine::network::Server::kickInactiveClients() {
    std::chrono::steady_clock::time_point currentTime = std::chrono::steady_clock::now();

    for (const client_info &client : this->_clients) {
        long timeSinceLastResponse = std::chrono::duration_cast<std::chrono::seconds>(currentTime - client.last_ping_response).count();

        if (timeSinceLastResponse >= INACTIVITY_TIMEOUT_SEC) {
            this->handleKick(client.client_id, rtype::engine::network::Reason::INACTIVE);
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
        const rtype::utils::hybrid_array<rtype::engine::component::controllable> &controllables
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

std::optional<std::reference_wrapper<rtype::engine::network::client_info>> rtype::engine::network::Server::getClient(const std::string &clientIP, const uint16_t &clientPort) {
    for (client_info &client : this->_clients) {
        if (client.ip_address == clientIP && client.port == clientPort) {
            return std::ref(client);
        }
    }
    std::cerr << "Server: Invalid client (" << clientIP << ":" << clientPort << ")" << std::endl;
    return std::nullopt;
}

std::optional<std::reference_wrapper<rtype::engine::network::client_info>> rtype::engine::network::Server::getClient(uint64_t clientID) {
    for (client_info &client : this->_clients) {
        if (client.client_id == clientID) {
            return std::ref(client);
        }
    }
    std::cerr << "Server: Invalid client (ID: " << clientID << ")" << std::endl;
    return std::nullopt;
}

void rtype::engine::network::Server::sendWorldUpdate(bool versionCheck) {
    std::vector<uint8_t> worldUpdateBuffer;
    rtype::engine::Registry::VersionedStorage<COMPONENT::position> &posStor = this->_registry.getStorage<COMPONENT::position>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::proposed_position> &pPosStor = this->_registry.getStorage<COMPONENT::proposed_position>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::velocity> &velStor = this->_registry.getStorage<COMPONENT::velocity>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::drawable> &drawStor = this->_registry.getStorage<COMPONENT::drawable>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::script> &scriptStor = this->_registry.getStorage<COMPONENT::script>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::rectangular_hitbox> &rectHitboxStor = this->_registry.getStorage<COMPONENT::rectangular_hitbox>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::layer> &layerStor = this->_registry.getStorage<COMPONENT::layer>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::mask> &maskStor = this->_registry.getStorage<COMPONENT::mask>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::collision> &collisionStor = this->_registry.getStorage<COMPONENT::collision>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::elapsed_time> &eTimeStor = this->_registry.getStorage<COMPONENT::elapsed_time>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::transform2d> &transform2dStor = this->_registry.getStorage<COMPONENT::transform2d>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::sprite> &spriteStor = this->_registry.getStorage<COMPONENT::sprite>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::scrolling_background> &scrollBgStor = this->_registry.getStorage<COMPONENT::scrolling_background>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::name> &nameStor = this->_registry.getStorage<COMPONENT::name>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::group> &groupStor = this->_registry.getStorage<COMPONENT::group>();
    rtype::engine::Registry::VersionedStorage<COMPONENT::score_int> &scoreIntStor = this->_registry.getStorage<COMPONENT::score_int>();

    for (auto &&[entityId, pos, pPos, vel, draw, script, rectHitbox, layers, masks, collisions, eTime, transform2d, sprite, scrollBg, name, group, scoreInt] : rtype::IndexedOrZipper(
        posStor.components,
        pPosStor.components,
        velStor.components,
        drawStor.components,
        scriptStor.components,
        rectHitboxStor.components,
        layerStor.components,
        maskStor.components,
        collisionStor.components,
        eTimeStor.components,
        transform2dStor.components,
        spriteStor.components,
        scrollBgStor.components,
        nameStor.components,
        groupStor.components,
        scoreIntStor.components
    )) {
        std::vector<uint8_t> compsBuffer;

        if (pos.has_value() && this->handleCompVersion<COMPONENT::position>(posStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::POSITION, pos->x, pos->y);
        }
        if (pPos.has_value() && this->handleCompVersion<COMPONENT::proposed_position>(pPosStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::PROPOSED_POSITION, pPos->x, pPos->y);
        }
        if (vel.has_value() && this->handleCompVersion<COMPONENT::velocity>(velStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::VELOCITY, vel->x, vel->y);
        }
        if (draw.has_value() && this->handleCompVersion<COMPONENT::drawable>(drawStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::DRAWABLE, draw->color, draw->height, draw->width);
        }
        if (script.has_value() && this->handleCompVersion<COMPONENT::script>(scriptStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::SCRIPT, '\0');
            for (const char &c : script->filePath) {
                compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::SCRIPT, c);
            }
        }
        if (rectHitbox.has_value() && this->handleCompVersion<COMPONENT::rectangular_hitbox>(rectHitboxStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::RECTANGULAR_HITBOX, rectHitbox->width, rectHitbox->height);
        }
        if (layers.has_value() && this->handleCompVersion<COMPONENT::layer>(layerStor.versions, entityId, versionCheck)) {
            for (const unsigned int &i : layers->layerIds) {
                compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::LAYER, i);
            }
        }
        if (masks.has_value() && this->handleCompVersion<COMPONENT::mask>(maskStor.versions, entityId, versionCheck)) {
            for (const unsigned int &i : masks->layerIds) {
                compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::MASK, i);
            }
        }
        if (collisions.has_value() && this->handleCompVersion<COMPONENT::collision>(collisionStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::COLLISION, collisions->entityId, collisions->x, collisions->y, collisions->toi);
        }
        if (eTime.has_value() && this->handleCompVersion<COMPONENT::elapsed_time>(eTimeStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::ELAPSED_TIME);
        }
        if (transform2d.has_value() && this->handleCompVersion<COMPONENT::transform2d>(transform2dStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::TRANSFORM2D,
                transform2d->position.x, transform2d->position.y,
                transform2d->rotation,
                transform2d->scale.x, transform2d->scale.y,
                transform2d->origin.x, transform2d->origin.y);
        }
        if (sprite.has_value() && this->handleCompVersion<COMPONENT::sprite>(spriteStor.versions, entityId, versionCheck)) {
            // Build sprite buffer manually (component ID + variable-length texturePath + fixed data)
            std::vector<uint8_t> spriteBuffer;
            spriteBuffer.push_back(rtype::engine::network::Component::SPRITE);
            // Add texture path as null-terminated string
            for (const char &c : sprite->texturePath) {
                spriteBuffer.push_back(static_cast<uint8_t>(c));
            }
            spriteBuffer.push_back('\0');
            // Add source rectangle
            this->_serialization.net_buffer_append(spriteBuffer, sprite->source.x);
            this->_serialization.net_buffer_append(spriteBuffer, sprite->source.y);
            this->_serialization.net_buffer_append(spriteBuffer, sprite->source.width);
            this->_serialization.net_buffer_append(spriteBuffer, sprite->source.height);
            // Add tint color
            spriteBuffer.push_back(sprite->tint.r);
            spriteBuffer.push_back(sprite->tint.g);
            spriteBuffer.push_back(sprite->tint.b);
            spriteBuffer.push_back(sprite->tint.a);
            compsBuffer += spriteBuffer;
        }
        if (scrollBg.has_value() && this->handleCompVersion<COMPONENT::scrolling_background>(scrollBgStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::SCROLLING_BACKGROUND,
                scrollBg->scrollSpeed.x, scrollBg->scrollSpeed.y,
                scrollBg->currentOffset.x, scrollBg->currentOffset.y,
                static_cast<uint8_t>(scrollBg->autoScroll ? 1 : 0));
        }
        if (name.has_value() && this->handleCompVersion<COMPONENT::name>(nameStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::NAME, '\0');
            for (const char &c : name->name) {
                compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::NAME, c);
            }
        }
        if (group.has_value() && this->handleCompVersion<COMPONENT::group>(groupStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::GROUP, '\0');
            for (const char &c : group->group) {
                compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::GROUP, c);
            }
        }
        if (scoreInt.has_value() && this->handleCompVersion<COMPONENT::score_int>(scoreIntStor.versions, entityId, versionCheck)) {
            compsBuffer += this->_serialization.serialize_component(rtype::engine::network::Component::SCORE_INT, scoreInt->score);
        }
        // Serialize buffer only if not empty.
        if (!compsBuffer.empty()) {
            worldUpdateBuffer += this->_serialization.serialize_entity(entityId, compsBuffer);
        }
    }
    // Serialize and broadcast buffer only if not empty.
    if (!worldUpdateBuffer.empty()) {
        worldUpdateBuffer = this->_serialization.serialize_world_update_packet(worldUpdateBuffer);
        this->broadcast(worldUpdateBuffer);
    }
}

void rtype::engine::network::Server::sendClientEntityControlled(const client_info &client) {
    size_t affectedEntityId = this->_clientToEntityMap[client.client_id];
    std::vector<uint8_t> controllableBuffer = this->_serialization.serialize_component(rtype::engine::network::Component::CONTROLLABLE);
    std::vector<uint8_t> entityBuffer = this->_serialization.serialize_entity(affectedEntityId, controllableBuffer);
    std::vector<uint8_t> entityUpdateBuffer = this->_serialization.serialize_entity_update_packet(entityBuffer);

    this->_network.send(entityUpdateBuffer, client.ip_address, client.port);
}

void rtype::engine::network::Server::sendLastInputIDReceived() {
    for (rtype::engine::network::client_info &client : this->_clients) {
        if (!client.last_input_id) {
            continue;
        }

        rtype::engine::network::input_packet_t packet;

        packet.input_id = client.last_input_id;
        this->_network.send(
            this->_serialization.serialize<rtype::engine::network::input_packet_t>(packet),
            client.ip_address,
            client.port
        );
        client.last_input_id = 0;
    }
}

const std::unordered_map<uint64_t, size_t> &rtype::engine::network::Server::getClientToEntityMap() const {
    return this->_clientToEntityMap;
}

void rtype::engine::network::Server::sendDestroyedEntities() {
    std::queue<size_t> destroyedEntities = this->_registry.getAndClearDestroyedEntities();

    while (!destroyedEntities.empty()) {
        size_t entityId = destroyedEntities.front();
        destroyedEntities.pop();

        entity_destroy_packet_t packet;
        packet.entity_id = entityId;

        std::vector<uint8_t> buffer = this->_serialization.serialize<entity_destroy_packet_t>(packet);
        this->broadcast(buffer);

        std::cout << "[SERVER] Sent ENTITY_DESTROY for entity " << entityId << std::endl;
    }
}
