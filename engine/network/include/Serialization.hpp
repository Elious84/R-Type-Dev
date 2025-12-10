/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Serialization
*/

#ifndef SERIALIZATION_HPP_
#define SERIALIZATION_HPP_

#include <vector>
#include <cstdint>
#include "net_data_packets.hpp"
#include "Exceptions.hpp"
#include <cstring>
#include "Registry.hpp"
#include "sim_position.hpp"
#include <unordered_map>

namespace rtype::engine::network {
    class Serialization {
        public:
            class SerializationException : public Exception {
                public:
                    /**
                     * @brief Construct a new Serialization Exception object
                     *
                     * @param exception The description of the exception
                     */
                    SerializationException(const std::string &exception) noexcept;

                    /**
                     * @brief Destroy the Serialization Exception object
                     *
                     */
                    ~SerializationException() noexcept = default;
            };

            class DeserializationException : public Exception {
                public:
                    /**
                     * @brief Construct a new Deserialization Exception object
                     *
                     * @param exception The description of the exception
                     */
                    DeserializationException(const std::string &exception) noexcept;

                    /**
                     * @brief Destroy the Deserialization Exception object
                     *
                     */
                    ~DeserializationException() noexcept = default;
            };

            /**
             * @brief Construct a new Serialization object
             * 
             */
            Serialization() = default;

            /**
             * @brief Destroy the Serialization object
             * 
             */
            ~Serialization() = default;

