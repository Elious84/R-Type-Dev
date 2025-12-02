/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Network components unit tests
*/

#include <gtest/gtest.h>
#include "net_network_input.hpp"
#include "net_interpolation_state.hpp"
#include "net_clientowner.hpp"
#include "net_connection.hpp"
#include "net_input_buffer.hpp"
#include "net_predicted_state.hpp"
#include "net_networkId.hpp"
#include "net_timestamp.hpp"
#include "net_packet.hpp"
#include "net_transform.hpp"

using namespace rtype::engine::component;

// ==================== net_network_input Tests ====================

TEST(NetworkInputTest, InitialState) {
    net_network_input input;
    EXPECT_EQ(input.sequence_number, 0);
    EXPECT_EQ(input.timestamp, 0);
    EXPECT_EQ(input.state.flags, 0);
    EXPECT_FALSE(input.acknowledged);
}

TEST(NetworkInputTest, SetInputFlags) {
    net_network_input input;
    input.state.flags |= input_state::UP;
    input.state.flags |= input_state::FIRE;

    EXPECT_TRUE(input.state.flags & input_state::UP);
    EXPECT_TRUE(input.state.flags & input_state::FIRE);
    EXPECT_FALSE(input.state.flags & input_state::DOWN);
}

TEST(NetworkInputTest, AnalogInput) {
    net_network_input input;
    input.state.analog_x = 0.5f;
    input.state.analog_y = -0.75f;

    EXPECT_FLOAT_EQ(input.state.analog_x, 0.5f);
    EXPECT_FLOAT_EQ(input.state.analog_y, -0.75f);
}

TEST(NetworkInputTest, Acknowledgement) {
    net_network_input input;
    input.sequence_number = 42;
    input.timestamp = 1000;
    input.acknowledged = false;

    // Simulate acknowledgement
    input.acknowledged = true;
    EXPECT_TRUE(input.acknowledged);
}

// ==================== net_interpolation_state Tests ====================

TEST(InterpolationStateTest, InitialState) {
    net_interpolation_state interp;
    EXPECT_FLOAT_EQ(interp.from.x, 0.0f);
    EXPECT_FLOAT_EQ(interp.from.y, 0.0f);
    EXPECT_FLOAT_EQ(interp.to.x, 0.0f);
    EXPECT_FLOAT_EQ(interp.to.y, 0.0f);
    EXPECT_FLOAT_EQ(interp.interpolation_time, 0.0f);
    EXPECT_FLOAT_EQ(interp.current_time, 0.0f);
}

TEST(InterpolationStateTest, SetupInterpolation) {
    net_interpolation_state interp;
    interp.from = {10.0f, 20.0f};
    interp.to = {30.0f, 40.0f};
    interp.interpolation_time = 0.1f;
    interp.current_time = 0.0f;

    EXPECT_FLOAT_EQ(interp.from.x, 10.0f);
    EXPECT_FLOAT_EQ(interp.to.x, 30.0f);
}

TEST(InterpolationStateTest, UpdateTime) {
    net_interpolation_state interp;
    interp.interpolation_time = 1.0f;
    interp.current_time = 0.0f;

    // Simulate update
    interp.current_time += 0.016f; // 16ms frame
    EXPECT_FLOAT_EQ(interp.current_time, 0.016f);
}

// ==================== net_client_owner Tests ====================

TEST(ClientOwnerTest, InitialState) {
    net_client_owner owner;
    EXPECT_EQ(owner.client_id, 0);
    EXPECT_FALSE(owner.has_authority);
    EXPECT_TRUE(owner.input_enabled);
}

TEST(ClientOwnerTest, SetOwnership) {
    net_client_owner owner;
    owner.client_id = 42;
    owner.has_authority = true;

    EXPECT_EQ(owner.client_id, 42);
    EXPECT_TRUE(owner.has_authority);
}

TEST(ClientOwnerTest, DisableInput) {
    net_client_owner owner;
    owner.input_enabled = true;

    // Disable input
    owner.input_enabled = false;
    EXPECT_FALSE(owner.input_enabled);
}

// ==================== net_connection Tests ====================

TEST(ConnectionTest, InitialState) {
    net_connection conn;
    EXPECT_EQ(conn.ip_address, "0.0.0.0");
    EXPECT_EQ(conn.port, 0);
    EXPECT_EQ(conn.state, connection_state::DISCONNECTED);
    EXPECT_FLOAT_EQ(conn.timeout_timer, 0.0f);
}

TEST(ConnectionTest, SetConnection) {
    net_connection conn;
    conn.ip_address = "127.0.0.1";
    conn.port = 4242;
    conn.state = connection_state::CONNECTED;

    EXPECT_EQ(conn.ip_address, "127.0.0.1");
    EXPECT_EQ(conn.port, 4242);
    EXPECT_EQ(conn.state, connection_state::CONNECTED);
}

TEST(ConnectionTest, TimeoutTracking) {
    net_connection conn;
    conn.timeout_timer = 0.0f;
    conn.timeout_threshold = 10.0f;

    // Simulate time passing
    conn.timeout_timer += 5.0f;
    EXPECT_FLOAT_EQ(conn.timeout_timer, 5.0f);
    EXPECT_LT(conn.timeout_timer, conn.timeout_threshold);

    conn.timeout_timer += 6.0f;
    EXPECT_GE(conn.timeout_timer, conn.timeout_threshold);
}

// ==================== net_input_buffer Tests ====================

TEST(InputBufferTest, InitialState) {
    net_input_buffer buffer;
    EXPECT_TRUE(buffer.pending_inputs.empty());
    EXPECT_TRUE(buffer.history.empty());
    EXPECT_EQ(buffer.max_history_size, 128);
}

