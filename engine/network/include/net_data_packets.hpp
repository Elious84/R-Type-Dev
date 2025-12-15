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
    typedef struct ping_packet_s {
        uint8_t opcode = PING;
    } ping_packet_t;

    /**
     * @brief Connect packet
     * 
     */
    typedef struct connect_packet_s {
        uint8_t opcode = CONNECT;
    } connect_packet_t;

    /**
     * @brief Accept packet
     * 
     */
    typedef struct accept_packet_s {
        uint8_t opcode = ACCEPT;
        uint8_t client_id = 0;
    } accept_packet_t;

    /**
     * @brief Deny packet
     * 
     */
    typedef struct deny_packet_s {
        uint8_t opcode = DENY;
        Reason reason = rtype::engine::network::Reason::UNSPECIFIED;
    } deny_packet_t;

    /**
     * @brief Disconnect packet
     * 
     */
    typedef struct disconnect_packet_s {
        uint8_t opcode = DISCONNECT;
        uint8_t client_id = 0;
    } disconnect_packet_t;

    /**
     * @brief Kick packet
     * 
     */
    typedef struct kick_packet_s {
        uint8_t opcode = KICK;
        uint8_t client_id = 0;
        Reason reason = rtype::engine::network::Reason::UNSPECIFIED;
    } kick_packet_t;

    /**
     * @brief Join lobby packet
     * 
     */
    typedef struct join_lobby_packet_s {
        uint8_t opcode = JOIN_LOBBY;
    } join_lobby_packet_t;

    /**
     * @brief Accept lobby packet
     * 
     */
    typedef struct accept_lobby_packet_s {
        uint8_t opcode = ACCEPT_LOBBY;
    } accept_lobby_packet_t;

    /**
     * @brief Deny lobby packet
     * 
     */
    typedef struct deny_lobby_packet_s {
        uint8_t opcode = DENY_LOBBY;
        Reason reason = rtype::engine::network::Reason::UNSPECIFIED;
    } deny_lobby_packet_t;

    /**
     * @brief Lobby state data
     * 
     */
    typedef struct lobby_state_data_s {
        uint8_t client_id = 0;
        uint8_t is_ready = false;
    } lobby_state_data_t;

    /**
     * @brief Lobby state packet
     * 
     */
    typedef struct lobby_state_packet_s {
        uint8_t opcode = LOBBY_STATE;
        uint8_t data_size = 0;
        std::vector<lobby_state_data_t> data;
    } lobby_state_packet_t;

    /**
     * @brief Ready packet
     * 
     */
    typedef struct ready_packet_s {
        uint8_t opcode = READY;
    } ready_packet_t;

    /**
     * @brief Start game packet
     * 
     */
    typedef struct start_game_packet_s {
        uint8_t opcode = START_GAME;
    } start_game_packet_t;

    /**
     * @brief Entity destroy packet
     * 
     */
    typedef struct entity_destroy_packet_s {
        uint8_t opcode = ENTITY_DESTROY;
        uint64_t entity_id = 0;
    } entity_destroy_packet_t;

    /**
     * @brief Input packet
     * 
     */
    typedef struct input_packet_s {
        uint8_t opcode = INPUT;
        uint16_t input = 0;
    } input_packet_t;

    /**
     * @brief Entity update data
     * 
     */
    typedef struct entity_update_data_s {
        uint64_t entity_id = 0;
        uint16_t entity_data_size = 0;
        std::vector<uint8_t> data; /* component_1's ID + component_1's data +
                                      component_2's ID + component_2's data +
                                      ... +
                                      component_n's ID + component_n's data */
    } entity_update_data_t;

    /**
     * @brief World update packet
     * 
     */
    typedef struct world_update_packet_s {
        uint8_t opcode = WORLD_UPDATE;
        uint16_t data_size = 0;
        std::vector<entity_update_data_t> data;
    } world_update_packet_t;

    /**
     * @brief Entity update packet
     * 
     */
    typedef struct entity_update_packet_s {
        uint8_t opcode = ENTITY_UPDATE;
        uint64_t entity_id = 0;
        rtype::engine::network::Component component_id = rtype::engine::network::Component::NULL_COMPONENT;
        uint16_t data_size = 0;
        std::vector<entity_update_data_t> data;
    } entity_update_packet_t;

    /**
     * @brief Death packet
     * 
     */
    typedef struct death_packet_s {
        uint8_t opcode = DEATH;
        uint8_t client_id = 0;
    } death_packet_t;

    /**
     * @brief Win packet
     * 
     */
    typedef struct win_packet_s {
        uint8_t opcode = WIN;
    } win_packet_t;

    /**
     * @brief Lose packet
     * 
     */
    typedef struct lose_packet_s {
        uint8_t opcode = LOSE;
    } lose_packet_t;
}

#pragma pack(pop)

#endif /* !NET_DATA_PACKETS_HPP_ */
