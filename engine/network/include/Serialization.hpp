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
#include "graph_drawable.hpp"
#include <unordered_map>
#include <optional>
#include "Utils.hpp"
#include "logic_controllable.hpp"

namespace rtype::engine::network {
    class Serialization {
        public:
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
             * @brief Serialization method
             * 
             * @tparam T Type of the packet to serialize
             * @param packet Packet to serialize
             * @return std::vector<uint8_t> Serialized buffer
             */
            template <typename T>
            std::vector<uint8_t> serialize(const T &packet) const {
                size_t packet_size = sizeof(packet);
                std::vector<uint8_t> buffer(packet_size);

                std::memcpy(buffer.data(), &packet, packet_size);
                return buffer;
            }

            /**
             * @brief Deserialization method
             * 
             * @tparam T Type of the packet to get
             * @param buffer Serialized buffer
             * @return std::optional<T> Deserialized packet
             */
            template <typename T>
            std::optional<T> deserialize(const std::vector<uint8_t> &buffer) const {
                size_t packet_size = sizeof(T);

                if (buffer.size() < packet_size) {
                    std::cerr << "incomplete packet" << std::endl;
                    return std::nullopt;
                }

                T packet;

                std::memcpy(&packet, buffer.data(), packet_size);
                return packet;
            }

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
             * @return std::optional<lobby_state_packet_t> Packet recreated
             */
            std::optional<lobby_state_packet_t> deserialize_lobby_state_buffer(const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize entity update packet
             * 
             * @tparam Args Entity's component data type
             * @param entity_id ID of the entity
             * @param component_id ID of the component
             * @param data Entity's component data
             * @return std::vector<uint8_t> Serialized buffer
             */
            template <typename... Args>
            std::vector<uint8_t> serialize_entity_update_packet(uint64_t entity_id, uint8_t component_id, Args... data) const {
                std::vector<uint8_t> buffer;
                size_t data_size = (sizeof(Args) + ... + 0);

                buffer.reserve(12 /* opcode + entity_id + component_id + data_size */ + data_size);
                buffer.push_back(rtype::engine::network::OpCode::ENTITY_UPDATE);
                net_buffer_append(buffer, entity_id);
                buffer.push_back(component_id);
                net_buffer_append(buffer, static_cast<uint16_t>(data_size));
                (net_buffer_append(buffer, data), ...);
                return buffer;
            };

            /**
             * @brief Entity update packet deserialization function
             * 
             * @param registry Game engine registry object
             * @param buffer Bytes buffer received
             */
            void deserialize_entity_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize an entity's specific component
             * 
             * @tparam Args Type of a component's attribute
             * @param component_id ID of the component
             * @param data Component's attributes
             * @return std::vector<uint8_t> Buffer
             */
            template <typename... Args>
            std::vector<uint8_t> serialize_entity_component(uint8_t component_id, Args... data) const {
                std::vector<uint8_t> buffer;
                size_t data_size = (sizeof(Args) + ... + 0);

                buffer.reserve(1 /* component_id */ + data_size);
                buffer.push_back(component_id);
                (net_buffer_append(buffer, data), ...);
                return buffer;
            };

            /**
             * @brief Serialize entity update data
             * 
             * @param entity_id ID of the entity
             * @param data A list of bytes of the entity's components and their attributes
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_entity_update_data(uint64_t entity_id, const std::vector<uint8_t> &data);

            /**
             * @brief Serialize world update packet
             * 
             * @param data List of bytes corresponding to all the entities of the world
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_world_update_packet(const std::vector<uint8_t> &data);

            /**
             * @brief World update packet deserialization function
             * 
             * @param registry Game engine registry object
             * @param buffer Bytes buffer received
             */
            void deserialize_world_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const;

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

                for (size_t i = 0; i < sizeof(T); i++) {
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
            std::optional<T> net_buffer_read(const std::vector<uint8_t> &buffer, size_t &i) const {
                T value;
                size_t buffer_size = buffer.size();

                if (i + sizeof(T) > buffer_size) {
                    i = buffer_size;
                    std::cerr << "reading is out of buffer's range" << std::endl;
                    return std::nullopt;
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
