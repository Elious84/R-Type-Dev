/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** test_serialization
*/

#include <gtest/gtest.h>
#include "Serialization.hpp"
#include "net_data_packets.hpp"

using namespace rtype::engine::network;

class SerializationTest : public ::testing::Test {
protected:
    Serialization serializer;

    void SetUp() override {
        // Initialize if needed
    }

    void TearDown() override {
        // Cleanup
    }
};

// ============================================================================
// Test Group 1: net_buffer_append() Tests
// ============================================================================

TEST_F(SerializationTest, NetBufferAppendUint8) {
    std::vector<uint8_t> buffer;
    uint8_t value = 42;

    serializer.net_buffer_append(buffer, value);

    ASSERT_EQ(buffer.size(), 1);
    EXPECT_EQ(buffer[0], 42);
}

TEST_F(SerializationTest, NetBufferAppendUint16) {
    std::vector<uint8_t> buffer;
    uint16_t value = 0x1234;

    serializer.net_buffer_append(buffer, value);

    ASSERT_EQ(buffer.size(), 2);
}

TEST_F(SerializationTest, NetBufferAppendUint32) {
    std::vector<uint8_t> buffer;
    uint32_t value = 0x12345678;

    serializer.net_buffer_append(buffer, value);

    ASSERT_EQ(buffer.size(), 4);
}

TEST_F(SerializationTest, NetBufferAppendUint64) {
    std::vector<uint8_t> buffer;
    uint64_t value = 0x123456789ABCDEF0;

    serializer.net_buffer_append(buffer, value);

    ASSERT_EQ(buffer.size(), 8);
}

TEST_F(SerializationTest, NetBufferAppendFloat) {
    std::vector<uint8_t> buffer;
    float value = 3.14159f;

    serializer.net_buffer_append(buffer, value);

    ASSERT_EQ(buffer.size(), sizeof(float));
}

TEST_F(SerializationTest, NetBufferAppendMultipleValues) {
    std::vector<uint8_t> buffer;

    serializer.net_buffer_append(buffer, uint8_t(1));
    serializer.net_buffer_append(buffer, uint16_t(256));
    serializer.net_buffer_append(buffer, uint32_t(65536));

    EXPECT_EQ(buffer.size(), 1 + 2 + 4);
}

// ============================================================================
// Test Group 2: net_buffer_read() Tests
// ============================================================================

TEST_F(SerializationTest, NetBufferReadUint8) {
    std::vector<uint8_t> buffer = {42};
    size_t index = 0;

    auto result = serializer.net_buffer_read<uint8_t>(buffer, index);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, 42);
    EXPECT_EQ(index, 1);
}

TEST_F(SerializationTest, NetBufferReadUint16) {
    std::vector<uint8_t> buffer;
    uint16_t original = 0x1234;
    serializer.net_buffer_append(buffer, original);

    size_t index = 0;
    auto result = serializer.net_buffer_read<uint16_t>(buffer, index);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(*result, original);
    EXPECT_EQ(index, 2);
}

TEST_F(SerializationTest, NetBufferReadFloat) {
    std::vector<uint8_t> buffer;
    float original = 3.14159f;
    serializer.net_buffer_append(buffer, original);

    size_t index = 0;
    auto result = serializer.net_buffer_read<float>(buffer, index);

    ASSERT_TRUE(result.has_value());
    EXPECT_FLOAT_EQ(*result, original);
}

TEST_F(SerializationTest, NetBufferReadOutOfRange) {
    std::vector<uint8_t> buffer = {1, 2, 3};
    size_t index = 2;  // Only 1 byte left, but trying to read uint32_t

    auto result = serializer.net_buffer_read<uint32_t>(buffer, index);

    EXPECT_FALSE(result.has_value());
    EXPECT_EQ(index, buffer.size());  // Should be set to buffer size
}

