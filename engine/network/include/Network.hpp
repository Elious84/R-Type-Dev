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
#include <map>
#include <memory>

namespace rtype::engine::network {

    class Network {
        public:
            /**
             * @brief Construct a new Network object
             *
             * @param io_context Boost.Asio IO context
             */
            Network(boost::asio::io_context &io);

            ~Network() = default;

            /**
             * @brief Send raw bytes to a specific IP/port (UDP)
             */
            void sendUdp(const std::vector<uint8_t> &data,
                         const std::string &ip,
                         const uint16_t &port);

            /**
             * @brief Send raw bytes to a specific IP/port (TCP)
             */
            void sendTcp(const std::vector<uint8_t> &data,
                         const std::string &ip,
                         const uint16_t &port);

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
            boost::asio::io_context &_io;
            boost::asio::ip::udp::socket socket_;
            boost::asio::ip::tcp::socket tcpSocket_;
            std::unique_ptr<boost::asio::ip::tcp::acceptor> tcpAcceptor_;
            std::map<std::string, std::shared_ptr<boost::asio::ip::tcp::socket>> tcpClients_;
            std::array<uint8_t, 2048> buffer_;
            std::array<uint8_t, 2048> tcpBuffer_;

            std::queue<std::tuple<std::vector<uint8_t>, std::string, uint16_t>> _packetQueue;
            std::mutex _queueMutex; // protège la queue pour multi-thread
    };

}

#endif /* !NETWORK_HPP_ */
