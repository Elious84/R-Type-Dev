/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkTransportSystem - UDP packet transmission with Asio
*/

#ifndef NET_TRANSPORT_HPP_
#define NET_TRANSPORT_HPP_

#include "Registry.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
// #include "net_packet_stats.hpp" // TODO: Create this component if needed
#include <asio.hpp>
#include <memory>

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief UDP Socket wrapper using Asio
             *
             * @details Encapsulates Asio UDP socket for network communication.
             * Provides async and sync send/receive operations.
             */
            class AsioUdpSocket {
            public:
                /**
                 * @brief Constructor
                 *
                 * @param io_context Asio io_context reference
                 * @param port Port to bind (0 for client, specific port for server)
                 */
                AsioUdpSocket(asio::io_context& io_context, uint16_t port = 0);

                /**
                 * @brief Destructor
                 */
                ~AsioUdpSocket();

                /**
                 * @brief Send UDP packet synchronously
                 *
                 * @param data Data to send
                 * @param size Size of data
                 * @param ip_address Destination IP
                 * @param port Destination port
                 * @return Number of bytes sent or -1 on error
                 */
                ssize_t send(const uint8_t* data, size_t size, const std::string& ip_address, uint16_t port);

                /**
                 * @brief Receive UDP packet synchronously (non-blocking)
                 *
                 * @param buffer Buffer to store received data
                 * @param buffer_size Size of buffer
                 * @param sender_ip Output: sender's IP address
                 * @param sender_port Output: sender's port
                 * @return Number of bytes received or -1 on error/no data
                 */
                ssize_t receive(uint8_t* buffer, size_t buffer_size, std::string& sender_ip, uint16_t& sender_port);

                /**
                 * @brief Check if socket is open
                 */
                bool is_open() const;

                /**
                 * @brief Close socket
                 */
                void close();

            private:
                asio::io_context& io_context_;
                asio::ip::udp::socket socket_;
            };

            /**
             * @brief Network Transport System
             *
             * @details Core networking system that handles:
             * - Sending/receiving UDP packets using Asio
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
             * @param socket UDP socket wrapper
             */
            void network_transport_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_queue>& packet_queues,
                rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_stats>& stats,
                AsioUdpSocket& socket
            );

            /**
             * @brief Packet Send System
             *
             * @details Processes outgoing packet queue and sends packets via UDP using Asio.
             *
             * @param registry Reference to the ECS registry
             * @param packet_queues Sparse array of packet queue components
             * @param connections Sparse array of connection components
             * @param stats Sparse array of packet statistics components
             * @param socket UDP socket wrapper
             */
            void packet_send_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_queue>& packet_queues,
                rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_stats>& stats,
                AsioUdpSocket& socket
            );

            /**
             * @brief Packet Receive System
             *
             * @details Receives incoming UDP packets using Asio and adds them to packet queues.
             *
             * @param registry Reference to the ECS registry
             * @param packet_queues Sparse array of packet queue components
             * @param connections Sparse array of connection components
             * @param stats Sparse array of packet statistics components
             * @param socket UDP socket wrapper
             */
            void packet_receive_system(
                rtype::engine::Registry& registry,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_queue>& packet_queues,
                rtype::engine::sparse_array<rtype::engine::component::net_connection>& connections,
                rtype::engine::sparse_array<rtype::engine::component::net_packet_stats>& stats,
                AsioUdpSocket& socket
            );

        } // namespace system
    } // namespace engine
} // namespace rtype

#endif /* !NET_TRANSPORT_HPP_ */