TEST_F(SerializationTest, NetBufferReadSequential) {
    std::vector<uint8_t> buffer;
    serializer.net_buffer_append(buffer, uint8_t(10));
    serializer.net_buffer_append(buffer, uint16_t(20));
    serializer.net_buffer_append(buffer, uint32_t(30));

    size_t index = 0;
    auto val1 = serializer.net_buffer_read<uint8_t>(buffer, index);
    auto val2 = serializer.net_buffer_read<uint16_t>(buffer, index);
    auto val3 = serializer.net_buffer_read<uint32_t>(buffer, index);

    ASSERT_TRUE(val1.has_value());
    ASSERT_TRUE(val2.has_value());
    ASSERT_TRUE(val3.has_value());
    EXPECT_EQ(*val1, 10);
    EXPECT_EQ(*val2, 20);
    EXPECT_EQ(*val3, 30);
    EXPECT_EQ(index, 1 + 2 + 4);
}

// ============================================================================
// Test Group 3: serialize() Tests
// ============================================================================

TEST_F(SerializationTest, SerializePingPacket) {
    ping_packet_t packet;

    auto buffer = serializer.serialize(packet);

    ASSERT_EQ(buffer.size(), sizeof(ping_packet_t));
    EXPECT_EQ(buffer[0], OpCode::PING);
}

TEST_F(SerializationTest, SerializeConnectPacket) {
    connect_packet_t packet;

    auto buffer = serializer.serialize(packet);

    ASSERT_EQ(buffer.size(), sizeof(connect_packet_t));
    EXPECT_EQ(buffer[0], OpCode::CONNECT);
}

TEST_F(SerializationTest, SerializeAcceptPacket) {
    accept_packet_t packet;
    packet.client_id = 5;

    auto buffer = serializer.serialize(packet);

    ASSERT_EQ(buffer.size(), sizeof(accept_packet_t));
    EXPECT_EQ(buffer[0], OpCode::ACCEPT);
    EXPECT_EQ(buffer[1], 5);
}

TEST_F(SerializationTest, SerializeDenyPacket) {
    deny_packet_t packet;
    packet.reason = Reason::FULL;

    auto buffer = serializer.serialize(packet);

    ASSERT_EQ(buffer.size(), sizeof(deny_packet_t));
    EXPECT_EQ(buffer[0], OpCode::DENY);
}

TEST_F(SerializationTest, SerializeInputPacket) {
    input_packet_t packet;
    packet.input = 0xABCD;

    auto buffer = serializer.serialize(packet);

    ASSERT_EQ(buffer.size(), sizeof(input_packet_t));
    EXPECT_EQ(buffer[0], OpCode::INPUT);
}

TEST_F(SerializationTest, SerializeEntityDestroyPacket) {
    entity_destroy_packet_t packet;
    packet.entity_id = 0x123456789ABCDEF0;

    auto buffer = serializer.serialize(packet);

    ASSERT_EQ(buffer.size(), sizeof(entity_destroy_packet_t));
    EXPECT_EQ(buffer[0], OpCode::ENTITY_DESTROY);
}

// ============================================================================
// Test Group 4: deserialize() Tests
// ============================================================================

TEST_F(SerializationTest, DeserializePingPacket) {
    std::vector<uint8_t> buffer = {OpCode::PING};

    auto result = serializer.deserialize<ping_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, OpCode::PING);
}

TEST_F(SerializationTest, DeserializeAcceptPacket) {
    std::vector<uint8_t> buffer = {OpCode::ACCEPT, 7};

    auto result = serializer.deserialize<accept_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, OpCode::ACCEPT);
    EXPECT_EQ(result->client_id, 7);
}

TEST_F(SerializationTest, DeserializeInputPacket) {
    input_packet_t original;
    original.input = 0x1234;

    auto buffer = serializer.serialize(original);
    auto result = serializer.deserialize<input_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, OpCode::INPUT);
    EXPECT_EQ(result->input, 0x1234);
}

TEST_F(SerializationTest, DeserializeIncompletePacket) {
    std::vector<uint8_t> buffer = {OpCode::ACCEPT};  // Missing client_id

    auto result = serializer.deserialize<accept_packet_t>(buffer);

    EXPECT_FALSE(result.has_value());
}

TEST_F(SerializationTest, DeserializeEmptyBuffer) {
    std::vector<uint8_t> buffer;

    auto result = serializer.deserialize<ping_packet_t>(buffer);

    EXPECT_FALSE(result.has_value());
}

