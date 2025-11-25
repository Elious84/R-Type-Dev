/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkTransportSystem - UDP packet transmission
*/

#ifndef NET_TRANSPORT_HPP_
#define NET_TRANSPORT_HPP_

#include "Registry.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
#include "net_packet_stats.hpp"
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Network Transport System
             *
             * @details Core networking system that handles:
             * - Sending/receiving UDP packets
             * - Managing network sockets
             * - Encoding/decoding binary messages
             * - Low-level packet transmission
             *
             * This system operates at the transport layer and provides
             * the foundation for all network communication.
             *
             * @param registry Reference to the ECS registry
             * @param packet_queues Sparse array of packet queue components
             * @param connections Sparse array of connection components
             * @param stats Sparse array of packet statistics components
             */
            void network_transport_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_queue>& packet_queues,
                rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_stats>& stats
            );

            /**
             * @brief Packet Send System
             *
             * @details Processes outgoing packet queue and sends packets via UDP.
             *
             * @param registry Reference to the ECS registry
             * @param packet_queues Sparse array of packet queue components
             * @param connections Sparse array of connection components
             * @param stats Sparse array of packet statistics components
             * @param socket_fd UDP socket file descriptor
             */
            void packet_send_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_queue>& packet_queues,
                rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_stats>& stats,
                int socket_fd
            );

            /**
             * @brief Packet Receive System
             *
             * @details Receives incoming UDP packets and adds them to packet queues.
             *
             * @param registry Reference to the ECS registry
             * @param packet_queues Sparse array of packet queue components
             * @param connections Sparse array of connection components
             * @param stats Sparse array of packet statistics components
             * @param socket_fd UDP socket file descriptor
             */
            void packet_receive_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_queue>& packet_queues,
                rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_stats>& stats,
                int socket_fd
            );

            /**
             * @brief Create UDP socket
             *
             * @details Creates and configures a UDP socket for network communication.
             *
             * @param port Port to bind to (0 for client, specific port for server)
             * @param non_blocking Set socket to non-blocking mode
             * @return Socket file descriptor or -1 on error
             */
            int create_udp_socket(uint16_t port = 0, bool non_blocking = true);

            /**
             * @brief Close UDP socket
             *
             * @param socket_fd Socket file descriptor to close
             */
            void close_udp_socket(int socket_fd);

            /**
             * @brief Send raw UDP packet
             *
             * @details Low-level UDP send function.
             *
             * @param socket_fd Socket file descriptor
             * @param data Data to send
             * @param size Size of data in bytes
             * @param ip_address Destination IP address
             * @param port Destination port
             * @return Number of bytes sent or -1 on error
             */
            ssize_t send_udp_packet(
                int socket_fd,
                const uint8_t* data,
                size_t size,
                const std::string& ip_address,
                uint16_t port
            );

            /**
             * @brief Receive raw UDP packet
             *
             * @details Low-level UDP receive function.
             *
             * @param socket_fd Socket file descriptor
             * @param buffer Buffer to store received data
             * @param buffer_size Size of buffer
             * @param sender_ip Output: sender's IP address
             * @param sender_port Output: sender's port
             * @return Number of bytes received or -1 on error
             */
            ssize_t receive_udp_packet(
                int socket_fd,
                uint8_t* buffer,
                size_t buffer_size,
                std::string& sender_ip,
                uint16_t& sender_port
            );
        }
    }
}

#endif /* !NET_TRANSPORT_HPP_ */
