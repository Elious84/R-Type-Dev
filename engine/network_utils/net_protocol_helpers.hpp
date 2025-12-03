/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ProtocolHelpers - Network protocol helper functions (shared utility)
*/

#ifndef NET_PROTOCOL_HELPERS_HPP_
#define NET_PROTOCOL_HELPERS_HPP_

#include "net_packet_types.hpp"
#include <vector>
#include <string>
#include <cstdint>

namespace rtype {
    namespace engine {
        namespace network_utils {
            // ===== Base Instructions (0x00 -> 0x0F) =====

            /**
             * @brief Create ping packet
             */
            inline std::vector<uint8_t> create_ping() {
                return {static_cast<uint8_t>(packet_type::PING)};
            }

            /**
             * @brief Create connect packet (0x01)
             */
            inline std::vector<uint8_t> create_connect() {
                return {static_cast<uint8_t>(packet_type::CONNECT)};
            }

            /**
             * @brief Create accept packet (0x02)
             * @param client_id Client ID (1-4)
             */
            inline std::vector<uint8_t> create_accept(uint8_t client_id) {
                return {static_cast<uint8_t>(packet_type::ACCEPT), client_id};
            }

            /**
             * @brief Create deny packet (0x03)
             * @param reason Reason code (1 = Full, etc.)
             */
            inline std::vector<uint8_t> create_deny(uint8_t reason) {
                return {static_cast<uint8_t>(packet_type::DENY), reason};
            }

            /**
             * @brief Create disconnect packet (0x04)
             * @param client_id Optional client ID
             */
            inline std::vector<uint8_t> create_disconnect(uint8_t client_id = 0) {
                if (client_id == 0) {
                    return {static_cast<uint8_t>(packet_type::DISCONNECT)};
                }
                return {static_cast<uint8_t>(packet_type::DISCONNECT), client_id};
            }

            /**
             * @brief Create kick packet (0x05)
             * @param client_id Client to kick
             * @param reason Reason code
             */
            inline std::vector<uint8_t> create_kick(uint8_t client_id, uint8_t reason) {
                return {static_cast<uint8_t>(packet_type::KICK), client_id, reason};
            }

            // ===== Lobby Instructions (0x10 -> 0x1F) =====

            /**
             * @brief Create join lobby packet (0x10)
             */
            inline std::vector<uint8_t> create_join_lobby() {
                return {static_cast<uint8_t>(packet_type::JOIN_LOBBY)};
            }

            /**
             * @brief Create accept lobby packet (0x11)
             */
            inline std::vector<uint8_t> create_accept_lobby() {
                return {static_cast<uint8_t>(packet_type::ACCEPT_LOBBY)};
            }

            /**
             * @brief Create deny lobby packet (0x12)
             * @param reason Reason code
             */
            inline std::vector<uint8_t> create_deny_lobby(uint8_t reason) {
                return {static_cast<uint8_t>(packet_type::DENY_LOBBY), reason};
            }

            /**
             * @brief Create ready packet (0x14)
             */
            inline std::vector<uint8_t> create_ready() {
                return {static_cast<uint8_t>(packet_type::READY)};
            }

            /**
             * @brief Create start game packet (0x15)
             */
            inline std::vector<uint8_t> create_start_game() {
                return {static_cast<uint8_t>(packet_type::START_GAME)};
            }

            // ===== ECS Management (0x20 -> 0x2F) =====

            /**
             * @brief Create entity create packet (0x20)
             * @param entity_id Entity ID (uInt64)
             * @param component_data Component data
             */
            inline std::vector<uint8_t> create_entity_create(uint64_t entity_id, const std::vector<uint8_t>& component_data) {
                std::vector<uint8_t> packet;
                packet.push_back(static_cast<uint8_t>(packet_type::ENTITY_CREATE));
                // Add entity_id (8 bytes)
                for (int i = 0; i < 8; i++) {
                    packet.push_back(static_cast<uint8_t>((entity_id >> (i * 8)) & 0xFF));
                }
                // Add component data
                packet.insert(packet.end(), component_data.begin(), component_data.end());
                return packet;
            }

            /**
             * @brief Create entity destroy packet (0x21)
             * @param entity_id Entity ID
             */
            inline std::vector<uint8_t> create_entity_destroy(uint64_t entity_id) {
                std::vector<uint8_t> packet;
                packet.push_back(static_cast<uint8_t>(packet_type::ENTITY_DESTROY));
                for (int i = 0; i < 8; i++) {
                    packet.push_back(static_cast<uint8_t>((entity_id >> (i * 8)) & 0xFF));
                }
                return packet;
            }

            // ===== Game Sync (0x30 -> 0x3F) =====

            /**
             * @brief Create input packet (0x30)
             * @param movement_mask Movement mask
             */
            inline std::vector<uint8_t> create_input(uint8_t movement_mask) {
                return {static_cast<uint8_t>(packet_type::INPUT), movement_mask};
            }

            /**
             * @brief Create entity update packet (0x31)
             * @param entity_id Entity ID
             * @param component_data Component update data
             */
            inline std::vector<uint8_t> create_entity_update(uint64_t entity_id, const std::vector<uint8_t>& component_data) {
                std::vector<uint8_t> packet;
                packet.push_back(static_cast<uint8_t>(packet_type::ENTITY_UPDATE));
                for (int i = 0; i < 8; i++) {
                    packet.push_back(static_cast<uint8_t>((entity_id >> (i * 8)) & 0xFF));
                }
                packet.insert(packet.end(), component_data.begin(), component_data.end());
                return packet;
            }

            // ===== Game Control (0x40 -> 0x4F) =====

            /**
             * @brief Create death packet (0x40)
             * @param client_id Optional client ID
             */
            inline std::vector<uint8_t> create_death(uint8_t client_id = 0) {
                if (client_id == 0) {
                    return {static_cast<uint8_t>(packet_type::DEATH)};
                }
                return {static_cast<uint8_t>(packet_type::DEATH), client_id};
            }

            /**
             * @brief Create win packet (0x41)
             */
            inline std::vector<uint8_t> create_win() {
                return {static_cast<uint8_t>(packet_type::WIN)};
            }

            /**
             * @brief Create lose packet (0x42)
             */
            inline std::vector<uint8_t> create_lose() {
                return {static_cast<uint8_t>(packet_type::LOSE)};
            }

            /**
             * @brief Get packet type from raw data
             */
            inline packet_type get_packet_type(const std::vector<uint8_t>& data) {
                if (data.empty()) {
                    return packet_type::INVALID;
                }
                return static_cast<packet_type>(data[0]);
            }

        } // namespace network_utils
    } // namespace engine
} // namespace rtype

#endif /* !NET_PROTOCOL_HELPERS_HPP_ */
