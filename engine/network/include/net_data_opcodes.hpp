/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_data_opcodes
*/

#ifndef NET_DATA_OPCODES_HPP_
#define NET_DATA_OPCODES_HPP_

#include <cstdint>

namespace rtype::engine::network {
    /**
     * @brief Op codes enum
     * 
     */
    enum OpCode : uint8_t {
        // Base Instructions (0x00 -> 0x0F)
        PING = 0x00,
        CONNECT = 0x01,
        ACCEPT = 0x02,
        DENY = 0x03,
        DISCONNECT = 0x04,
        KICK = 0x05,

        // Lobby Instructions (0x10 -> 0x1F)
        JOIN_LOBBY = 0x10,
        ACCEPT_LOBBY = 0x11,
        DENY_LOBBY = 0x12,
        LOBBY_STATE = 0x13,
        READY = 0x14,
        START_GAME = 0x15,

        // ECS Management (0x20 -> 0x2F)
        ENTITY_DESTROY = 0x20,

        // Game Sync (0x30 -> 0x3F)
        INPUT = 0x30,
        WORLD_UPDATE = 0x31,
        ENTITY_UPDATE = 0x32,

        // Game Control (0x40 -> 0x4F)
        DEATH = 0x40,
        WIN = 0x41,
        LOSE = 0x42,
        PAUSE_STATE = 0x43,

        // Extras (0xF0 -> 0xFF)
        INVALID = 0xF0
    };
}


#endif /* !NET_DATA_OPCODES_HPP_ */
