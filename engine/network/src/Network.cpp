/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network
*/

#include "Network.hpp"

rtype::engine::network::Network::Network(boost::asio::io_context &io) :
    _io(io),
    _socket(io, boost::asio::ip::udp::endpoint(boost::asio::ip::udp::v4(), 0)),
    _packet_id(1) {
    this->_socket.non_blocking(true);
}

void rtype::engine::network::Network::send(const std::vector<uint8_t> &data, const std::string &ip, const uint16_t &port) {
    boost::asio::ip::udp::endpoint dest(boost::asio::ip::address::from_string(ip), port);
    boost::system::error_code ec;
    std::vector<std::vector<uint8_t>> fragments = this->split_packet(data);

    for (const std::vector<uint8_t> &fragment : fragments) {
        this->_socket.send_to(boost::asio::buffer(fragment), dest, 0, ec);
    }
}

void rtype::engine::network::Network::raw_send(const std::vector<uint8_t> &data, const std::string &ip, const uint16_t &port) {
    boost::asio::ip::udp::endpoint dest(boost::asio::ip::address::from_string(ip), port);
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

        this->add_fragment(data, sender.address().to_string(), sender.port());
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

std::vector<std::vector<uint8_t>> rtype::engine::network::Network::split_packet(const std::vector<uint8_t> &packet) {
    const size_t total_size = packet.size();
    const uint16_t fragment_count = (total_size + PAYLOAD_SIZE - 1) / PAYLOAD_SIZE;
    std::vector<std::vector<uint8_t>> fragments;

    fragments.reserve(fragment_count);
    for (uint16_t i = 0; i < fragment_count; i++) {
        const size_t offset = i * PAYLOAD_SIZE;
        const size_t payload_size = std::min(PAYLOAD_SIZE, total_size - offset);
        const Header header{this->_packet_id, i, fragment_count, static_cast<uint16_t>(payload_size)};
        std::vector<uint8_t> fragment;

        fragment.reserve(HEADER_SIZE + payload_size);
        this->_ser.net_buffer_append(fragment, header);
        fragment.insert(fragment.end(), packet.begin() + offset, packet.begin() + offset + payload_size);
        fragments.push_back(std::move(fragment));
    }
    this->_packet_id++;
    return fragments;
}

void rtype::engine::network::Network::add_fragment(const std::vector<uint8_t> &fragment, const std::string &ip, const uint16_t &port) {
    size_t i = 0;
    std::optional<uint32_t> group_id = this->_ser.net_buffer_read<uint32_t>(fragment, i);
    std::optional<uint16_t> order = this->_ser.net_buffer_read<uint16_t>(fragment, i);
    std::optional<uint16_t> expected = this->_ser.net_buffer_read<uint16_t>(fragment, i);
    std::optional<uint16_t> payload_size = this->_ser.net_buffer_read<uint16_t>(fragment, i);

    if (!group_id || !order || !expected || !payload_size) {
        return;
    }
    if (*order >= *expected) {
        return;
    }
    if (i + *payload_size > fragment.size()) {
        return;
    }

    PacketKey key{*group_id, ip, port};

    // First packet of the group received -> create group.
    if (this->_packets_map.find(key) == this->_packets_map.end()) {
        // Group allocation.
        this->_packets_map[key].fragments.resize(*expected);
        this->_packets_map[key].expected = *expected;
        this->_packets_map[key].received = 0;
        this->_packets_map[key].first_seen = std::chrono::steady_clock::now();
    }

    // Add fragment to its corresponding group.
    FragmentedPacket &group_packet = this->_packets_map[key];

    if (group_packet.expected != *expected) {
        return;
    }
    // Already received fragment.
    if (!group_packet.fragments[*order].empty()) {
        return;
    }
    group_packet.fragments[*order].assign(fragment.begin() + i, fragment.begin() + i + *payload_size);
    group_packet.received++;

    // Check if fragments could be assembled to make a packet.
    const bool complete = group_packet.received == group_packet.expected;
    const bool timeout = std::chrono::steady_clock::now() - group_packet.first_seen > std::chrono::seconds(1);

    if (!complete && !timeout) {
        return;
    }
    this->assemble_fragments(*group_id, ip, port);
}

void rtype::engine::network::Network::assemble_fragments(const uint32_t &group_id, const std::string &ip, const uint16_t &port) {
    std::vector<uint8_t> packet;
    PacketKey key{group_id, ip, port};
    FragmentedPacket &group_packet = this->_packets_map[key];

    // Assemble fragments into a single packet.
    for (const std::vector<uint8_t> &fragment : group_packet.fragments) {
        packet += fragment;
    }
    {
        std::lock_guard<std::mutex> lock(this->_queueMutex);

        this->_packetQueue.emplace(std::move(packet), ip, port);
    }
    this->_packets_map.erase(key);
}
