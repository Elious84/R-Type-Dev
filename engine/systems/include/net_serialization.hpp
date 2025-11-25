/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PacketSerialization - Binary packet serialization/deserialization
*/

#ifndef NET_SERIALIZATION_HPP_
#define NET_SERIALIZATION_HPP_

#include <vector>
#include <cstdint>
#include <cstring>
#include <string>
#include "phx_position.hpp"
#include "phx_velocity.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Packet Serializer
             *
             * @details Utility class for binary serialization of network packets.
             * Provides methods to write various data types into a binary buffer.
             *
             * Usage:
             * @code
             * PacketSerializer serializer;
             * serializer.write_uint32(player_id);
             * serializer.write_float(position.x);
             * serializer.write_float(position.y);
             * std::vector<uint8_t> data = serializer.get_data();
             * @endcode
             */
            class PacketSerializer {
            public:
                PacketSerializer() = default;

                /**
                 * @brief Write uint8_t to buffer
                 */
                void write_uint8(uint8_t value) {
                    buffer_.push_back(value);
                }

                /**
                 * @brief Write uint16_t to buffer (little-endian)
                 */
                void write_uint16(uint16_t value) {
                    buffer_.push_back(static_cast<uint8_t>(value & 0xFF));
                    buffer_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
                }

                /**
                 * @brief Write uint32_t to buffer (little-endian)
                 */
                void write_uint32(uint32_t value) {
                    buffer_.push_back(static_cast<uint8_t>(value & 0xFF));
                    buffer_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
                    buffer_.push_back(static_cast<uint8_t>((value >> 16) & 0xFF));
                    buffer_.push_back(static_cast<uint8_t>((value >> 24) & 0xFF));
                }

                /**
                 * @brief Write uint64_t to buffer (little-endian)
                 */
                void write_uint64(uint64_t value) {
                    for (int i = 0; i < 8; i++) {
                        buffer_.push_back(static_cast<uint8_t>((value >> (i * 8)) & 0xFF));
                    }
                }

                /**
                 * @brief Write float to buffer
                 */
                void write_float(float value) {
                    uint32_t int_value;
                    std::memcpy(&int_value, &value, sizeof(float));
                    write_uint32(int_value);
                }

                /**
                 * @brief Write string to buffer (length-prefixed)
                 */
                void write_string(const std::string& value) {
                    write_uint16(static_cast<uint16_t>(value.size()));
                    for (char c : value) {
                        buffer_.push_back(static_cast<uint8_t>(c));
                    }
                }

                /**
                 * @brief Write position component
                 */
                void write_position(const component::position& pos) {
                    write_float(pos.x);
                    write_float(pos.y);
                }

                /**
                 * @brief Write velocity component
                 */
                void write_velocity(const component::velocity& vel) {
                    write_float(vel.x);
                    write_float(vel.y);
                }

                /**
                 * @brief Write boolean to buffer
                 */
                void write_bool(bool value) {
                    buffer_.push_back(value ? 1 : 0);
                }

                /**
                 * @brief Write raw bytes to buffer
                 */
                void write_bytes(const uint8_t* data, size_t size) {
                    buffer_.insert(buffer_.end(), data, data + size);
                }

                /**
                 * @brief Get serialized data
                 */
                const std::vector<uint8_t>& get_data() const {
                    return buffer_;
                }

                /**
                 * @brief Get buffer size
                 */
                size_t size() const {
                    return buffer_.size();
                }

                /**
                 * @brief Clear buffer
                 */
                void clear() {
                    buffer_.clear();
                }

            private:
                std::vector<uint8_t> buffer_;
            };

            /**
             * @brief Packet Deserializer
             *
             * @details Utility class for binary deserialization of network packets.
             * Provides methods to read various data types from a binary buffer.
             *
             * Usage:
             * @code
             * PacketDeserializer deserializer(packet_data);
             * uint32_t player_id = deserializer.read_uint32();
             * float x = deserializer.read_float();
             * float y = deserializer.read_float();
             * @endcode
             */
            class PacketDeserializer {
            public:
                PacketDeserializer(const std::vector<uint8_t>& data)
                    : buffer_(data), offset_(0) {}

                PacketDeserializer(const uint8_t* data, size_t size)
                    : buffer_(data, data + size), offset_(0) {}

                /**
                 * @brief Read uint8_t from buffer
                 */
                uint8_t read_uint8() {
                    if (offset_ + 1 > buffer_.size())
                        return 0;
                    return buffer_[offset_++];
                }

                /**
                 * @brief Read uint16_t from buffer (little-endian)
                 */
                uint16_t read_uint16() {
                    if (offset_ + 2 > buffer_.size())
                        return 0;
                    uint16_t value = buffer_[offset_] | (buffer_[offset_ + 1] << 8);
                    offset_ += 2;
                    return value;
                }

                /**
                 * @brief Read uint32_t from buffer (little-endian)
                 */
                uint32_t read_uint32() {
                    if (offset_ + 4 > buffer_.size())
                        return 0;
                    uint32_t value = buffer_[offset_]
                                   | (buffer_[offset_ + 1] << 8)
                                   | (buffer_[offset_ + 2] << 16)
                                   | (buffer_[offset_ + 3] << 24);
                    offset_ += 4;
                    return value;
                }

                /**
                 * @brief Read uint64_t from buffer (little-endian)
                 */
                uint64_t read_uint64() {
                    if (offset_ + 8 > buffer_.size())
                        return 0;
                    uint64_t value = 0;
                    for (int i = 0; i < 8; i++) {
                        value |= static_cast<uint64_t>(buffer_[offset_ + i]) << (i * 8);
                    }
                    offset_ += 8;
                    return value;
                }

                /**
                 * @brief Read float from buffer
                 */
                float read_float() {
                    uint32_t int_value = read_uint32();
                    float float_value;
                    std::memcpy(&float_value, &int_value, sizeof(float));
                    return float_value;
                }

                /**
                 * @brief Read string from buffer (length-prefixed)
                 */
                std::string read_string() {
                    uint16_t length = read_uint16();
                    if (offset_ + length > buffer_.size())
                        return "";

                    std::string value(reinterpret_cast<const char*>(&buffer_[offset_]), length);
                    offset_ += length;
                    return value;
                }

                /**
                 * @brief Read position component
                 */
                component::position read_position() {
                    component::position pos;
                    pos.x = read_float();
                    pos.y = read_float();
                    return pos;
                }

                /**
                 * @brief Read velocity component
                 */
                component::velocity read_velocity() {
                    component::velocity vel;
                    vel.x = read_float();
                    vel.y = read_float();
                    return vel;
                }

                /**
                 * @brief Read boolean from buffer
                 */
                bool read_bool() {
                    return read_uint8() != 0;
                }

                /**
                 * @brief Read raw bytes from buffer
                 */
                std::vector<uint8_t> read_bytes(size_t count) {
                    if (offset_ + count > buffer_.size())
                        return {};

                    std::vector<uint8_t> data(buffer_.begin() + offset_,
                                             buffer_.begin() + offset_ + count);
                    offset_ += count;
                    return data;
                }

                /**
                 * @brief Check if there are more bytes to read
                 */
                bool has_data() const {
                    return offset_ < buffer_.size();
                }

                /**
                 * @brief Get remaining bytes count
                 */
                size_t remaining() const {
                    return buffer_.size() - offset_;
                }

                /**
                 * @brief Reset read position
                 */
                void reset() {
                    offset_ = 0;
                }

                /**
                 * @brief Skip bytes
                 */
                void skip(size_t count) {
                    offset_ += count;
                    if (offset_ > buffer_.size())
                        offset_ = buffer_.size();
                }

            private:
                std::vector<uint8_t> buffer_;
                size_t offset_;
            };

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !NET_SERIALIZATION_HPP_ */
