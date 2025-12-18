/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network
*/

#ifndef NETWORK_HPP_
#define NETWORK_HPP_

#include <boost/asio.hpp>
#include <vector>
#include <cstdint>
#include <string>
#include <queue>
#include <tuple>
#include <mutex>

#define MAX_PACKET_SIZE 2048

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

        private:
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
    };

}

#endif /* !NETWORK_HPP_ */
