/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkTransportSystem implementation using Asio
*/

#include "net_transport.hpp"
#include <iostream>

namespace rtype {
    namespace engine {
        namespace system {

            // ========== AsioUdpSocket Implementation ==========

            AsioUdpSocket::AsioUdpSocket(asio::io_context& io_context, uint16_t port)
                : io_context_(io_context)
                , socket_(io_context, asio::ip::udp::endpoint(asio::ip::udp::v4(), port))
            {
                // Set socket to non-blocking mode
                socket_.non_blocking(true);

                if (port > 0) {
                    std::cout << "[Transport] Asio socket bound to port " << port << std::endl;
                }
            }

            AsioUdpSocket::~AsioUdpSocket() {
                close();
            }

            ssize_t AsioUdpSocket::send(const uint8_t* data, size_t size, const std::string& ip_address, uint16_t port) {
                try {
                    asio::ip::udp::endpoint destination(
                        asio::ip::address::from_string(ip_address),
                        port
                    );

                    asio::error_code ec;
                    size_t bytes_sent = socket_.send_to(
                        asio::buffer(data, size),
                        destination,
                        0,
                        ec
                    );

                    if (ec) {
                        if (ec == asio::error::would_block) {
                            // Non-blocking socket would block, try again later
                            return 0;
                        }
                        std::cerr << "[Transport] Asio send error: " << ec.message() << std::endl;
                        return -1;
                    }

                    return static_cast<ssize_t>(bytes_sent);
                } catch (const std::exception& e) {
                    std::cerr << "[Transport] Asio send exception: " << e.what() << std::endl;
                    return -1;
                }
            }

            ssize_t AsioUdpSocket::receive(uint8_t* buffer, size_t buffer_size, std::string& sender_ip, uint16_t& sender_port) {
                try {
                    asio::ip::udp::endpoint sender_endpoint;
                    asio::error_code ec;

                    size_t bytes_received = socket_.receive_from(
                        asio::buffer(buffer, buffer_size),
                        sender_endpoint,
                        0,
                        ec
                    );

                    if (ec) {
                        if (ec == asio::error::would_block) {
                            // No data available (non-blocking)
                            return 0;
                        }
                        std::cerr << "[Transport] Asio receive error: " << ec.message() << std::endl;
                        return -1;
                    }

                    if (bytes_received > 0) {
                        sender_ip = sender_endpoint.address().to_string();
                        sender_port = sender_endpoint.port();
                    }

                    return static_cast<ssize_t>(bytes_received);
                } catch (const std::exception& e) {
                    std::cerr << "[Transport] Asio receive exception: " << e.what() << std::endl;
                    return -1;
                }
            }

            bool AsioUdpSocket::is_open() const {
                return socket_.is_open();
            }

            void AsioUdpSocket::close() {
                if (socket_.is_open()) {
                    asio::error_code ec;
                    socket_.close(ec);
                    if (ec) {
                        std::cerr << "[Transport] Error closing socket: " << ec.message() << std::endl;
                    } else {
                        std::cout << "[Transport] Asio socket closed" << std::endl;
                    }
                }
            }

            // ========== System Functions Implementation ==========

            void network_transport_system(
                Registry& registry,
                sparse_array<component::net_packet_queue>& packet_queues,
                sparse_array<component::net_connection>& connections,
                sparse_array<component::net_packet_stats>& stats,
                AsioUdpSocket& socket
            ) {
                // This is a meta-system that coordinates packet_send_system
                // and packet_receive_system. Call those directly from your main loop.
                (void)registry;
                (void)packet_queues;
                (void)connections;
                (void)stats;
                (void)socket;
            }

            void packet_send_system(
                Registry& registry,
                sparse_array<component::net_packet_queue>& packet_queues,
                sparse_array<component::net_connection>& connections,
                sparse_array<component::net_packet_stats>& stats,
                AsioUdpSocket& socket
            ) {
                (void)registry;
                (void)stats;

                for (size_t i = 0; i < packet_queues.size(); i++) {
                    auto& queue_opt = packet_queues[i];

                    if (!queue_opt || queue_opt->outgoing.empty())
                        continue;

                    auto& queue = *queue_opt;

                    // Get connection info
                    if (i >= connections.size() || !connections[i]) {
                        std::cerr << "[Transport] No connection for entity " << i << std::endl;
                        continue;
                    }

                    auto& conn = *connections[i];

                    // Process all outgoing packets
                    while (!queue.outgoing.empty()) {
                        component::packet pkt = queue.outgoing.front();
                        queue.outgoing.erase(queue.outgoing.begin());

                        if (pkt.data.empty())
                            continue;

                        // Send packet via Asio UDP
                        ssize_t bytes_sent = socket.send(
                            pkt.data.data(),
                            pkt.data.size(),
                            conn.ip_address,
                            conn.port
                        );

                        if (bytes_sent > 0) {
                            #ifdef DEBUG_NETWORK
                            std::cout << "[Transport] Sent " << bytes_sent << " bytes to "
                                      << conn.ip_address << ":" << conn.port << std::endl;
                            #endif
                        } else if (bytes_sent < 0) {
                            std::cerr << "[Transport] Failed to send packet to "
                                      << conn.ip_address << ":" << conn.port << std::endl;
                        }
                        // bytes_sent == 0 means would_block, packet will be retried
                    }
                }
            }

            void packet_receive_system(
                Registry& registry,
                sparse_array<component::net_packet_queue>& packet_queues,
                sparse_array<component::net_connection>& connections,
                sparse_array<component::net_packet_stats>& stats,
                AsioUdpSocket& socket
            ) {
                (void)registry;
                (void)stats;

                const size_t BUFFER_SIZE = 4096;
                uint8_t buffer[BUFFER_SIZE];

                // Receive all available packets (non-blocking)
                while (true) {
                    std::string sender_ip;
                    uint16_t sender_port;

                    ssize_t bytes_received = socket.receive(
                        buffer,
                        BUFFER_SIZE,
                        sender_ip,
                        sender_port
                    );

                    if (bytes_received <= 0)
                        break; // No more packets or error

                    // Find connection matching sender
                    size_t connection_index = static_cast<size_t>(-1);
                    for (size_t i = 0; i < connections.size(); i++) {
                        auto& conn_opt = connections[i];
                        if (conn_opt && conn_opt->ip_address == sender_ip && conn_opt->port == sender_port) {
                            connection_index = i;
                            break;
                        }
                    }

                    if (connection_index == static_cast<size_t>(-1)) {
                        #ifdef DEBUG_NETWORK
                        std::cout << "[Transport] Received packet from unknown source: "
                                  << sender_ip << ":" << sender_port << std::endl;
                        #endif
                        continue;
                    }

                    // Create packet and enqueue
                    component::packet pkt;
                    pkt.data.assign(buffer, buffer + bytes_received);
                    pkt.timestamp = 0; // TODO: Get actual timestamp

                    if (packet_queues[connection_index]) {
                        // Add to incoming queue
                        if (packet_queues[connection_index]->incoming.size() < packet_queues[connection_index]->max_queue_size) {
                            packet_queues[connection_index]->incoming.push_back(pkt);
                        }

                        // Reset connection timeout timer
                        if (connections[connection_index]) {
                            connections[connection_index]->timeout_timer = 0.0f;
                        }

                        #ifdef DEBUG_NETWORK
                        std::cout << "[Transport] Received " << bytes_received << " bytes from "
                                  << sender_ip << ":" << sender_port << std::endl;
                        #endif
                    }
                }
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
