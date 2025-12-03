/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PacketSerialization - Binary packet serialization/deserialization implementation
*/

#include "net_serialization.hpp"
#include <cstring>

namespace rtype {
    namespace engine {
        namespace system {

            // ========== PacketSerializer Implementation ==========

            void PacketSerializer::write_uint8(uint8_t value) {
                buffer_.push_back(value);
            }

            void PacketSerializer::write_uint16(uint16_t value) {
                buffer_.push_back(static_cast<uint8_t>(value & 0xFF));
                buffer_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
            }

            void PacketSerializer::write_uint32(uint32_t value) {
                buffer_.push_back(static_cast<uint8_t>(value & 0xFF));
                buffer_.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
                buffer_.push_back(static_cast<uint8_t>((value >> 16) & 0xFF));
                buffer_.push_back(static_cast<uint8_t>((value >> 24) & 0xFF));
            }

            void PacketSerializer::write_uint64(uint64_t value) {
                for (int i = 0; i < 8; i++) {
                    buffer_.push_back(static_cast<uint8_t>((value >> (i * 8)) & 0xFF));
                }
            }

            void PacketSerializer::write_float(float value) {
                uint32_t int_value;
                std::memcpy(&int_value, &value, sizeof(float));
                write_uint32(int_value);
            }

            void PacketSerializer::write_string(const std::string& value) {
                write_uint16(static_cast<uint16_t>(value.size()));
                for (char c : value) {
                    buffer_.push_back(static_cast<uint8_t>(c));
                }
            }

            void PacketSerializer::write_position(const component::position& pos) {
                write_float(pos.x);
                write_float(pos.y);
            }

            void PacketSerializer::write_velocity(const component::velocity& vel) {
                write_float(vel.x);
                write_float(vel.y);
            }

            void PacketSerializer::write_bool(bool value) {
                buffer_.push_back(value ? 1 : 0);
            }

            void PacketSerializer::write_bytes(const uint8_t* data, size_t size) {
                buffer_.insert(buffer_.end(), data, data + size);
            }

            const std::vector<uint8_t>& PacketSerializer::get_data() const {
                return buffer_;
            }

            size_t PacketSerializer::size() const {
                return buffer_.size();
            }

            void PacketSerializer::clear() {
                buffer_.clear();
            }

            // ========== PacketDeserializer Implementation ==========

            PacketDeserializer::PacketDeserializer(const std::vector<uint8_t>& data)
                : buffer_(data), offset_(0) {}

            PacketDeserializer::PacketDeserializer(const uint8_t* data, size_t size)
                : buffer_(data, data + size), offset_(0) {}

            uint8_t PacketDeserializer::read_uint8() {
                if (offset_ + 1 > buffer_.size())
                    return 0;
                return buffer_[offset_++];
            }

            uint16_t PacketDeserializer::read_uint16() {
                if (offset_ + 2 > buffer_.size())
                    return 0;
                uint16_t value = buffer_[offset_] | (buffer_[offset_ + 1] << 8);
                offset_ += 2;
                return value;
            }

            uint32_t PacketDeserializer::read_uint32() {
                if (offset_ + 4 > buffer_.size())
                    return 0;
                uint32_t value = buffer_[offset_]
                               | (buffer_[offset_ + 1] << 8)
                               | (buffer_[offset_ + 2] << 16)
                               | (buffer_[offset_ + 3] << 24);
                offset_ += 4;
                return value;
            }

            uint64_t PacketDeserializer::read_uint64() {
                if (offset_ + 8 > buffer_.size())
                    return 0;
                uint64_t value = 0;
                for (int i = 0; i < 8; i++) {
                    value |= static_cast<uint64_t>(buffer_[offset_ + i]) << (i * 8);
                }
                offset_ += 8;
                return value;
            }

            float PacketDeserializer::read_float() {
                uint32_t int_value = read_uint32();
                float float_value;
                std::memcpy(&float_value, &int_value, sizeof(float));
                return float_value;
            }

            std::string PacketDeserializer::read_string() {
                uint16_t length = read_uint16();
                if (offset_ + length > buffer_.size())
                    return "";

                std::string value(reinterpret_cast<const char*>(&buffer_[offset_]), length);
                offset_ += length;
                return value;
            }

            component::position PacketDeserializer::read_position() {
                component::position pos;
                pos.x = read_float();
                pos.y = read_float();
                return pos;
            }

            component::velocity PacketDeserializer::read_velocity() {
                component::velocity vel;
                vel.x = read_float();
                vel.y = read_float();
                return vel;
            }

            bool PacketDeserializer::read_bool() {
                return read_uint8() != 0;
            }

            std::vector<uint8_t> PacketDeserializer::read_bytes(size_t count) {
                if (offset_ + count > buffer_.size())
                    return {};

                std::vector<uint8_t> data(buffer_.begin() + offset_,
                                         buffer_.begin() + offset_ + count);
                offset_ += count;
                return data;
            }

            bool PacketDeserializer::has_data() const {
                return offset_ < buffer_.size();
            }

            size_t PacketDeserializer::remaining() const {
                return buffer_.size() - offset_;
            }

            void PacketDeserializer::reset() {
                offset_ = 0;
            }

            void PacketDeserializer::skip(size_t count) {
                offset_ += count;
                if (offset_ > buffer_.size())
                    offset_ = buffer_.size();
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
