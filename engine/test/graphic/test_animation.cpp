/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for animation components
*/

#include <gtest/gtest.h>
#include "graph_animation.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for animation component tests
 */
class AnimationTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
};

/**
 * @brief Test rotation_speed default constructor
 */
TEST_F(AnimationTest, RotationSpeedDefaultConstructor) {
    rotation_speed rs;

    EXPECT_FLOAT_EQ(rs.degreesPerSecond, 90.0f);
}

/**
 * @brief Test rotation_speed with custom value
 */
TEST_F(AnimationTest, RotationSpeedCustomValue) {
    rotation_speed rs(180.0f);

    EXPECT_FLOAT_EQ(rs.degreesPerSecond, 180.0f);
}

/**
 * @brief Test rotation_speed negative value (counter-clockwise)
 */
TEST_F(AnimationTest, RotationSpeedNegative) {
    rotation_speed rs(-90.0f);

    EXPECT_FLOAT_EQ(rs.degreesPerSecond, -90.0f);
}

/**
 * @brief Test bobbing default constructor
 */
TEST_F(AnimationTest, BobbingDefaultConstructor) {
    bobbing b;

    EXPECT_FLOAT_EQ(b.amplitude, 10.0f);
    EXPECT_FLOAT_EQ(b.frequency, 2.0f);
    EXPECT_FLOAT_EQ(b.timer, 0.0f);
    EXPECT_FALSE(b.initialized);
}

/**
 * @brief Test bobbing with custom parameters
 */
TEST_F(AnimationTest, BobbingCustomParameters) {
    bobbing b(20.0f, 3.0f);

    EXPECT_FLOAT_EQ(b.amplitude, 20.0f);
    EXPECT_FLOAT_EQ(b.frequency, 3.0f);
    EXPECT_FLOAT_EQ(b.timer, 0.0f);
}

/**
 * @brief Test scrolling_background default constructor
 */
TEST_F(AnimationTest, ScrollingBackgroundDefaultConstructor) {
    scrolling_background sb;

    EXPECT_FLOAT_EQ(sb.scrollSpeed.x, -50.0f);
    EXPECT_FLOAT_EQ(sb.scrollSpeed.y, 0.0f);
    EXPECT_FLOAT_EQ(sb.currentOffset.x, 0.0f);
    EXPECT_FLOAT_EQ(sb.currentOffset.y, 0.0f);
    EXPECT_TRUE(sb.autoScroll);
}

/**
 * @brief Test scrolling_background with custom speed
 */
TEST_F(AnimationTest, ScrollingBackgroundCustomSpeed) {
    Vector2 speed{-100.0f, -50.0f};
    scrolling_background sb(speed);

    EXPECT_FLOAT_EQ(sb.scrollSpeed.x, -100.0f);
    EXPECT_FLOAT_EQ(sb.scrollSpeed.y, -50.0f);
    EXPECT_TRUE(sb.autoScroll);
}

/**
 * @brief Test scrolling_background offset accumulation
 */
TEST_F(AnimationTest, ScrollingBackgroundOffsetAccumulation) {
    scrolling_background sb;

    sb.currentOffset.x += sb.scrollSpeed.x * 0.016f; // Simulate one frame at 60 FPS
    sb.currentOffset.y += sb.scrollSpeed.y * 0.016f;

    EXPECT_LT(sb.currentOffset.x, 0.0f); // Should move left
}
