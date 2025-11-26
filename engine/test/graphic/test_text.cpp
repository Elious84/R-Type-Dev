/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for text component
*/

#include <gtest/gtest.h>
#include "graph_text.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for text component tests
 */
class TextTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
};

/**
 * @brief Test text_renderer default constructor
 */
TEST_F(TextTest, TextRendererDefaultConstructor) {
    text_renderer tr;

    EXPECT_TRUE(tr.text.empty());
    EXPECT_EQ(tr.fontSize, 20);
    EXPECT_EQ(tr.color.r, (WHITE).r);
    EXPECT_FLOAT_EQ(tr.spacing, 1.0f);
}

/**
 * @brief Test text_renderer with text
 */
TEST_F(TextTest, TextRendererWithText) {
    text_renderer tr("Hello, World!");

    EXPECT_EQ(tr.text, "Hello, World!");
    EXPECT_EQ(tr.fontSize, 20);
    EXPECT_EQ(tr.color.r, (WHITE).r);
}

/**
 * @brief Test text_renderer with custom size
 */
TEST_F(TextTest, TextRendererCustomSize) {
    text_renderer tr("Test", 48);

    EXPECT_EQ(tr.text, "Test");
    EXPECT_EQ(tr.fontSize, 48);
}

/**
 * @brief Test text_renderer with custom color
 */
TEST_F(TextTest, TextRendererCustomColor) {
    text_renderer tr("Colored Text", 20, RED);

    EXPECT_EQ(tr.text, "Colored Text");
    EXPECT_EQ(tr.color.r, (RED).r);
    EXPECT_EQ(tr.color.g, (RED).g);
    EXPECT_EQ(tr.color.b, (RED).b);
}

/**
 * @brief Test text_renderer text modification
 */
TEST_F(TextTest, TextRendererModifyText) {
    text_renderer tr("Initial");

    tr.text = "Modified";
    EXPECT_EQ(tr.text, "Modified");

    tr.text.append(" Text");
    EXPECT_EQ(tr.text, "Modified Text");
}

/**
 * @brief Test text_renderer empty text
 */
TEST_F(TextTest, TextRendererEmptyText) {
    text_renderer tr("");

    EXPECT_TRUE(tr.text.empty());
    EXPECT_EQ(tr.text.length(), 0);
}

/**
 * @brief Test text_renderer spacing
 */
TEST_F(TextTest, TextRendererSpacing) {
    text_renderer tr("Test");

    tr.spacing = 2.0f;
    EXPECT_FLOAT_EQ(tr.spacing, 2.0f);

    tr.spacing = 0.5f;
    EXPECT_FLOAT_EQ(tr.spacing, 0.5f);
}

/**
 * @brief Test text_renderer font size range
 */
TEST_F(TextTest, TextRendererFontSizeRange) {
    text_renderer small("Small", 10);
    text_renderer medium("Medium", 24);
    text_renderer large("Large", 72);

    EXPECT_EQ(small.fontSize, 10);
    EXPECT_EQ(medium.fontSize, 24);
    EXPECT_EQ(large.fontSize, 72);
}

/**
 * @brief Test text_renderer multiline text
 */
TEST_F(TextTest, TextRendererMultilineText) {
    text_renderer tr("Line 1\nLine 2\nLine 3");

    EXPECT_NE(tr.text.find('\n'), std::string::npos);
    EXPECT_EQ(tr.text, "Line 1\nLine 2\nLine 3");
}
