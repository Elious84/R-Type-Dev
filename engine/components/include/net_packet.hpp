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

                /**
                 * @brief Check if packet is valid
                 *
                 * @return true if packet has data
                 * @return false otherwise
                 */
                inline bool is_valid() const {
                    return !data.empty();
                }

                /**
                 * @brief Get packet size in bytes
                 *
                 * @return Size of packet data
                 */
                inline size_t size() const {
                    return data.size();
                }

                /**
                 * @brief Check if packet needs retransmission
                 *
                 * @param max_retries Maximum retry count
                 * @return true if retry_count < max_retries
                 * @return false otherwise
                 */
                inline bool can_retry(uint8_t max_retries = 5) const {
                    return retry_count < max_retries;
                }

                /**
                 * @brief Increment retry counter
                 */
                inline void increment_retry() {
                    retry_count++;
                }
            };

            /**
             * @brief Packet Queue component
             *
             * @details Manages outgoing and incoming packet queues for an entity.
             *
             * @example
             * // Add packet to outgoing queue
             * auto& queue = registry.get_component<net_packet_queue>(connection);
             * queue.enqueue_outgoing(packet);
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

                /**
                 * @brief Enqueue outgoing packet
                 *
                 * @param pkt Packet to send
                 * @return true if enqueued successfully
                 * @return false if queue is full
                 */
                inline bool enqueue_outgoing(const packet& pkt) {
                    if (outgoing.size() >= max_queue_size)
                        return false;
                    outgoing.push_back(pkt);
                    return true;
                }

                /**
                 * @brief Enqueue incoming packet
                 *
                 * @param pkt Received packet
                 * @return true if enqueued successfully
                 * @return false if queue is full
                 */
                inline bool enqueue_incoming(const packet& pkt) {
                    if (incoming.size() >= max_queue_size)
                        return false;
                    incoming.push_back(pkt);
                    return true;
                }

                /**
                 * @brief Dequeue next outgoing packet
                 *
                 * @return Next packet to send (removed from queue)
                 */
                inline packet dequeue_outgoing() {
                    if (outgoing.empty())
                        return {};
                    packet pkt = outgoing.front();
                    outgoing.erase(outgoing.begin());
                    return pkt;
                }

                /**
                 * @brief Dequeue next incoming packet
                 *
                 * @return Next received packet (removed from queue)
                 */
                inline packet dequeue_incoming() {
                    if (incoming.empty())
                        return {};
                    packet pkt = incoming.front();
                    incoming.erase(incoming.begin());
                    return pkt;
                }

                /**
                 * @brief Check if outgoing queue has packets
                 *
                 * @return true if outgoing queue not empty
                 * @return false otherwise
                 */
                inline bool has_outgoing() const {
                    return !outgoing.empty();
                }

                /**
                 * @brief Check if incoming queue has packets
                 *
                 * @return true if incoming queue not empty
                 * @return false otherwise
                 */
                inline bool has_incoming() const {
                    return !incoming.empty();
                }

                /**
                 * @brief Get outgoing queue size
                 *
                 * @return Number of outgoing packets
                 */
                inline size_t outgoing_count() const {
                    return outgoing.size();
                }

                /**
                 * @brief Get incoming queue size
                 *
                 * @return Number of incoming packets
                 */
                inline size_t incoming_count() const {
                    return incoming.size();
                }

                /**
                 * @brief Clear all queues
                 */
                inline void clear() {
                    outgoing.clear();
                    incoming.clear();
                }

                /**
                 * @brief Check if queues are full
                 *
                 * @return true if either queue is at capacity
                 * @return false otherwise
                 */
                inline bool is_full() const {
                    return outgoing.size() >= max_queue_size
                           || incoming.size() >= max_queue_size;
                }
            };
        }
    }
}

#endif /* !NET_PACKET_HPP_ */
