/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PacketTypes - Network packet type definitions (shared utility)
*/

#ifndef NET_PACKET_TYPES_HPP_
#define NET_PACKET_TYPES_HPP_

#include <cstdint>

namespace rtype {
    namespace engine {
        namespace network_utils {
            /**
             * @brief Packet types for client-server communication
             *
             * @details Shared between client and server systems.
             */
            enum class packet_type : uint8_t {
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
                ENTITY_CREATE = 0x20,
                ENTITY_DESTROY = 0x21,

                // Game Sync (0x30 -> 0x3F)
                INPUT = 0x30,
                ENTITY_UPDATE = 0x31,

                // Game Control (0x40 -> 0x4F)
                DEATH = 0x40,
                WIN = 0x41,
                LOSE = 0x42,

                INVALID = 0xFF
            };

        } // namespace network_utils
    } // namespace engine
} // namespace rtype

#endif /* !NET_PACKET_TYPES_HPP_ */
