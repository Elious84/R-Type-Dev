/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network systems unit tests
*/

#include <gtest/gtest.h>
#include "Registry.hpp"
#include "net_transport.hpp"
#include "net_packet.hpp"
#include "net_connection.hpp"
#include "net_network_input.hpp"
#include "net_transform.hpp"
#include <thread>
#include <chrono>

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

class NetworkSystemTest : public ::testing::Test {
protected:
    Registry registry;

    void SetUp() override {
        // Setup registry with network components
        registry.register_component<net_packet_queue>();
        registry.register_component<net_connection>();
        registry.register_component<net_network_input>();
        registry.register_component<net_transform>();
    }
};

// ==================== UDP Socket Tests ====================

TEST_F(NetworkSystemTest, CreateUDPSocket) {
    int sockfd = create_udp_socket(0, true);
    EXPECT_GE(sockfd, 0);
    close_udp_socket(sockfd);
}

TEST_F(NetworkSystemTest, CreateUDPSocketWithPort) {
    int sockfd = create_udp_socket(4243, true);
    EXPECT_GE(sockfd, 0);
    close_udp_socket(sockfd);
}

// ==================== Packet Queue Tests ====================

TEST_F(NetworkSystemTest, PacketQueueCreation) {
    Entity entity = registry.spawn_entity();
    registry.add_component<net_packet_queue>(entity, {});

    auto& queue_array = registry.get_components<net_packet_queue>();
    EXPECT_TRUE(queue_array[entity].has_value());
}

TEST_F(NetworkSystemTest, AddPacketToQueue) {
    Entity entity = registry.spawn_entity();
    registry.add_component<net_packet_queue>(entity, {});

    auto& queue_array = registry.get_components<net_packet_queue>();
    auto& queue = *queue_array[entity];

    packet pkt;
    pkt.sequence = 1;
    pkt.data = {1, 2, 3, 4};

    queue.outgoing.push_back(pkt);
    EXPECT_EQ(queue.outgoing.size(), 1);
}

// ==================== Connection Tests ====================

TEST_F(NetworkSystemTest, ConnectionCreation) {
    Entity entity = registry.spawn_entity();
    net_connection conn;
    conn.ip_address = "127.0.0.1";
    conn.port = 4242;
    conn.state = connection_state::CONNECTED;

    registry.add_component<net_connection>(entity, conn);

    auto& conn_array = registry.get_components<net_connection>();
    EXPECT_TRUE(conn_array[entity].has_value());
    EXPECT_EQ(conn_array[entity]->ip_address, "127.0.0.1");
}

TEST_F(NetworkSystemTest, ConnectionTimeout) {
    Entity entity = registry.spawn_entity();
    net_connection conn;
    conn.timeout_timer = 0.0f;
    conn.timeout_threshold = 1.0f;

    registry.add_component<net_connection>(entity, conn);

    auto& conn_array = registry.get_components<net_connection>();
    auto& my_conn = *conn_array[entity];

    // Simulate timeout
    my_conn.timeout_timer += 0.5f;
    EXPECT_LT(my_conn.timeout_timer, my_conn.timeout_threshold);

    my_conn.timeout_timer += 0.6f;
    EXPECT_GE(my_conn.timeout_timer, my_conn.timeout_threshold);
}

// ==================== Network Input Tests ====================

TEST_F(NetworkSystemTest, NetworkInputCreation) {
    Entity entity = registry.spawn_entity();
    net_network_input input;
    input.sequence_number = 1;
    input.timestamp = 1000;

    registry.add_component<net_network_input>(entity, input);

    auto& input_array = registry.get_components<net_network_input>();
    EXPECT_TRUE(input_array[entity].has_value());
    EXPECT_EQ(input_array[entity]->sequence_number, 1);
}

TEST_F(NetworkSystemTest, InputSequencing) {
    Entity entity = registry.spawn_entity();

    for (uint32_t i = 1; i <= 5; i++) {
        net_network_input input;
        input.sequence_number = i;
        input.timestamp = 1000 + i * 16;

        registry.add_component<net_network_input>(entity, input);

        auto& input_array = registry.get_components<net_network_input>();
        EXPECT_EQ(input_array[entity]->sequence_number, i);
    }
}

// ==================== Transform Synchronization Tests ====================

TEST_F(NetworkSystemTest, TransformSynchronization) {
    Entity entity = registry.spawn_entity();
    net_transform transform;
    transform.pos = {100.0f, 200.0f};
    transform.vel = {10.0f, 20.0f};
    transform.is_dirty = false;

    registry.add_component<net_transform>(entity, transform);

    auto& transform_array = registry.get_components<net_transform>();
    auto& my_transform = *transform_array[entity];

    // Simulate movement
    my_transform.pos.x += my_transform.vel.x * 0.016f;
    my_transform.pos.y += my_transform.vel.y * 0.016f;
    my_transform.is_dirty = true;

    EXPECT_TRUE(my_transform.is_dirty);
    EXPECT_GT(my_transform.pos.x, 100.0f);
}

// ==================== Integration Tests ====================

TEST_F(NetworkSystemTest, ClientServerSetup) {
    // Create server entity
    Entity server = registry.spawn_entity();
    net_connection server_conn;
    server_conn.ip_address = "127.0.0.1";
    server_conn.port = 4242;
    server_conn.state = connection_state::CONNECTED;
    registry.add_component<net_connection>(server, server_conn);
    registry.add_component<net_packet_queue>(server, {});

    // Create client entity
    Entity client = registry.spawn_entity();
    net_connection client_conn;
    client_conn.ip_address = "127.0.0.1";
    client_conn.port = 4243;
    client_conn.state = connection_state::CONNECTED;
    registry.add_component<net_connection>(client, client_conn);
    registry.add_component<net_packet_queue>(client, {});

    auto& conn_array = registry.get_components<net_connection>();
    EXPECT_EQ(conn_array[server]->port, 4242);
    EXPECT_EQ(conn_array[client]->port, 4243);
}

TEST_F(NetworkSystemTest, PacketSendReceiveFlow) {
    // Setup entities
    Entity sender = registry.spawn_entity();
    Entity receiver = registry.spawn_entity();

    registry.add_component<net_packet_queue>(sender, {});
    registry.add_component<net_packet_queue>(receiver, {});

    net_connection sender_conn;
    sender_conn.ip_address = "127.0.0.1";
    sender_conn.port = 5000;
    registry.add_component<net_connection>(sender, sender_conn);

    net_connection receiver_conn;
    receiver_conn.ip_address = "127.0.0.1";
    receiver_conn.port = 5001;
    registry.add_component<net_connection>(receiver, receiver_conn);

    // Create a packet
    packet pkt;
    pkt.sequence = 1;
    pkt.timestamp = 1000;
    pkt.data = {0x01, 0x02, 0x03, 0x04};

    auto& queue_array = registry.get_components<net_packet_queue>();
    queue_array[sender]->outgoing.push_back(pkt);

    EXPECT_EQ(queue_array[sender]->outgoing.size(), 1);

    // Simulate packet transfer
    packet received_pkt = queue_array[sender]->outgoing.front();
    queue_array[sender]->outgoing.erase(queue_array[sender]->outgoing.begin());
    queue_array[receiver]->incoming.push_back(received_pkt);

    EXPECT_EQ(queue_array[sender]->outgoing.size(), 0);
    EXPECT_EQ(queue_array[receiver]->incoming.size(), 1);
    EXPECT_EQ(queue_array[receiver]->incoming.front().sequence, 1);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
