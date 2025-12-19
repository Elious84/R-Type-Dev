/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network
*/

#include "Network.hpp"

namespace rtype::engine::network {

    Network::Network(boost::asio::io_context &io)
        : _io(io),
          socket_(io, boost::asio::ip::udp::endpoint(boost::asio::ip::udp::v4(), 0))
    {
        socket_.non_blocking(true); // Socket non-bloquant pour pollPackets
    }

    void Network::send(const std::vector<uint8_t> &data,
                       const std::string &ip,
                       const uint16_t &port)
    {
        boost::asio::ip::udp::endpoint dest{
            boost::asio::ip::address::from_string(ip), port
        };

        boost::system::error_code ec;
        socket_.send_to(boost::asio::buffer(data), dest, 0, ec);
    }

    void Network::pollPackets()
    {
        while (true) {
            boost::asio::ip::udp::endpoint sender;
            boost::system::error_code ec;

            size_t size = socket_.receive_from(
                boost::asio::buffer(buffer_), sender,
                0,
                ec
            );

            if (ec == boost::asio::error::would_block || size == 0)
                break; // plus de paquets disponibles

            std::vector<uint8_t> data(buffer_.begin(), buffer_.begin() + size);

            std::lock_guard<std::mutex> lock(_queueMutex);
            _packetQueue.emplace(std::move(data), sender.address().to_string(), sender.port());
        }
    }

    std::vector<uint8_t> Network::receive(std::string &outIP, uint16_t &outPort)
    {
        std::lock_guard<std::mutex> lock(_queueMutex);

        if (_packetQueue.empty())
            return {}; // vecteur vide = rien à lire

        std::vector<uint8_t> data;
        std::string ip;
        uint16_t port;

        std::tie(data, ip, port) = std::move(_packetQueue.front());
        _packetQueue.pop();

        outIP = ip;
        outPort = port;
        return data;
    }

    void Network::bind(uint16_t port)
    {
        boost::asio::ip::udp::endpoint endpoint(boost::asio::ip::udp::v4(), port);
        socket_.close();
        socket_.open(boost::asio::ip::udp::v4());
        socket_.bind(endpoint);
        socket_.non_blocking(true);
    }

}
