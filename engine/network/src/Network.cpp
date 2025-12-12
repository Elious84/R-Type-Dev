/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network
*/

#include "Network.hpp"
#include <iostream>

namespace rtype::engine::network {

    Network::Network(boost::asio::io_context &io)
        : _io(io),
          socket_(io, boost::asio::ip::udp::endpoint(boost::asio::ip::udp::v4(), 0)),
          tcpSocket_(io)
    {
        socket_.non_blocking(true); // Socket non-bloquant pour pollPackets
    }

    void Network::sendUdp(const std::vector<uint8_t> &data,
                          const std::string &ip,
                          const uint16_t &port)
    {
        boost::asio::ip::udp::endpoint dest{
            boost::asio::ip::address::from_string(ip), port
        };

        boost::system::error_code ec;
        size_t bytes_sent = socket_.send_to(boost::asio::buffer(data), dest, 0, ec);

        if (ec) {
            std::cerr << "[Network::sendUdp] Error sending UDP packet to "
                      << ip << ":" << port << " - " << ec.message() << std::endl;
        } else if (bytes_sent != data.size()) {
            std::cerr << "[Network::sendUdp] Warning: Only sent " << bytes_sent
                      << " of " << data.size() << " bytes to " << ip << ":" << port << std::endl;
        }
    }

    void Network::sendTcp(const std::vector<uint8_t> &data,
                          const std::string &ip,
                          const uint16_t &port)
    {
        boost::system::error_code ec;

        // Server side: find the client socket in tcpClients_ (use IP:PORT as key)
        std::string key = ip + ":" + std::to_string(port);
        auto it = tcpClients_.find(key);
        if (it != tcpClients_.end()) {
            // Send via the existing client connection
            boost::asio::write(*it->second, boost::asio::buffer(data), ec);
            return;
        }

        // Client side: use tcpSocket_
        boost::asio::ip::tcp::endpoint dest{
            boost::asio::ip::address::from_string(ip), port
        };

        // Connect if not already connected or if connecting to a different endpoint
        if (!tcpSocket_.is_open() || tcpSocket_.remote_endpoint(ec) != dest) {
            if (tcpSocket_.is_open()) {
                tcpSocket_.close();
            }
            tcpSocket_.connect(dest, ec);
            // Set non-blocking after opening the socket
            if (!ec) {
                tcpSocket_.non_blocking(true);
            }
            // Ignore would_block and in_progress errors for non-blocking connect
            if (ec && ec != boost::asio::error::in_progress && ec != boost::asio::error::would_block) {
                return; // Connection failed
            }
        }

        // Try to write, ignore would_block errors
        boost::asio::write(tcpSocket_, boost::asio::buffer(data), ec);
    }

    void Network::pollPackets()
    {
        // Accept new TCP connections (server side)
        if (tcpAcceptor_) {
            while (true) {
                auto newSocket = std::make_shared<boost::asio::ip::tcp::socket>(_io);
                boost::system::error_code ec;
                tcpAcceptor_->accept(*newSocket, ec);

                if (ec == boost::asio::error::would_block)
                    break; // No more pending connections

                if (!ec) {
                    newSocket->non_blocking(true);
                    boost::asio::ip::tcp::endpoint remote_ep = newSocket->remote_endpoint(ec);
                    if (!ec) {
                        // Use IP:PORT as key to distinguish multiple clients from same IP
                        std::string key = remote_ep.address().to_string() + ":" + std::to_string(remote_ep.port());
                        tcpClients_[key] = newSocket;
                    }
                }
            }
        }

        // Read from TCP connections
        for (auto it = tcpClients_.begin(); it != tcpClients_.end(); ) {
            boost::system::error_code ec;
            size_t size = it->second->read_some(boost::asio::buffer(tcpBuffer_), ec);

            if (ec == boost::asio::error::eof || ec == boost::asio::error::connection_reset) {
                // Connection closed, remove client
                it = tcpClients_.erase(it);
                continue;
            }

            if (!ec && size > 0) {
                std::vector<uint8_t> data(tcpBuffer_.begin(), tcpBuffer_.begin() + size);

                // Get the real IP and port from the socket endpoint
                boost::asio::ip::tcp::endpoint remote_ep = it->second->remote_endpoint(ec);
                if (ec) {
                    ++it;
                    continue;
                }

                std::string ip = remote_ep.address().to_string();
                uint16_t port = remote_ep.port();

                std::lock_guard<std::mutex> lock(_queueMutex);
                _packetQueue.emplace(std::move(data), ip, port);
            }
            ++it;
        }

        // Read from client TCP socket (client side)
        if (tcpSocket_.is_open()) {
            boost::system::error_code ec;
            size_t size = tcpSocket_.read_some(boost::asio::buffer(tcpBuffer_), ec);

            if (!ec && size > 0) {
                std::vector<uint8_t> data(tcpBuffer_.begin(), tcpBuffer_.begin() + size);
                boost::asio::ip::tcp::endpoint remote_ep = tcpSocket_.remote_endpoint(ec);

                if (!ec) {
                    std::lock_guard<std::mutex> lock(_queueMutex);
                    _packetQueue.emplace(std::move(data), remote_ep.address().to_string(), remote_ep.port());
                }
            }
        }

        // Read from UDP socket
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
        // Bind UDP socket
        boost::asio::ip::udp::endpoint udp_endpoint(boost::asio::ip::udp::v4(), port);
        socket_.close();
        socket_.open(boost::asio::ip::udp::v4());
        socket_.bind(udp_endpoint);
        socket_.non_blocking(true);

        // Create and bind TCP acceptor
        boost::asio::ip::tcp::endpoint tcp_endpoint(boost::asio::ip::tcp::v4(), port);
        tcpAcceptor_ = std::make_unique<boost::asio::ip::tcp::acceptor>(_io, tcp_endpoint);
        tcpAcceptor_->non_blocking(true);
    }

}
