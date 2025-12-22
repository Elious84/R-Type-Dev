/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for camera components
*/

#include <gtest/gtest.h>
#include "graph_camera.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for camera component tests
 */
class CameraTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
};

/**
 * @brief Test camera_target default constructor
 */
TEST_F(CameraTest, CameraTargetDefaultConstructor) {
    camera_target ct;

    EXPECT_FLOAT_EQ(ct.offset.x, 0.0f);
    EXPECT_FLOAT_EQ(ct.offset.y, 0.0f);
    EXPECT_FLOAT_EQ(ct.smoothing, 0.1f);
    EXPECT_TRUE(ct.active);
}

/**
 * @brief Test camera_target with offset
 */
TEST_F(CameraTest, CameraTargetWithOffset) {
    Vector2 offset{50.0f, -30.0f};
    camera_target ct(offset);

    EXPECT_FLOAT_EQ(ct.offset.x, 50.0f);
    EXPECT_FLOAT_EQ(ct.offset.y, -30.0f);
    EXPECT_FLOAT_EQ(ct.smoothing, 0.1f);
}

/**
 * @brief Test camera_target with smoothing
 */
TEST_F(CameraTest, CameraTargetWithSmoothing) {
    Vector2 offset{0.0f, 0.0f};
    camera_target ct(offset, 0.5f);

    EXPECT_FLOAT_EQ(ct.smoothing, 0.5f);
}

/**
 * @brief Test camera_target smoothing range
 */
TEST_F(CameraTest, CameraTargetSmoothingRange) {
    camera_target instant({0, 0}, 1.0f);  // Instant follow
    camera_target smooth({0, 0}, 0.05f);   // Very smooth

    EXPECT_FLOAT_EQ(instant.smoothing, 1.0f);
    EXPECT_FLOAT_EQ(smooth.smoothing, 0.05f);
}

/**
 * @brief Test parallax default constructor
 */
TEST_F(CameraTest, ParallaxDefaultConstructor) {
    parallax p;

    EXPECT_FLOAT_EQ(p.scrollFactor.x, 1.0f);
    EXPECT_FLOAT_EQ(p.scrollFactor.y, 1.0f);
    EXPECT_FLOAT_EQ(p.offset.x, 0.0f);
    EXPECT_FLOAT_EQ(p.offset.y, 0.0f);
}

/**
 * @brief Test parallax with scroll factor
 */
TEST_F(CameraTest, ParallaxWithScrollFactor) {
    Vector2 factor{0.5f, 0.5f};
    parallax p(factor);

    EXPECT_FLOAT_EQ(p.scrollFactor.x, 0.5f);
    EXPECT_FLOAT_EQ(p.scrollFactor.y, 0.5f);
}

/**
 * @brief Test parallax with separate X and Y factors
 */
TEST_F(CameraTest, ParallaxSeparateFactors) {
    parallax p(0.3f, 0.7f);

    EXPECT_FLOAT_EQ(p.scrollFactor.x, 0.3f);
    EXPECT_FLOAT_EQ(p.scrollFactor.y, 0.7f);
}

/**
 * @brief Test parallax different layer speeds
 */
TEST_F(CameraTest, ParallaxLayerSpeeds) {
    parallax background(0.2f, 0.2f);   // Far background, slow
    parallax midground(0.5f, 0.5f);    // Middle layer
    parallax foreground(1.5f, 1.5f);   // Close objects, faster

    EXPECT_LT(background.scrollFactor.x, midground.scrollFactor.x);
    EXPECT_LT(midground.scrollFactor.x, foreground.scrollFactor.x);
}

/**
 * @brief Test parallax no scroll (static background)
 */
TEST_F(CameraTest, ParallaxStaticBackground) {
    parallax static_bg(0.0f, 0.0f);

    EXPECT_FLOAT_EQ(static_bg.scrollFactor.x, 0.0f);
    EXPECT_FLOAT_EQ(static_bg.scrollFactor.y, 0.0f);
}
