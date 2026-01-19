/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Handle_commands_client
*/

#include "Client.hpp"
#include "net_data_reasons.hpp"
#include "ui_pause_menu.hpp"
#include <iostream>

void rtype::engine::network::Client::handleAccept(const std::vector<uint8_t> &buffer) {
    std::optional<accept_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::accept_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_id = packet->client_id;
    this->_isConnected = true;

    std::cout << "ACCEPT: Connected to server with ID: " << static_cast<int>(this->_id) << std::endl;

    // Automatically join lobby after successful connection
    std::cout << "CLIENT: Auto-joining lobby after connection..." << std::endl;
    this->joinLobby();
}

void rtype::engine::network::Client::handleDeny(const std::vector<uint8_t> &buffer) {
    std::optional<deny_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::deny_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_isConnected = false;
    this->_shouldClose = true;

    std::cout << "DENY: Connection denied by server. Reason: "
              << reasonsMap.at(packet->reason) << std::endl;
}

void rtype::engine::network::Client::handleDisconnect(const std::vector<uint8_t> &) {
    this->_isConnected = false;
    this->_shouldClose = true;

    std::cout << "DISCONNECT: Disconnected from server" << std::endl;
}

void rtype::engine::network::Client::handleKick(const std::vector<uint8_t> &buffer) {
    std::optional<kick_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::kick_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_isConnected = false;
    this->_shouldClose = true;

    std::cout << "KICK: Kicked from server. Reason: "
              << reasonsMap.at(packet->reason) << std::endl;
}

void rtype::engine::network::Client::handlePing(const std::vector<uint8_t> &) {
    std::cout << "[CLIENT] Received PING from server, responding..." << std::endl;

    // Respond to server with PING
    ping_packet_t pingPacket;
    std::vector<uint8_t> response = this->_serialization.serialize<rtype::engine::network::ping_packet_t>(pingPacket);
    this->_network.send(response, this->_serverIP, this->_serverPort);
}

void rtype::engine::network::Client::handleWorldUpdate(const std::vector<uint8_t> &buffer) {
    // std::cout << "[CLIENT] Received WORLD_UPDATE" << std::endl;

    this->_serialization.deserialize_world_update_buffer(this->_registry, buffer);
}

void rtype::engine::network::Client::handleEntityUpdate(const std::vector<uint8_t> &buffer) {
    std::cout << "[CLIENT] Received ENTITY_UPDATE" << std::endl;

    this->_serialization.deserialize_entity_update_buffer(this->_registry, buffer);
}

void rtype::engine::network::Client::handleAcceptLobby(const std::vector<uint8_t> &buffer) {
    std::optional<accept_lobby_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::accept_lobby_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_id = packet->client_id;
    this->_inLobby = true;
    this->_isReady = false;

    std::cout << "[CLIENT] ACCEPT_LOBBY: Successfully joined lobby (ID: " << static_cast<int>(this->_id) << ")" << std::endl;
}

void rtype::engine::network::Client::handleDenyLobby(const std::vector<uint8_t> &buffer) {
    std::optional<deny_lobby_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::deny_lobby_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_inLobby = false;
    this->_shouldClose = true;

    std::cout << "[CLIENT] DENY_LOBBY: Lobby join denied. Reason: "
              << reasonsMap.at(packet->reason) << std::endl;
}

void rtype::engine::network::Client::handleLobbyState(const std::vector<uint8_t> &buffer) {
    std::optional<lobby_state_packet_t> packet = this->_serialization.deserialize_lobby_state_buffer(buffer);

    if (!packet) {
        std::cerr << "[CLIENT] Failed to deserialize LOBBY_STATE packet" << std::endl;
        return;
    }

    // Update local lobby state
    this->_lobbyPlayers = packet->players;

    // Find our ready state
    for (const player_t &player : packet->players) {
        if (player.client_id == this->_id) {
            this->_isReady = player.is_ready;
            break;
        }
    }

    // Log lobby state
    std::cout << "[CLIENT] LOBBY_STATE: " << packet->players.size() << " players" << std::endl;
    for (const player_t &player : packet->players) {
        std::cout << "  - Player " << static_cast<int>(player.client_id)
                  << ": " << (player.is_ready ? "READY" : "NOT READY") << std::endl;
    }
}

void rtype::engine::network::Client::handleStartGame(const std::vector<uint8_t> &buffer) {
    std::optional<start_game_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::start_game_packet_t>(buffer);

    if (!packet) {
        return;
    }

    this->_inLobby = false;
    this->_isReady = false;
    this->_lobbyPlayers.clear();

    std::cout << "[CLIENT] START_GAME: Game is starting!" << std::endl;
}

void rtype::engine::network::Client::handleReconciliation(const std::vector<uint8_t> &buffer) {
    std::optional<input_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::input_packet_t>(buffer);

    if (!packet) {
        return;
    }

    // Update last input ID received from server
    this->_lastInputID = packet->input_id;

    // std::cout << "[CLIENT] Received reconciliation input ID: " << packet->input_id << std::endl;
}

void rtype::engine::network::Client::handleEntityDestroy(const std::vector<uint8_t> &buffer) {
    std::optional<entity_destroy_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::entity_destroy_packet_t>(buffer);

    if (!packet) {
        std::cerr << "[CLIENT] Failed to deserialize ENTITY_DESTROY packet" << std::endl;
        return;
    }

    // Kill the entity in the local registry
    this->_registry.killEntity(packet->entity_id);

    std::cout << "[CLIENT] Received ENTITY_DESTROY for entity " << packet->entity_id << std::endl;
}

void rtype::engine::network::Client::handlePauseState(const std::vector<uint8_t> &buffer) {
    std::optional<pause_state_packet_t> packet = this->_serialization.deserialize<rtype::engine::network::pause_state_packet_t>(buffer);

    if (!packet) {
        std::cerr << "[CLIENT] Failed to deserialize PAUSE_STATE packet" << std::endl;
        return;
    }

    bool isPaused = packet->is_paused != 0;

    // Update pause state in registry
    auto& pauseStates = this->_registry.getComponents<rtype::engine::component::pause_state>();
    for (size_t i = 0; i < pauseStates.size(); ++i) {
        if (pauseStates[i].has_value()) {
            bool oldPaused = pauseStates[i].value().isPaused;
            pauseStates[i].value().isPaused = isPaused;
            // Only mark as network change if state actually changed
            // This prevents the flag from blocking local unpauses after server echo
            if (oldPaused != isPaused) {
                pauseStates[i].value().pauseChangedFromNetwork = true;
            }
            if (isPaused) {
                pauseStates[i].value().currentMenu = rtype::engine::component::MenuState::PAUSE_MAIN;
            } else {
                pauseStates[i].value().currentMenu = rtype::engine::component::MenuState::HIDDEN;
            }
            break;
        }
    }

    std::cout << "[CLIENT] Received PAUSE_STATE: " << (isPaused ? "PAUSED" : "UNPAUSED") << std::endl;
}
