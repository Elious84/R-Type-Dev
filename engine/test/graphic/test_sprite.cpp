/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for sprite components
*/

#include <gtest/gtest.h>
#include "graph_sprite.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for sprite component tests
 */
class SpriteTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Initialize raylib in no-window mode for testing
        SetTraceLogLevel(LOG_NONE);
    }

    void TearDown() override {
        // Cleanup
    }
};

/**
 * @brief Test alpha component default constructor
 */
TEST_F(SpriteTest, AlphaDefaultConstructor) {
    alpha a;

    EXPECT_FLOAT_EQ(a.opacity, 1.0f);
}

/**
 * @brief Test alpha component with value
 */
TEST_F(SpriteTest, AlphaConstructorWithValue) {
    alpha a(0.5f);

    EXPECT_FLOAT_EQ(a.opacity, 0.5f);
}

/**
 * @brief Test alpha opacity range
 */
TEST_F(SpriteTest, AlphaOpacityRange) {
    alpha transparent(0.0f);
    alpha opaque(1.0f);
    alpha half(0.5f);

    EXPECT_FLOAT_EQ(transparent.opacity, 0.0f);
    EXPECT_FLOAT_EQ(opaque.opacity, 1.0f);
    EXPECT_FLOAT_EQ(half.opacity, 0.5f);
}

/**
 * @brief Test flip component default constructor
 */
TEST_F(SpriteTest, FlipDefaultConstructor) {
    flip f;

    EXPECT_FALSE(f.horizontal);
    EXPECT_FALSE(f.vertical);
}

/**
 * @brief Test flip horizontal only
 */
TEST_F(SpriteTest, FlipHorizontal) {
    flip f(true);

    EXPECT_TRUE(f.horizontal);
    EXPECT_FALSE(f.vertical);
}

/**
 * @brief Test flip both axes
 */
TEST_F(SpriteTest, FlipBothAxes) {
    flip f(true, true);

    EXPECT_TRUE(f.horizontal);
    EXPECT_TRUE(f.vertical);
}

/**
 * @brief Test visible component default constructor
 */
TEST_F(SpriteTest, VisibleDefaultConstructor) {
    visible v;

    EXPECT_TRUE(v.isVisible);
}

/**
 * @brief Test visible component with false
 */
TEST_F(SpriteTest, VisibleConstructorHidden) {
    visible v(false);

    EXPECT_FALSE(v.isVisible);
}

/**
 * @brief Test render_layer default constructor
 */
TEST_F(SpriteTest, RenderLayerDefaultConstructor) {
    render_layer layer;

    EXPECT_EQ(layer.layer, 0);
}

/**
 * @brief Test render_layer with value
 */
TEST_F(SpriteTest, RenderLayerConstructorWithValue) {
    render_layer background(-10);
    render_layer foreground(10);
    render_layer ui(100);

    EXPECT_EQ(background.layer, -10);
    EXPECT_EQ(foreground.layer, 10);
    EXPECT_EQ(ui.layer, 100);
}

/**
 * @brief Test render_layer ordering
 */
TEST_F(SpriteTest, RenderLayerOrdering) {
    render_layer layer1(1);
    render_layer layer2(5);
    render_layer layer3(-1);

    EXPECT_LT(layer3.layer, layer1.layer);
    EXPECT_LT(layer1.layer, layer2.layer);
}