TEST(InputBufferTest, AddPendingInput) {
    net_input_buffer buffer;
    net_network_input input;
    input.sequence_number = 1;

    buffer.pending_inputs.push(input);
    EXPECT_FALSE(buffer.pending_inputs.empty());
    EXPECT_EQ(buffer.pending_inputs.size(), 1);
}

TEST(InputBufferTest, AddToHistory) {
    net_input_buffer buffer;
    net_network_input input;
    input.sequence_number = 1;

    buffer.history.push_back(input);
    EXPECT_EQ(buffer.history.size(), 1);
}

// ==================== net_predicted_state Tests ====================

TEST(PredictedStateTest, InitialState) {
    net_predicted_state predicted;
    EXPECT_FLOAT_EQ(predicted.predicted_position.x, 0.0f);
    EXPECT_FLOAT_EQ(predicted.predicted_position.y, 0.0f);
    EXPECT_EQ(predicted.prediction_tick, 0);
}

TEST(PredictedStateTest, UpdatePrediction) {
    net_predicted_state predicted;
    predicted.predicted_position = {100.0f, 200.0f};
    predicted.prediction_tick = 42;

    EXPECT_FLOAT_EQ(predicted.predicted_position.x, 100.0f);
    EXPECT_EQ(predicted.prediction_tick, 42);
}

// ==================== net_network_id Tests ====================

TEST(NetworkIdTest, InitialState) {
    net_network_id net_id;
    EXPECT_EQ(net_id.id, 0);
    EXPECT_TRUE(net_id.server_owned);
}

TEST(NetworkIdTest, SetNetworkId) {
    net_network_id net_id;
    net_id.id = 1000;
    net_id.server_owned = false;

    EXPECT_EQ(net_id.id, 1000);
    EXPECT_FALSE(net_id.server_owned);
}

TEST(NetworkIdTest, Validation) {
    net_network_id net_id;
    net_id.id = 0;
    EXPECT_EQ(net_id.id, 0); // Invalid

    net_id.id = 1;
    EXPECT_NE(net_id.id, 0); // Valid
}

// ==================== net_timestamp Tests ====================

TEST(TimestampTest, InitialState) {
    net_timestamp ts;
    EXPECT_EQ(ts.last_update, 0);
    EXPECT_EQ(ts.tick, 0);
}

TEST(TimestampTest, UpdateTimestamp) {
    net_timestamp ts;
    ts.last_update = 1000;
    ts.tick = 10;

    // Simulate update
    ts.last_update = 1100;
    ts.tick++;

    EXPECT_EQ(ts.last_update, 1100);
    EXPECT_EQ(ts.tick, 11);
}

// ==================== packet Tests ====================

TEST(PacketTest, InitialState) {
    packet pkt;
    EXPECT_EQ(pkt.sequence, 0);
    EXPECT_EQ(pkt.timestamp, 0);
    EXPECT_TRUE(pkt.data.empty());
    EXPECT_FALSE(pkt.reliable);
    EXPECT_EQ(pkt.retry_count, 0);
}

TEST(PacketTest, SetPacketData) {
    packet pkt;
    pkt.sequence = 42;
    pkt.timestamp = 1000;
    pkt.data = {1, 2, 3, 4, 5};
    pkt.reliable = true;

    EXPECT_EQ(pkt.sequence, 42);
    EXPECT_EQ(pkt.data.size(), 5);
    EXPECT_TRUE(pkt.reliable);
}

TEST(PacketTest, RetryCount) {
    packet pkt;
    pkt.retry_count = 0;

    pkt.retry_count++;
    EXPECT_EQ(pkt.retry_count, 1);

    pkt.retry_count++;
    EXPECT_EQ(pkt.retry_count, 2);
}

// ==================== net_packet_queue Tests ====================

TEST(PacketQueueTest, InitialState) {
    net_packet_queue queue;
    EXPECT_TRUE(queue.outgoing.empty());
    EXPECT_TRUE(queue.incoming.empty());
    EXPECT_EQ(queue.max_queue_size, 256);
}

TEST(PacketQueueTest, EnqueueOutgoing) {
    net_packet_queue queue;
    packet pkt;
    pkt.sequence = 1;

    queue.outgoing.push_back(pkt);
    EXPECT_EQ(queue.outgoing.size(), 1);
}

TEST(PacketQueueTest, EnqueueIncoming) {
    net_packet_queue queue;
    packet pkt;
    pkt.sequence = 1;

    queue.incoming.push_back(pkt);
    EXPECT_EQ(queue.incoming.size(), 1);
}

// ==================== net_transform Tests ====================

TEST(TransformTest, InitialState) {
    net_transform transform;
    EXPECT_FLOAT_EQ(transform.pos.x, 0.0f);
    EXPECT_FLOAT_EQ(transform.pos.y, 0.0f);
    EXPECT_FLOAT_EQ(transform.vel.x, 0.0f);
    EXPECT_FLOAT_EQ(transform.vel.y, 0.0f);
    EXPECT_FLOAT_EQ(transform.rotation, 0.0f);
    EXPECT_FALSE(transform.is_dirty);
}

TEST(TransformTest, SetTransform) {
    net_transform transform;
    transform.pos = {100.0f, 200.0f};
    transform.vel = {10.0f, 20.0f};
    transform.rotation = 45.0f;
    transform.is_dirty = true;

    EXPECT_FLOAT_EQ(transform.pos.x, 100.0f);
    EXPECT_FLOAT_EQ(transform.vel.x, 10.0f);
    EXPECT_FLOAT_EQ(transform.rotation, 45.0f);
    EXPECT_TRUE(transform.is_dirty);
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}