            /**
             * @brief Get the opcode from a bytes buffer
             * 
             * @param buffer Bytes buffer
             * @return rtype::engine::network::OpCode OpCode found
             */
            rtype::engine::network::OpCode get_opcode(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize ping packet
             * 
             * @param packet Ping packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_ping_packet(const ping_packet_t &packet) const;

            /**
             * @brief Deserialize ping packet
             * 
             * @param buffer Buffer
             * @return ping_packet_t Ping packet
             */
            ping_packet_t deserialize_ping_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize connect packet
             * 
             * @param packet Connect packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_connect_packet(const connect_packet_t &packet) const;

            /**
             * @brief Deserialize connect packet
             * 
             * @param buffer Buffer
             * @return connect_packet_t Connect packet
             */
            connect_packet_t deserialize_connect_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize accept packet
             * 
             * @param packet Accept packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_accept_packet(const accept_packet_t &packet) const;

            /**
             * @brief Deserialize accept packet
             * 
             * @param buffer Buffer
             * @return accept_packet_t Accept packet
             */
            accept_packet_t deserialize_accept_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize deny packet
             * 
             * @param packet Deny packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_deny_packet(const deny_packet_t &packet) const;

            /**
             * @brief Deserialize deny packet
             * 
             * @param buffer Buffer
             * @return deny_packet_t Deny packet
             */
            deny_packet_t deserialize_deny_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize disconnect packet
             * 
             * @param packet Disconnect packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_disconnect_packet(const disconnect_packet_t &packet) const;

            /**
             * @brief Deserialize disconnect packet
             * 
             * @param buffer Buffer
             * @return disconnect_packet_t Disconnect packet
             */
            disconnect_packet_t deserialize_disconnect_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize kick packet
             * 
             * @param packet Kick packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_kick_packet(const kick_packet_t &packet) const;

            /**
             * @brief Deserialize kick packet
             * 
             * @param buffer Buffer
             * @return kick_packet_t Kick packet
             */
            kick_packet_t deserialize_kick_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize join lobby packet
             * 
             * @param packet Join lobby packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_join_lobby_packet(const join_lobby_packet_t &packet) const;

            /**
             * @brief Deserialize join lobby packet
             * 
             * @param buffer Buffer
             * @return join_lobby_packet_t Join lobby packet
             */
            join_lobby_packet_t deserialize_join_lobby_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize accept lobby packet
             * 
             * @param packet Accept lobby packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_accept_lobby_packet(const accept_lobby_packet_t &packet) const;

            /**
             * @brief Deserialize accept lobby packet
             * 
             * @param buffer Buffer
             * @return accept_lobby_packet_t Accept lobby packet
             */
            accept_lobby_packet_t deserialize_accept_lobby_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize deny lobby packet
             * 
             * @param packet Deny lobby packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_deny_lobby_packet(const deny_lobby_packet_t &packet) const;

            /**
             * @brief Deserialize deny lobby packet
             * 
             * @param buffer Buffer
             * @return deny_lobby_packet_t Deny lobby packet
             */
            deny_lobby_packet_t deserialize_deny_lobby_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Lobby state packet serialization function
             * 
             * @param packet Packet sent
             * @return std::vector<uint8_t> Buffer of bytes
             */
            std::vector<uint8_t> serialize_lobby_state_packet(const lobby_state_packet_t &packet) const;

            /**
             * @brief Lobby state packet deserialization function
             * 
             * @param buffer Buffer received
             * @return lobby_state_packet_t Packet recreated
             */
            lobby_state_packet_t deserialize_lobby_state_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize ready packet
             * 
             * @param packet Ready packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_ready_packet(const ready_packet_t &packet) const;

            /**
             * @brief Deserialize ready packet
             * 
             * @param buffer Buffer
             * @return ready_packet_t Ready packet
             */
            ready_packet_t deserialize_ready_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize start game packet
             * 
             * @param packet Start game packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_start_game_packet(const start_game_packet_t &packet) const;

            /**
             * @brief Deserialize start game packet
             * 
             * @param buffer Buffer
             * @return start_game_packet_t Start game packet
             */
            start_game_packet_t deserialize_start_game_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize entity create packet
             * 
             * @param packet Entity create packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_entity_create_packet(const entity_create_packet_t &packet) const;

            /**
             * @brief Deserialize entity create packet
             * 
             * @param buffer Buffer
             * @return entity_create_packet_t Entity create packet
             */
            entity_create_packet_t deserialize_entity_create_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Entity update serialization without using packet structure
             * 
             * @tparam Args Component's types data fields
             * @param entity_id ID of the entity
             * @param component_id ID of the component
             * @param data Component's data fields
             * @return std::vector<uint8_t> Bytes buffer ready to be sent
             */
            template <typename... Args>
            std::vector<uint8_t> serialize_entity_update_packet(uint64_t entity_id, uint8_t component_id, Args... data) const {
                std::vector<uint8_t> buffer;
                uint8_t data_size = (sizeof(Args) + ...);

                buffer.reserve(11 /* opcode + entity_id + component_id + data_size */ + data_size);

                buffer.push_back(rtype::engine::network::OpCode::ENTITY_UPDATE);
                net_buffer_append(buffer, entity_id);
                buffer.push_back(component_id);
                buffer.push_back(data_size);

                (net_buffer_append(buffer, data), ...);

                return buffer;
            };

            /**
             * @brief Entity update serialization using packet structure
             * 
             * @param packet Packet to send
             * @return std::vector<uint8_t> Bytes buffer ready to be sent
             */
            std::vector<uint8_t> serialize_entity_update_packet(const entity_update_packet_t &packet) const;

            /**
             * @brief Entity update packet deserialization function
             * 
             * @param registry Game engine registry object
             * @param buffer Bytes buffer received
             */
            void deserialize_entity_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize entity destroy packet
             * 
             * @param packet Entity destroy packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_entity_destroy_packet(const entity_destroy_packet_t &packet) const;

            /**
             * @brief Deserialize entity destroy packet
             * 
             * @param buffer Buffer
             * @return entity_destroy_packet_t Entity destroy packet
             */
            entity_destroy_packet_t deserialize_entity_destroy_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize input packet
             * 
             * @param packet Input packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_input_packet(const input_packet_t &packet) const;

            /**
             * @brief Deserialize input packet
             * 
             * @param buffer Buffer
             * @return input_packet_t Input packet
             */
            input_packet_t deserialize_input_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize death packet
             * 
             * @param packet Death packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_death_packet(const death_packet_t &packet) const;

            /**
             * @brief Deserialize death packet
             * 
             * @param buffer Buffer
             * @return death_packet_t Death packet
             */
            death_packet_t deserialize_death_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize win packet
             * 
             * @param packet Win packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_win_packet(const win_packet_t &packet) const;

            /**
             * @brief Deserialize win packet
             * 
             * @param buffer Buffer
             * @return win_packet_t Win packet
             */
            win_packet_t deserialize_win_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize lose packet
             * 
             * @param packet Lose packet
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_lose_packet(const lose_packet_t &packet) const;

            /**
             * @brief Deserialize lose packet
             * 
             * @param buffer Buffer
             * @return lose_packet_t Lose packet
             */
            lose_packet_t deserialize_lose_buffer(const std::vector<uint8_t> &buffer) const;

            // template <typename T>
            // void net_buffer_append(std::vector<uint8_t> &buffer, const T &value) {
            //     const uint8_t *ptr = reinterpret_cast<const uint8_t *>(&value);

            //     buffer.insert(buffer.end(), ptr, ptr + sizeof(T));
            // }

            /**
             * @brief Utility function to append a new element to a bytes buffer
             * 
             * @tparam T Type of the new element
             * @param buffer Bytes buffer
             * @param value The new element
             */
            template <typename T>
            void net_buffer_append(std::vector<uint8_t> &buffer, const T &value) const {
                uint8_t bytes[sizeof(T)];

                std::memcpy(bytes, &value, sizeof(T));

                for (int i = sizeof(T) - 1; i >= 0; i--) {
                    buffer.push_back(bytes[i]);
                }
            };

            /**
             * @brief Utility function to read a new type from a bytes buffer
             * 
             * @tparam T Type of the element to read
             * @param buffer Bytes buffer
             * @param i Index
             * @return T Element read
             */
            template <typename T>
            T net_buffer_read(const std::vector<uint8_t> &buffer, size_t &i) const {
                T value;

                if (i + sizeof(T) > buffer.size()) {
                    throw IndexException("reading is out of buffer's range");
                }

                std::memcpy(&value, &buffer[i], sizeof(T));
                i += sizeof(T);
                return value;
            }

        private:
            static const std::unordered_map<
                rtype::engine::network::Component,
                std::function<void (
                    const Serialization &,
                    Registry &,
                    const std::vector<uint8_t> &,
                    const size_t &,
                    size_t &
                )>
            > _updateFunctionsMap;
    };
}

#endif /* !SERIALIZATION_HPP_ */
