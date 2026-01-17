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
#include <asio/buffer.hpp>
#include "Registry.hpp"
#include "sim_position.hpp"
#include "sim_proposed_position.hpp"
#include "sim_velocity.hpp"
#include "graph_drawable.hpp"
#include <unordered_map>
#include <optional>
#include "Utils.hpp"
#include "logic_controllable.hpp"
#include "utl_script.hpp"
#include "sim_rectangular_hitbox.hpp"
#include "sim_layer.hpp"
#include "sim_mask.hpp"
#include "sim_collision.hpp"
#include "logic_elapsed_time.hpp"
#include "graph_transform.hpp"
#include "graph_sprite.hpp"
#include "graph_animation.hpp"
#include "utl_name.hpp"
#include "utl_group.hpp"
#include "utl_score_int.hpp"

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
             * @brief Utility function to append a new element to a bytes buffer
             * 
             * @tparam T Type of the new element
             * @param buffer Bytes buffer
             * @param value The new element
             */
            template <typename T>
            void net_buffer_append(std::vector<uint8_t> &buffer, const T &value) const {
                (void)value; // Used in sizeof(T)
                asio::const_buffer source_buf(&value, sizeof(T));
                const uint8_t* data = static_cast<const uint8_t*>(source_buf.data());
                size_t size = source_buf.size();
                buffer.insert(buffer.end(), data, data + size);
            }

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

                asio::const_buffer source_buf(&buffer[i], sizeof(T));
                asio::mutable_buffer dest_buf(&value, sizeof(T));
                asio::buffer_copy(dest_buf, source_buf);

                i += sizeof(T);
                return value;
            }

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

                asio::const_buffer source_buf(&packet, packet_size);
                asio::mutable_buffer dest_buf(buffer.data(), packet_size);
                asio::buffer_copy(dest_buf, source_buf);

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

                asio::const_buffer source_buf(buffer.data(), packet_size);
                asio::mutable_buffer dest_buf(&packet, packet_size);
                asio::buffer_copy(dest_buf, source_buf);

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
             * @brief Serialize a specific component
             * 
             * @tparam Args Type of a component's attribute
             * @param component_id ID of the component
             * @param data Component's attributes
             * @return std::vector<uint8_t> Buffer
             */
            template <typename... Args>
            std::vector<uint8_t> serialize_component(uint8_t component_id, Args... data) const {
                std::vector<uint8_t> buffer;
                size_t data_size = (sizeof(Args) + ... + 0);

                buffer.reserve(1 /* component_id */ + data_size);
                buffer.push_back(component_id);
                (net_buffer_append(buffer, data), ...);
                return buffer;
            }

            /**
             * @brief Serialize an entity and its datas
             * 
             * @param entity_id ID of the entity
             * @param data A list of bytes of the entity's components and their attributes
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_entity(uint64_t entity_id, const std::vector<uint8_t> &data) const;

            /**
             * @brief Serialize world update packet
             * 
             * @param data List of bytes corresponding to all the entities of the world
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_world_update_packet(const std::vector<uint8_t> &data) const;

            /**
             * @brief World update packet deserialization function
             * 
             * @param registry Game engine registry object
             * @param buffer Bytes buffer received
             */
            void deserialize_world_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const;

            /**
             * @brief Serialize entity update packet
             * 
             * @param entity_id ID of the entity
             * @param data Entity's components and datas
             * @return std::vector<uint8_t> Buffer
             */
            std::vector<uint8_t> serialize_entity_update_packet(const std::vector<uint8_t> &data) const;

            /**
             * @brief Deserialize entity update buffer
             * 
             * @param registry Game engine registry object
             * @param buffer Bytes buffer received
             */
            void deserialize_entity_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const;

        private:
            /**
             * @brief Iterate on the data_size next buffer bytes to extract all the entity's components and update them
             * 
             * @param entity_id ID of the entty to be updated
             * @param data_size Number of bytes to explore
             * @param registry Game engine registry object
             * @param buffer Bytes buffer
             * @param i Index iterator
             * @return true Everything went well
             * @return false Something went wrong
             */
            bool update_entity_components(
                const size_t &entity_id,
                const uint16_t &data_size,
                Registry &registry,
                const std::vector<uint8_t> &buffer,
                size_t &i
            ) const;

            /**
             * @brief Call an entity's component update function from the given ID
             * 
             * @param entity_id ID of the entity to be updated
             * @param component_id ID of the component to be updated
             * @param registry Game engine registry object
             * @param buffer Bytes buffer
             * @param i Index iterator
             * @return true Everything went well
             * @return false Something went wrong
             */
            bool update_component(
                const size_t &entity_id,
                const rtype::engine::network::Component &component_id,
                Registry &registry,
                const std::vector<uint8_t> &buffer,
                size_t &i
            ) const;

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
