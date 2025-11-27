/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for transform2d component
*/

#include <gtest/gtest.h>
#include "graph_transform.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for transform2d component tests
 */
class Transform2DTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Setup code if needed
    }

    void TearDown() override {
        // Cleanup code if needed
    }
};

/**
 * @brief Test default constructor
 */
TEST_F(Transform2DTest, DefaultConstructor) {
    transform2d transform;

    EXPECT_EQ(transform.position.x, 0.0f);
    EXPECT_EQ(transform.position.y, 0.0f);
    EXPECT_EQ(transform.rotation, 0.0f);
    EXPECT_EQ(transform.scale.x, 1.0f);
    EXPECT_EQ(transform.scale.y, 1.0f);
    EXPECT_EQ(transform.origin.x, 0.0f);
    EXPECT_EQ(transform.origin.y, 0.0f);
}

/**
 * @brief Test constructor with position
 */
TEST_F(Transform2DTest, PositionConstructor) {
    Vector2 pos{100.0f, 200.0f};
    transform2d transform(pos);

    EXPECT_EQ(transform.position.x, 100.0f);
    EXPECT_EQ(transform.position.y, 200.0f);
    EXPECT_EQ(transform.rotation, 0.0f);
    EXPECT_EQ(transform.scale.x, 1.0f);
    EXPECT_EQ(transform.scale.y, 1.0f);
}

/**
 * @brief Test constructor with position and rotation
 */
TEST_F(Transform2DTest, PositionRotationConstructor) {
    Vector2 pos{100.0f, 200.0f};
    float rot = 45.0f;
    transform2d transform(pos, rot);

    EXPECT_EQ(transform.position.x, 100.0f);
    EXPECT_EQ(transform.position.y, 200.0f);
    EXPECT_EQ(transform.rotation, 45.0f);
    EXPECT_EQ(transform.scale.x, 1.0f);
    EXPECT_EQ(transform.scale.y, 1.0f);
}

/**
 * @brief Test full constructor
 */
TEST_F(Transform2DTest, FullConstructor) {
    Vector2 pos{100.0f, 200.0f};
    float rot = 45.0f;
    Vector2 scale{2.0f, 3.0f};
    transform2d transform(pos, rot, scale);

    EXPECT_EQ(transform.position.x, 100.0f);
    EXPECT_EQ(transform.position.y, 200.0f);
    EXPECT_EQ(transform.rotation, 45.0f);
    EXPECT_EQ(transform.scale.x, 2.0f);
    EXPECT_EQ(transform.scale.y, 3.0f);
}

/**
 * @brief Test modifying transform values
 */
TEST_F(Transform2DTest, ModifyValues) {
    transform2d transform;

    transform.position = {50.0f, 75.0f};
    transform.rotation = 90.0f;
    transform.scale = {1.5f, 1.5f};
    transform.origin = {25.0f, 25.0f};

    EXPECT_EQ(transform.position.x, 50.0f);
    EXPECT_EQ(transform.position.y, 75.0f);
    EXPECT_EQ(transform.rotation, 90.0f);
    EXPECT_EQ(transform.scale.x, 1.5f);
    EXPECT_EQ(transform.scale.y, 1.5f);
    EXPECT_EQ(transform.origin.x, 25.0f);
    EXPECT_EQ(transform.origin.y, 25.0f);
}