// ============================================================================
// Test Group 5: Round-trip Tests
// ============================================================================

TEST_F(SerializationTest, RoundTripPingPacket) {
    ping_packet_t original;

    auto buffer = serializer.serialize(original);
    auto result = serializer.deserialize<ping_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, original.opcode);
}

TEST_F(SerializationTest, RoundTripAcceptPacket) {
    accept_packet_t original;
    original.client_id = 123;

    auto buffer = serializer.serialize(original);
    auto result = serializer.deserialize<accept_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, original.opcode);
    EXPECT_EQ(result->client_id, original.client_id);
}

TEST_F(SerializationTest, RoundTripEntityDestroyPacket) {
    entity_destroy_packet_t original;
    original.entity_id = 0x123456789ABCDEF0;

    auto buffer = serializer.serialize(original);
    auto result = serializer.deserialize<entity_destroy_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, original.opcode);
    EXPECT_EQ(result->entity_id, original.entity_id);
}

TEST_F(SerializationTest, RoundTripDenyPacket) {
    deny_packet_t original;
    original.reason = Reason::CHEATER;

    auto buffer = serializer.serialize(original);
    auto result = serializer.deserialize<deny_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, original.opcode);
    EXPECT_EQ(result->reason, original.reason);
}

TEST_F(SerializationTest, RoundTripKickPacket) {
    kick_packet_t original;
    original.client_id = 42;
    original.reason = Reason::INACTIVE;

    auto buffer = serializer.serialize(original);
    auto result = serializer.deserialize<kick_packet_t>(buffer);

    ASSERT_TRUE(result.has_value());
    EXPECT_EQ(result->opcode, original.opcode);
    EXPECT_EQ(result->client_id, original.client_id);
    EXPECT_EQ(result->reason, original.reason);
}

// ============================================================================
// Test Group 6: Integration Tests with Existing Usage
// ============================================================================

TEST_F(SerializationTest, AppendAndReadRoundTrip) {
    std::vector<uint8_t> buffer;

    // Append Header-like structure
    uint32_t group_id = 12345;
    uint16_t order = 1;
    uint16_t expected = 5;
    uint16_t payload_size = 100;

    serializer.net_buffer_append(buffer, group_id);
    serializer.net_buffer_append(buffer, order);
    serializer.net_buffer_append(buffer, expected);
    serializer.net_buffer_append(buffer, payload_size);

    // Read back
    size_t index = 0;
    auto read_group_id = serializer.net_buffer_read<uint32_t>(buffer, index);
    auto read_order = serializer.net_buffer_read<uint16_t>(buffer, index);
    auto read_expected = serializer.net_buffer_read<uint16_t>(buffer, index);
    auto read_payload_size = serializer.net_buffer_read<uint16_t>(buffer, index);

    ASSERT_TRUE(read_group_id.has_value());
    ASSERT_TRUE(read_order.has_value());
    ASSERT_TRUE(read_expected.has_value());
    ASSERT_TRUE(read_payload_size.has_value());

    EXPECT_EQ(*read_group_id, group_id);
    EXPECT_EQ(*read_order, order);
    EXPECT_EQ(*read_expected, expected);
    EXPECT_EQ(*read_payload_size, payload_size);
}

TEST_F(SerializationTest, ComponentSerializationPattern) {
    std::vector<uint8_t> buffer;
    uint8_t component_id = 5;
    float x = 10.5f;
    float y = 20.3f;

    buffer.push_back(component_id);
    serializer.net_buffer_append(buffer, x);
    serializer.net_buffer_append(buffer, y);

    size_t index = 0;
    auto read_component_id = serializer.net_buffer_read<uint8_t>(buffer, index);
    auto read_x = serializer.net_buffer_read<float>(buffer, index);
    auto read_y = serializer.net_buffer_read<float>(buffer, index);

    ASSERT_TRUE(read_component_id.has_value());
    ASSERT_TRUE(read_x.has_value());
    ASSERT_TRUE(read_y.has_value());

    EXPECT_EQ(*read_component_id, component_id);
    EXPECT_FLOAT_EQ(*read_x, x);
    EXPECT_FLOAT_EQ(*read_y, y);
}
