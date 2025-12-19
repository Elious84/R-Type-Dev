/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network
*/

#ifndef NETWORK_HPP_
#define NETWORK_HPP_

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOGDI
#define NOUSER
#endif

#include <boost/asio.hpp>
#include <vector>
#include <cstdint>
#include <string>
#include <queue>
#include <tuple>
#include <mutex>
#include <unordered_map>
#include "Serialization.hpp"

#define MAX_PACKET_SIZE 2048
#define HEADER_SIZE sizeof(rtype::engine::network::Network::Header)
#define PAYLOAD_SIZE (MAX_PACKET_SIZE - HEADER_SIZE)

namespace rtype::engine::network {

    class Network {
        public:
            /**
             * @brief Construct a new Network object
             *
             * @param io_context Boost.Asio IO context
             */
            Network(boost::asio::io_context &io);

            /**
             * @brief Destroy the Network object
             * 
             */
            ~Network() = default;

            /**
             * @brief Send raw bytes to a specific IP/port (UDP)
             */
            void send(const std::vector<uint8_t> &data, const std::string &ip, const uint16_t &port);

            /**
             * @brief Send raw bytes to a specific IP/port (UDP) without spliting the packet
             */
            void raw_send(const std::vector<uint8_t> &data, const std::string &ip, const uint16_t &port);

            /**
             * @brief Poll the socket and store all received packets in the internal queue (non-blocking)
             */
            void pollPackets();

            /**
             * @brief Receive one packet from the internal queue
             *
             * @param outIP    Sender IP
             * @param outPort  Sender port
             * @return std::vector<uint8_t> The received packet (empty if none)
             */
            std::vector<uint8_t> receive(std::string &outIP, uint16_t &outPort);

            /**
             * @brief Bind the socket to a specific port
             *
             * @param port Port to bind to
             */
            void bind(uint16_t port);

            /**
             * @brief Split a packet into fragments
             * 
             * @param packet Packet to send
             * @return std::vector<std::vector<uint8_t>> List of fragments
             */
            std::vector<std::vector<uint8_t>> split_packet(const std::vector<uint8_t> &packet);

        private:
            /**
             * @brief Packets' header data structure
             * 
             */
            #pragma pack(push, 1)
            struct Header {
                uint32_t group_id = 0;
                uint16_t order = 0;
                uint16_t expected = 0;
                uint16_t payload_size = 0;
            };
            #pragma pack(pop)

            /**
             * @brief Fragmented packet data structure
             * 
             */
            struct FragmentedPacket {
                uint16_t received = 0;
                uint16_t expected = 0;
                std::vector<std::vector<uint8_t>> fragments;
                std::chrono::steady_clock::time_point first_seen;
            };

            /**
             * @brief Packet key data structure
             * 
             */
            struct PacketKey {
                uint32_t group_id;
                std::string ip;
                uint16_t port;

                bool operator==(const PacketKey &other) const {
                    return group_id == other.group_id && ip == other.ip && port == other.port;
                }
            };

            /**
             * @brief Hash for PacketKey structure
             * 
             */
            struct PacketKeyHash {
                size_t operator()(const PacketKey &obj) const {
                    size_t h1 = std::hash<uint32_t>{}(obj.group_id);
                    size_t h2 = std::hash<std::string>{}(obj.ip);
                    size_t h3 = std::hash<uint16_t>{}(obj.port);

                    return h1 ^ (h2 << 1) ^ (h3 << 2);
                }
            };

            /**
             * @brief Add a fragment and assemble it if needed to get its complete packet
             * 
             * @param fragment A packet's fragment
             */
            void add_fragment(const std::vector<uint8_t> &fragment, const std::string &ip, const uint16_t &port);

            /**
             * @brief Assemble fragments to create a packet and add it to the packets queue
             * 
             * @param group_id ID of the fragments' group
             * @param ip IP address of the client sending the packet
             * @param port Port of the client sending the packet
             */
            void assemble_fragments(const uint32_t &group_id, const std::string &ip, const uint16_t &port);

            /**
             * @brief Asio IO context
             * 
             */
            boost::asio::io_context &_io;

            /**
             * @brief UDP socket
             * 
             */
            boost::asio::ip::udp::socket _socket;

            /**
             * @brief Bytes buffer
             * 
             */
            std::array<uint8_t, MAX_PACKET_SIZE> _buffer;

            /**
             * @brief Packets queue
             * 
             */
            std::queue<std::tuple<std::vector<uint8_t>, std::string, uint16_t>> _packetQueue;

            /**
             * @brief Mutex for multithreading
             * 
             */
            std::mutex _queueMutex;

            /**
             * @brief Serialization object
             * 
             */
            Serialization _ser;

            /**
             * @brief ID of the current packet
             * 
             */
            uint32_t _packet_id;

            /**
             * @brief Packets map storing all the fragments received to combine them into their original packet
             * 
             */
            std::unordered_map<PacketKey, FragmentedPacket, PacketKeyHash> _packets_map;
    };

}

#endif /* !NETWORK_HPP_ */
