/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for UI components
*/

#include <gtest/gtest.h>
#include "graph_ui.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for UI component tests
 */
class UITest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
};

/**
 * @brief Test health_bar default constructor
 */
TEST_F(UITest, HealthBarDefaultConstructor) {
    health_bar hb;

    EXPECT_FLOAT_EQ(hb.currentHealth, 100.0f);
    EXPECT_FLOAT_EQ(hb.maxHealth, 100.0f);
    EXPECT_FLOAT_EQ(hb.size.x, 50.0f);
    EXPECT_FLOAT_EQ(hb.size.y, 5.0f);
    EXPECT_FLOAT_EQ(hb.offset.x, 0.0f);
    EXPECT_FLOAT_EQ(hb.offset.y, -20.0f);
    EXPECT_TRUE(hb.visible);
}

/**
 * @brief Test health_bar with custom health values
 */
TEST_F(UITest, HealthBarCustomValues) {
    health_bar hb(75.0f, 150.0f);

    EXPECT_FLOAT_EQ(hb.currentHealth, 75.0f);
    EXPECT_FLOAT_EQ(hb.maxHealth, 150.0f);
}

/**
 * @brief Test health_bar percentage calculation
 */
TEST_F(UITest, HealthBarPercentage) {
    health_bar full(100.0f, 100.0f);
    health_bar half(50.0f, 100.0f);
    health_bar quarter(25.0f, 100.0f);
    health_bar empty(0.0f, 100.0f);

    EXPECT_FLOAT_EQ(full.currentHealth / full.maxHealth, 1.0f);
    EXPECT_FLOAT_EQ(half.currentHealth / half.maxHealth, 0.5f);
    EXPECT_FLOAT_EQ(quarter.currentHealth / quarter.maxHealth, 0.25f);
    EXPECT_FLOAT_EQ(empty.currentHealth / empty.maxHealth, 0.0f);
}

/**
 * @brief Test health_bar damage
 */
TEST_F(UITest, HealthBarDamage) {
    health_bar hb(100.0f, 100.0f);

    hb.currentHealth -= 25.0f;
    EXPECT_FLOAT_EQ(hb.currentHealth, 75.0f);

    hb.currentHealth -= 50.0f;
    EXPECT_FLOAT_EQ(hb.currentHealth, 25.0f);
}

/**
 * @brief Test health_bar healing
 */
TEST_F(UITest, HealthBarHealing) {
    health_bar hb(50.0f, 100.0f);

    hb.currentHealth += 25.0f;
    EXPECT_FLOAT_EQ(hb.currentHealth, 75.0f);

    // Prevent overhealing
    hb.currentHealth = std::min(hb.currentHealth + 50.0f, hb.maxHealth);
    EXPECT_FLOAT_EQ(hb.currentHealth, 100.0f);
}

/**
 * @brief Test health_bar visibility toggle
 */
TEST_F(UITest, HealthBarVisibility) {
    health_bar hb;

    EXPECT_TRUE(hb.visible);

    hb.visible = false;
    EXPECT_FALSE(hb.visible);

    hb.visible = true;
    EXPECT_TRUE(hb.visible);
}

/**
 * @brief Test health_bar color defaults
 */
TEST_F(UITest, HealthBarColors) {
    health_bar hb;

    EXPECT_EQ(hb.fillColor.r, (GREEN).r);
    EXPECT_EQ(hb.fillColor.g, (GREEN).g);
    EXPECT_EQ(hb.fillColor.b, (GREEN).b);

    EXPECT_EQ(hb.backgroundColor.r, (RED).r);
    EXPECT_EQ(hb.backgroundColor.g, (RED).g);
    EXPECT_EQ(hb.backgroundColor.b, (RED).b);

    EXPECT_EQ(hb.borderColor.r, (BLACK).r);
    EXPECT_EQ(hb.borderColor.g, (BLACK).g);
    EXPECT_EQ(hb.borderColor.b, (BLACK).b);
}

/**
 * @brief Test health_bar custom colors
 */
TEST_F(UITest, HealthBarCustomColors) {
    health_bar hb;

    hb.fillColor = BLUE;
    hb.backgroundColor = DARKGRAY;
    hb.borderColor = WHITE;

    EXPECT_EQ(hb.fillColor.r, (BLUE).r);
    EXPECT_EQ(hb.backgroundColor.r, (DARKGRAY).r);
    EXPECT_EQ(hb.borderColor.r, (WHITE).r);
}
