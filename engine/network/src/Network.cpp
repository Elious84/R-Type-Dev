/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network
*/

#include "Network.hpp"

rtype::engine::network::Network::Network(boost::asio::io_context &io) :
    _io(io),
    _socket(io, boost::asio::ip::udp::endpoint(boost::asio::ip::udp::v4(), 0)) {
    this->_socket.non_blocking(true);
}

void rtype::engine::network::Network::send(const std::vector<uint8_t> &data, const std::string &ip, const uint16_t &port) {
    boost::asio::ip::udp::endpoint dest{boost::asio::ip::address::from_string(ip), port};
    boost::system::error_code ec;

    this->_socket.send_to(boost::asio::buffer(data), dest, 0, ec);
}

void rtype::engine::network::Network::pollPackets() {
    while (true) {
        boost::asio::ip::udp::endpoint sender;
        boost::system::error_code ec;

        size_t size = this->_socket.receive_from(boost::asio::buffer(this->_buffer), sender, 0, ec);

        if (ec == boost::asio::error::would_block || size == 0)
            break;

        std::vector<uint8_t> data(this->_buffer.begin(), this->_buffer.begin() + size);

        std::lock_guard<std::mutex> lock(_queueMutex);

        this->_packetQueue.emplace(std::move(data), sender.address().to_string(), sender.port());
    }
}

std::vector<uint8_t> rtype::engine::network::Network::receive(std::string &outIP, uint16_t &outPort) {
    std::lock_guard<std::mutex> lock(this->_queueMutex);

    if (this->_packetQueue.empty())
        return {};

    std::vector<uint8_t> data;
    std::string ip;
    uint16_t port;

    std::tie(data, ip, port) = std::move(this->_packetQueue.front());
    this->_packetQueue.pop();

    outIP = ip;
    outPort = port;
    return data;
}

void rtype::engine::network::Network::bind(uint16_t port) {
    boost::asio::ip::udp::endpoint endpoint(boost::asio::ip::udp::v4(), port);

    this->_socket.close();
    this->_socket.open(boost::asio::ip::udp::v4());
    this->_socket.bind(endpoint);
    this->_socket.non_blocking(true);
}
