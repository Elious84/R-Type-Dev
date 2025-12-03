/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packet - Network packet structures
*/

#ifndef NET_PACKET_HPP_
#define NET_PACKET_HPP_

#include <cstdint>
#include <vector>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Network packet structure
             *
             * @details Represents a single network packet with header and payload.
             */
            struct packet {
                /**
                 * @brief Packet sequence number
                 */
                uint32_t sequence = 0;

                /**
                 * @brief Packet timestamp (milliseconds)
                 */
                uint64_t timestamp = 0;

                /**
                 * @brief Packet data payload
                 */
                std::vector<uint8_t> data;

                /**
                 * @brief Is this a reliable packet (needs ACK)
                 */
                bool reliable = false;

                /**
                 * @brief Number of retransmission attempts
                 */
                uint8_t retry_count = 0;
            };

            /**
             * @brief Packet Queue component
             *
             * @details Manages outgoing and incoming packet queues for an entity.
             *
             * @example
             * // Add packet to outgoing queue (done by a system)
             * auto& queue = registry.get_component<net_packet_queue>(connection);
             * queue.outgoing.push_back(packet);
             */
            struct net_packet_queue {
                /**
                 * @brief Outgoing packets queue
                 */
                std::vector<packet> outgoing;

                /**
                 * @brief Incoming packets queue
                 */
                std::vector<packet> incoming;

                /**
                 * @brief Maximum queue size
                 */
                size_t max_queue_size = 256;
            };
        }
    }
}

#endif /* !NET_PACKET_HPP_ */
