/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for shape component
*/

#include <gtest/gtest.h>
#include "graph_shape.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for shape component tests
 */
class ShapeTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
};

/**
 * @brief Test shape_renderer default constructor
 */
TEST_F(ShapeTest, ShapeRendererDefaultConstructor) {
    shape_renderer sr;

    EXPECT_EQ(sr.type, shape_renderer::ShapeType::RECTANGLE);
    EXPECT_FLOAT_EQ(sr.size.x, 50.0f);
    EXPECT_FLOAT_EQ(sr.size.y, 50.0f);
    EXPECT_EQ(sr.color.r, (WHITE).r);
    EXPECT_TRUE(sr.filled);
    EXPECT_FLOAT_EQ(sr.thickness, 1.0f);
}

/**
 * @brief Test shape_renderer rectangle constructor
 */
TEST_F(ShapeTest, ShapeRendererRectangle) {
    shape_renderer sr(100.0f, 50.0f, RED);

    EXPECT_EQ(sr.type, shape_renderer::ShapeType::RECTANGLE);
    EXPECT_FLOAT_EQ(sr.size.x, 100.0f);
    EXPECT_FLOAT_EQ(sr.size.y, 50.0f);
    EXPECT_EQ(sr.color.r, (RED).r);
}

/**
 * @brief Test shape_renderer circle factory
 */
TEST_F(ShapeTest, ShapeRendererCircle) {
    shape_renderer sr = shape_renderer::circle(25.0f, BLUE);

    EXPECT_EQ(sr.type, shape_renderer::ShapeType::CIRCLE);
    EXPECT_FLOAT_EQ(sr.size.x, 25.0f);
    EXPECT_EQ(sr.color.r, (BLUE).r);
}

/**
 * @brief Test shape_renderer filled vs outline
 */
TEST_F(ShapeTest, ShapeRendererFilledOutline) {
    shape_renderer filled;
    shape_renderer outline;

    outline.filled = false;
    outline.thickness = 2.0f;

    EXPECT_TRUE(filled.filled);
    EXPECT_FALSE(outline.filled);
    EXPECT_FLOAT_EQ(outline.thickness, 2.0f);
}

/**
 * @brief Test all shape types
 */
TEST_F(ShapeTest, ShapeRendererAllTypes) {
    shape_renderer rect;
    rect.type = shape_renderer::ShapeType::RECTANGLE;

    shape_renderer circle;
    circle.type = shape_renderer::ShapeType::CIRCLE;

    shape_renderer line;
    line.type = shape_renderer::ShapeType::LINE;

    shape_renderer triangle;
    triangle.type = shape_renderer::ShapeType::TRIANGLE;

    EXPECT_EQ(rect.type, shape_renderer::ShapeType::RECTANGLE);
    EXPECT_EQ(circle.type, shape_renderer::ShapeType::CIRCLE);
    EXPECT_EQ(line.type, shape_renderer::ShapeType::LINE);
    EXPECT_EQ(triangle.type, shape_renderer::ShapeType::TRIANGLE);
}

/**
 * @brief Test shape_renderer color customization
 */
TEST_F(ShapeTest, ShapeRendererColors) {
    shape_renderer red(50, 50, RED);
    shape_renderer green(50, 50, GREEN);
    shape_renderer blue(50, 50, BLUE);

    EXPECT_EQ(red.color.r, (RED).r);
    EXPECT_EQ(green.color.g, (GREEN).g);
    EXPECT_EQ(blue.color.b, (BLUE).b);
}
