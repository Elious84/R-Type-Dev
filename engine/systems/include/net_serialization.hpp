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
                void write_uint8(uint8_t value);

                /**
                 * @brief Write uint16_t to buffer (little-endian)
                 */
                void write_uint16(uint16_t value);

                /**
                 * @brief Write uint32_t to buffer (little-endian)
                 */
                void write_uint32(uint32_t value);

                /**
                 * @brief Write uint64_t to buffer (little-endian)
                 */
                void write_uint64(uint64_t value);

                /**
                 * @brief Write float to buffer
                 */
                void write_float(float value);

                /**
                 * @brief Write string to buffer (length-prefixed)
                 */
                void write_string(const std::string& value);

                /**
                 * @brief Write position component
                 */
                void write_position(const component::position& pos);

                /**
                 * @brief Write velocity component
                 */
                void write_velocity(const component::velocity& vel);

                /**
                 * @brief Write boolean to buffer
                 */
                void write_bool(bool value);

                /**
                 * @brief Write raw bytes to buffer
                 */
                void write_bytes(const uint8_t* data, size_t size);

                /**
                 * @brief Get serialized data
                 */
                const std::vector<uint8_t>& get_data() const;

                /**
                 * @brief Get buffer size
                 */
                size_t size() const;

                /**
                 * @brief Clear buffer
                 */
                void clear();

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
                PacketDeserializer(const std::vector<uint8_t>& data);
                PacketDeserializer(const uint8_t* data, size_t size);

                /**
                 * @brief Read uint8_t from buffer
                 */
                uint8_t read_uint8();

                /**
                 * @brief Read uint16_t from buffer (little-endian)
                 */
                uint16_t read_uint16();

                /**
                 * @brief Read uint32_t from buffer (little-endian)
                 */
                uint32_t read_uint32();

                /**
                 * @brief Read uint64_t from buffer (little-endian)
                 */
                uint64_t read_uint64();

                /**
                 * @brief Read float from buffer
                 */
                float read_float();

                /**
                 * @brief Read string from buffer (length-prefixed)
                 */
                std::string read_string();

                /**
                 * @brief Read position component
                 */
                component::position read_position();

                /**
                 * @brief Read velocity component
                 */
                component::velocity read_velocity();

                /**
                 * @brief Read boolean from buffer
                 */
                bool read_bool();

                /**
                 * @brief Read raw bytes from buffer
                 */
                std::vector<uint8_t> read_bytes(size_t count);

                /**
                 * @brief Check if there are more bytes to read
                 */
                bool has_data() const;

                /**
                 * @brief Get remaining bytes count
                 */
                size_t remaining() const;

                /**
                 * @brief Reset read position
                 */
                void reset();

                /**
                 * @brief Skip bytes
                 */
                void skip(size_t count);

            private:
                std::vector<uint8_t> buffer_;
                size_t offset_;
            };

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !NET_SERIALIZATION_HPP_ */
