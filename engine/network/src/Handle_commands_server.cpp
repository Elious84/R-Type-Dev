/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Handle_commands_server
*/

#include "Server.hpp"
#include "net_data_reasons.hpp"
#include "ui_pause_menu.hpp"
#include <iostream>

void rtype::engine::network::Server::handleConnect(const std::string &clientIP, const uint16_t &clientPort) {
    bool success = this->addClient(clientIP, clientPort);

    if (!success) {
        // Server is full, send DENY with FULL reason
        deny_packet_t denyPacket;
        denyPacket.reason = rtype::engine::network::Reason::FULL;
        std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::deny_packet_t>(denyPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Client denied: " << clientIP << ":" << clientPort
                  << " (Reason: " << reasonsMap.at(denyPacket.reason) << ")" << std::endl;
        return;
    }

    uint64_t clientID = this->_clients.back().client_id;

    // If in LOBBY state, just accept the connection without assigning entity
    // Entity will be assigned later when game starts
    if (this->_gameState == GameState::LOBBY) {
        accept_packet_t acceptPacket;
        acceptPacket.client_id = clientID;
        std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::accept_packet_t>(acceptPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Client connected: " << clientIP << ":" << clientPort
                  << " (ID: " << static_cast<int>(acceptPacket.client_id) << ")" << std::endl;
        return;
    }

    // If GAME_ACTIVE, try to assign entity immediately (mid-game join)
    bool entityAssigned = this->assignControllableEntity(clientID);

    if (entityAssigned) {
        // Entity successfully assigned, send ACCEPT
        accept_packet_t acceptPacket;
        acceptPacket.client_id = clientID;
        std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::accept_packet_t>(acceptPacket);
        this->_network.send(response, clientIP, clientPort);

        this->sendClientEntityControlled(this->_clients.back());

        std::cout << "[SERVER] Client connected: " << clientIP << ":" << clientPort
                  << " (ID: " << static_cast<int>(acceptPacket.client_id) << ")" << std::endl;
        this->sendWorldUpdate(false);
    } else {
        // No more controllable entities available, send DENY and remove the client
        deny_packet_t denyPacket;
        denyPacket.reason = rtype::engine::network::Reason::NO_MORE_ENTITY_CONTROLLABLE;
        std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::deny_packet_t>(denyPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Client denied: " << clientIP << ":" << clientPort
                  << " (Reason: " << reasonsMap.at(denyPacket.reason) << ")" << std::endl;

        // Remove the client since no entity can be assigned
        this->removeClient(clientID);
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

            // If in lobby, broadcast updated state
            if (this->_gameState == GameState::LOBBY) {
                this->broadcastLobbyState();
            }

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
            std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::kick_packet_t>(kickPacket);
            this->_network.send(buffer, client.ip_address, client.port);

            std::cout << "[SERVER] Kicked client: " << client.ip_address << ":" << client.port
                      << " (ID: " << clientID << ") - Reason: "
                      << reasonsMap.at(reason) << std::endl;

            // Release the controllable entity assigned to this client
            this->releaseControllableEntity(clientID);

            this->removeClient(clientID);

            // If in lobby, broadcast updated state
            if (this->_gameState == GameState::LOBBY) {
                this->broadcastLobbyState();
            }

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
    // Ignore inputs during lobby
    if (this->_gameState == GameState::LOBBY) {
        return;
    }

    std::optional<std::reference_wrapper<client_info>> client = this->getClient(clientIP, clientPort);

    if (!client) {
        return;
    }

    Serialization ser;
    std::optional<input_packet_t> packet = ser.deserialize<rtype::engine::network::input_packet_t>(buffer);

    if (!packet) {
        return;
    }

    std::cout << "[SERVER] Received INPUT " << packet->input << " (ID: " << packet->input_id << ") from client " << clientIP << ":" << clientPort
              << " (ID: " << client->get().client_id << ")" << std::endl;

    size_t entity_id = this->_clientToEntityMap[client->get().client_id];

    std::optional<rtype::engine::component::controllable> &ctrbl
        = this->_registry.getComponents<rtype::engine::component::controllable>()[entity_id];

    if (ctrbl.has_value()) {
        ctrbl->inputs.push_back({packet->input_id, packet->input});

        // Store last input ID for reconciliation
        if (packet->input_id > 0) {
            client->get().last_input_id = packet->input_id;
        }
    }
}

void rtype::engine::network::Server::handleJoinLobby(const std::string &clientIP, const uint16_t &clientPort) {
    // Only allow joins in LOBBY state
    if (this->_gameState != GameState::LOBBY) {
        deny_lobby_packet_t denyPacket;
        denyPacket.reason = rtype::engine::network::Reason::UNSPECIFIED;
        std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::deny_lobby_packet_t>(denyPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Lobby join denied: " << clientIP << ":" << clientPort
                  << " (Reason: Game already in progress)" << std::endl;
        return;
    }

    // Find already connected client
    std::optional<std::reference_wrapper<client_info>> clientOpt = this->getClient(clientIP, clientPort);

    if (!clientOpt) {
        // Client not found - must connect first
        deny_lobby_packet_t denyPacket;
        denyPacket.reason = rtype::engine::network::Reason::UNSPECIFIED;
        std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::deny_lobby_packet_t>(denyPacket);
        this->_network.send(response, clientIP, clientPort);

        std::cout << "[SERVER] Lobby join denied: " << clientIP << ":" << clientPort
                  << " (Reason: Client not connected)" << std::endl;
        return;
    }

    client_info &client = clientOpt->get();

    // Send ACCEPT_LOBBY with client ID
    accept_lobby_packet_t acceptPacket;
    acceptPacket.client_id = client.client_id;
    std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::accept_lobby_packet_t>(acceptPacket);
    this->_network.send(response, clientIP, clientPort);

    std::cout << "[SERVER] Client joined lobby: " << clientIP << ":" << clientPort
              << " (ID: " << static_cast<int>(client.client_id) << ")" << std::endl;

    // Broadcast updated lobby state to all clients
    this->broadcastLobbyState();
}

void rtype::engine::network::Server::handleReady(const std::string &clientIP, const uint16_t &clientPort) {
    // Only allow ready changes in LOBBY state
    if (this->_gameState != GameState::LOBBY) {
        std::cerr << "[SERVER] Received READY from client in non-lobby state" << std::endl;
        return;
    }

    // Find the client and toggle ready state
    for (client_info &client : this->_clients) {
        if (client.ip_address == clientIP && client.port == clientPort) {
            client.is_ready = !client.is_ready;  // Toggle ready state

            std::cout << "[SERVER] Client " << clientIP << ":" << clientPort
                      << " (ID: " << client.client_id << ") is now "
                      << (client.is_ready ? "READY" : "NOT READY") << std::endl;

            // Broadcast updated lobby state
            this->broadcastLobbyState();

            // Check if all clients are ready
            this->checkAndStartGame();
            return;
        }
    }

    std::cerr << "[SERVER] Received READY from unknown client: " << clientIP << ":" << clientPort << std::endl;
}

void rtype::engine::network::Server::broadcastLobbyState() {
    lobby_state_packet_t lobbyPacket;

    // Build player list from current clients
    for (const client_info &client : this->_clients) {
        player_t player;
        player.client_id = client.client_id;
        player.is_ready = client.is_ready;
        lobbyPacket.players.push_back(player);
    }

    // Serialize and broadcast
    std::vector<uint8_t> buffer = this->_serialization.serialize_lobby_state_packet(lobbyPacket);
    this->broadcast(buffer);

    std::cout << "[SERVER] Broadcasting lobby state: " << lobbyPacket.players.size()
              << " players" << std::endl;
}

void rtype::engine::network::Server::checkAndStartGame() {
    // Need at least 1 client
    if (this->_clients.empty()) {
        return;
    }

    // Check if all clients are ready
    for (const client_info &client : this->_clients) {
        if (!client.is_ready) {
            std::cout << "[SERVER] Waiting for client " << client.client_id << " to be ready" << std::endl;
            return;  // Not all ready
        }
    }

    // All clients are ready - start the game!
    std::cout << "[SERVER] All clients ready! Starting game..." << std::endl;
    this->startGame();
}

void rtype::engine::network::Server::handlePauseState(const std::vector<uint8_t> &buffer, const std::string &clientIP, const uint16_t &clientPort) {
    // Only allow pause during active game
    if (this->_gameState != GameState::GAME_ACTIVE) {
        return;
    }

    std::optional<pause_state_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::pause_state_packet_t>(buffer);

    if (!packet) {
        std::cerr << "[SERVER] Failed to deserialize PAUSE_STATE packet" << std::endl;
        return;
    }

    bool isPaused = packet->is_paused != 0;

    std::cout << "[SERVER] Received PAUSE_STATE from " << clientIP << ":" << clientPort
              << " - " << (isPaused ? "PAUSED" : "UNPAUSED") << std::endl;

    // Update pause state in server's registry to pause the simulation
    auto& pauseStates = this->_registry.getComponents<rtype::engine::component::pause_state>();
    for (size_t i = 0; i < pauseStates.size(); ++i) {
        if (pauseStates[i].has_value()) {
            pauseStates[i].value().isPaused = isPaused;
            if (isPaused) {
                pauseStates[i].value().currentMenu = rtype::engine::component::MenuState::PAUSE_MAIN;
            } else {
                pauseStates[i].value().currentMenu = rtype::engine::component::MenuState::HIDDEN;
            }
            break;
        }
    }

    // Broadcast to all clients
    std::vector<uint8_t> broadcastBuffer = this->_serialization.serialize<rtype::engine::network::pause_state_packet_t>(*packet);
    this->broadcast(broadcastBuffer);

    std::cout << "[SERVER] Broadcasted PAUSE_STATE to all clients" << std::endl;
}

void rtype::engine::network::Server::startGame() {
    // Transition state
    this->_gameState = GameState::GAME_ACTIVE;

    std::cout << "[SERVER] Game state: LOBBY -> GAME_ACTIVE" << std::endl;

    // Assign controllable entities to all clients
    std::vector<uint64_t> clientsToKick;
    for (const client_info &client : this->_clients) {
        bool entityAssigned = this->assignControllableEntity(client.client_id);

        if (!entityAssigned) {
            // No more entities available - mark for kick
            std::cerr << "[SERVER] Failed to assign entity to client " << client.client_id << std::endl;
            clientsToKick.push_back(client.client_id);
        } else {
            // Send entity control notification
            this->sendClientEntityControlled(client);
        }
    }

    // Kick clients that couldn't get entities
    for (const uint64_t &clientID : clientsToKick) {
        this->handleKick(clientID, rtype::engine::network::Reason::NO_MORE_ENTITY_CONTROLLABLE);
    }

    // Broadcast START_GAME to all remaining clients
    start_game_packet_t startPacket;
    std::vector<uint8_t> buffer = this->_serialization.serialize<rtype::engine::network::start_game_packet_t>(startPacket);
    this->broadcast(buffer);

    std::cout << "[SERVER] START_GAME broadcast sent" << std::endl;

    // Send initial world state
    this->sendWorldUpdate(false);

    std::cout << "[SERVER] Game started with " << this->_clients.size() << " players" << std::endl;
}
