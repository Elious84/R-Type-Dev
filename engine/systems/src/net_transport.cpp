/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkTransportSystem implementation
*/

#include "net_transport.hpp"
#include <unistd.h>
#include <fcntl.h>
#include <cstring>
#include <iostream>
#include <errno.h>

namespace rtype {
    namespace engine {
        namespace system {

            void network_transport_system(
                Registry& registry,
                sparse_array<component::net_packet_queue>& packet_queues,
                sparse_array<component::net_connection>& connections,
                sparse_array<component::net_packet_stats>& stats
            ) {
                // This is a meta-system that would coordinate packet_send_system
                // and packet_receive_system. In practice, you'd call those directly
                // from your main loop with the appropriate socket_fd.

                // This function can be used as a convenience wrapper if needed.
            }

            void packet_send_system(
                Registry& registry,
                sparse_array<component::net_packet_queue>& packet_queues,
                sparse_array<component::net_connection>& connections,
                sparse_array<component::net_packet_stats>& stats,
                int socket_fd
            ) {
                for (size_t i = 0; i < packet_queues.size(); i++) {
                    auto& queue_opt = packet_queues[i];

                    if (!queue_opt || !queue_opt->has_outgoing())
                        continue;

                    auto& queue = *queue_opt;

                    // Get connection info
                    if (i >= connections.size() || !connections[i]) {
                        std::cerr << "[Transport] No connection for entity " << i << std::endl;
                        continue;
                    }

                    auto& conn = *connections[i];

                    // Process all outgoing packets
                    while (queue.has_outgoing()) {
                        component::packet pkt = queue.dequeue_outgoing();

                        if (!pkt.is_valid())
                            continue;

                        // Send packet via UDP
                        ssize_t bytes_sent = send_udp_packet(
                            socket_fd,
                            pkt.data.data(),
                            pkt.data.size(),
                            conn.ip_address,
                            conn.port
                        );

                        if (bytes_sent > 0) {
                            // Update statistics
                            if (i < stats.size() && stats[i]) {
                                stats[i]->on_packet_sent(bytes_sent);
                            }

                            #ifdef DEBUG_NETWORK
                            std::cout << "[Transport] Sent " << bytes_sent << " bytes to "
                                      << conn.get_address() << std::endl;
                            #endif
                        } else {
                            std::cerr << "[Transport] Failed to send packet to "
                                      << conn.get_address() << ": " << strerror(errno) << std::endl;
                        }
                    }
                }
            }

            void packet_receive_system(
                Registry& registry,
                sparse_array<component::net_packet_queue>& packet_queues,
                sparse_array<component::net_connection>& connections,
                sparse_array<component::net_packet_stats>& stats,
                int socket_fd
            ) {
                const size_t BUFFER_SIZE = 4096;
                uint8_t buffer[BUFFER_SIZE];

                // Receive all available packets (non-blocking)
                while (true) {
                    std::string sender_ip;
                    uint16_t sender_port;

                    ssize_t bytes_received = receive_udp_packet(
                        socket_fd,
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
                        packet_queues[connection_index]->enqueue_incoming(pkt);

                        // Update statistics
                        if (connection_index < stats.size() && stats[connection_index]) {
                            stats[connection_index]->on_packet_received(bytes_received);
                        }

                        // Reset connection timeout
                        if (connections[connection_index]) {
                            connections[connection_index]->reset_timeout();
                        }

                        #ifdef DEBUG_NETWORK
                        std::cout << "[Transport] Received " << bytes_received << " bytes from "
                                  << sender_ip << ":" << sender_port << std::endl;
                        #endif
                    }
                }
            }

            int create_udp_socket(uint16_t port, bool non_blocking) {
                // Create UDP socket
                int sockfd = socket(AF_INET, SOCK_DGRAM, 0);
                if (sockfd < 0) {
                    std::cerr << "[Transport] Failed to create socket: " << strerror(errno) << std::endl;
                    return -1;
                }

                // Set non-blocking mode
                if (non_blocking) {
                    int flags = fcntl(sockfd, F_GETFL, 0);
                    if (flags < 0 || fcntl(sockfd, F_SETFL, flags | O_NONBLOCK) < 0) {
                        std::cerr << "[Transport] Failed to set non-blocking: " << strerror(errno) << std::endl;
                        close(sockfd);
                        return -1;
                    }
                }

                // Bind socket if port specified
                if (port > 0) {
                    struct sockaddr_in addr;
                    std::memset(&addr, 0, sizeof(addr));
                    addr.sin_family = AF_INET;
                    addr.sin_addr.s_addr = INADDR_ANY;
                    addr.sin_port = htons(port);

                    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
                        std::cerr << "[Transport] Failed to bind to port " << port
                                  << ": " << strerror(errno) << std::endl;
                        close(sockfd);
                        return -1;
                    }

                    std::cout << "[Transport] Socket bound to port " << port << std::endl;
                }

                return sockfd;
            }

            void close_udp_socket(int socket_fd) {
                if (socket_fd >= 0) {
                    close(socket_fd);
                    std::cout << "[Transport] Socket closed" << std::endl;
                }
            }

            ssize_t send_udp_packet(
                int socket_fd,
                const uint8_t* data,
                size_t size,
                const std::string& ip_address,
                uint16_t port
            ) {
                struct sockaddr_in dest_addr;
                std::memset(&dest_addr, 0, sizeof(dest_addr));
                dest_addr.sin_family = AF_INET;
                dest_addr.sin_port = htons(port);

                if (inet_pton(AF_INET, ip_address.c_str(), &dest_addr.sin_addr) <= 0) {
                    std::cerr << "[Transport] Invalid IP address: " << ip_address << std::endl;
                    return -1;
                }

                ssize_t bytes_sent = sendto(
                    socket_fd,
                    data,
                    size,
                    0,
                    (struct sockaddr*)&dest_addr,
                    sizeof(dest_addr)
                );

                return bytes_sent;
            }

            ssize_t receive_udp_packet(
                int socket_fd,
                uint8_t* buffer,
                size_t buffer_size,
                std::string& sender_ip,
                uint16_t& sender_port
            ) {
                struct sockaddr_in sender_addr;
                socklen_t addr_len = sizeof(sender_addr);
                std::memset(&sender_addr, 0, sizeof(sender_addr));

                ssize_t bytes_received = recvfrom(
                    socket_fd,
                    buffer,
                    buffer_size,
                    0,
                    (struct sockaddr*)&sender_addr,
                    &addr_len
                );

                if (bytes_received > 0) {
                    // Extract sender info
                    char ip_str[INET_ADDRSTRLEN];
                    inet_ntop(AF_INET, &sender_addr.sin_addr, ip_str, INET_ADDRSTRLEN);
                    sender_ip = ip_str;
                    sender_port = ntohs(sender_addr.sin_port);
                }

                return bytes_received;
            }

        } // namespace system
    } // namespace engine
} // namespace rtype
