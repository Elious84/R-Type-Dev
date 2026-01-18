/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_data_packets
*/

#ifndef NET_DATA_PACKETS_HPP_
#define NET_DATA_PACKETS_HPP_

#include "net_data_opcodes.hpp"
#include "net_data_reasons.hpp"
#include "net_data_components.hpp"
#include "net_data_inputs.hpp"
#include <vector>

#pragma pack(push, 1)

namespace rtype::engine::network {
    /**
     * @brief Ping packet
     * 
     */
    struct ping_packet_t {
        uint8_t opcode = PING;
    };

    /**
     * @brief Connect packet
     * 
     */
    struct connect_packet_t {
        uint8_t opcode = CONNECT;
    };

    /**
     * @brief Accept packet
     * 
     */
    struct accept_packet_t {
        uint8_t opcode = ACCEPT;
        uint8_t client_id = 0;
    };

    /**
     * @brief Deny packet
     * 
     */
    struct deny_packet_t {
        uint8_t opcode = DENY;
        Reason reason = rtype::engine::network::Reason::UNSPECIFIED;
    };

    /**
     * @brief Disconnect packet
     * 
     */
    struct disconnect_packet_t {
        uint8_t opcode = DISCONNECT;
        uint8_t client_id = 0;
    };

    /**
     * @brief Kick packet
     * 
     */
    struct kick_packet_t {
        uint8_t opcode = KICK;
        uint8_t client_id = 0;
        Reason reason = rtype::engine::network::Reason::UNSPECIFIED;
    };

    /**
     * @brief Join lobby packet
     * 
     */
    struct join_lobby_packet_t {
        uint8_t opcode = JOIN_LOBBY;
    };

    /**
     * @brief Accept lobby packet
     * 
     */
    struct accept_lobby_packet_t {
        uint8_t opcode = ACCEPT_LOBBY;
        uint8_t client_id = 0;
    };

    /**
     * @brief Deny lobby packet
     * 
     */
    struct deny_lobby_packet_t {
        uint8_t opcode = DENY_LOBBY;
        Reason reason = rtype::engine::network::Reason::UNSPECIFIED;
    };

    /**
     * @brief Player data
     * 
     */
    struct player_t {
        uint8_t client_id = 0;
        uint8_t is_ready = false;
    };

    /**
     * @brief Lobby state packet
     * 
     */
    struct lobby_state_packet_t {
        uint8_t opcode = LOBBY_STATE;
        std::vector<player_t> players;
    };

    /**
     * @brief Ready packet
     * 
     */
    struct ready_packet_t {
        uint8_t opcode = READY;
    };

    /**
     * @brief Start game packet
     * 
     */
    struct start_game_packet_t {
        uint8_t opcode = START_GAME;
    };

    /**
     * @brief Entity destroy packet
     * 
     */
    struct entity_destroy_packet_t {
        uint8_t opcode = ENTITY_DESTROY;
        uint64_t entity_id = 0;
    };

    /**
     * @brief Input packet
     * 
     */
    struct input_packet_t {
        uint8_t opcode = INPUT;
        size_t input_id = 0;
        uint16_t input = 0;
    };

    /**
     * @brief Component
     * 
     */
    struct component_t {
        rtype::engine::network::Component component_id = rtype::engine::network::Component::NULL_COMPONENT;
        std::vector<uint8_t> data;
    };

    /**
     * @brief Entity
     * 
     */
    struct entity_t {
        uint64_t entity_id = 0;
        uint16_t data_size = 0;
        std::vector<component_t> components;
    };

    /**
     * @brief World update packet
     * 
     */
    struct world_update_packet_t {
        uint8_t opcode = WORLD_UPDATE;
        std::vector<entity_t> entities;
    };

    /**
     * @brief Entity update packet
     * 
     */
    struct entity_update_packet_t {
        uint8_t opcode = ENTITY_UPDATE;
        entity_t entity;
    };

    /**
     * @brief Death packet
     * 
     */
    struct death_packet_t {
        uint8_t opcode = DEATH;
        uint8_t client_id = 0;
    };

    /**
     * @brief Win packet
     * 
     */
    struct win_packet_t {
        uint8_t opcode = WIN;
    };

    /**
     * @brief Lose packet
     *
     */
    struct lose_packet_t {
        uint8_t opcode = LOSE;
    };

    /**
     * @brief Pause state packet - used to sync pause state across all clients
     *
     */
    struct pause_state_packet_t {
        uint8_t opcode = PAUSE_STATE;
        uint8_t is_paused = 0;
    };
}

#pragma pack(pop)

#endif /* !NET_DATA_PACKETS_HPP_ */
