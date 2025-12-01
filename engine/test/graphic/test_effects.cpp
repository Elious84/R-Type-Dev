/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for effects components
*/

#include <gtest/gtest.h>
#include "graph_effects.hpp"

using namespace rtype::engine::component;

/**
 * @brief Test fixture for effects component tests
 */
class EffectsTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
};

/**
 * @brief Test flash default constructor
 */
TEST_F(EffectsTest, FlashDefaultConstructor) {
    flash f;

    EXPECT_FLOAT_EQ(f.duration, 0.2f);
    EXPECT_FLOAT_EQ(f.timer, 0.0f);
    EXPECT_FALSE(f.active);
}

/**
 * @brief Test flash with custom parameters
 */
TEST_F(EffectsTest, FlashCustomParameters) {
    flash f(0.5f, RED);

    EXPECT_FLOAT_EQ(f.duration, 0.5f);
    EXPECT_EQ(f.flashColor.r, (RED).r);
    EXPECT_EQ(f.flashColor.g, (RED).g);
    EXPECT_EQ(f.flashColor.b, (RED).b);
}

/**
 * @brief Test flash trigger
 */
TEST_F(EffectsTest, FlashTrigger) {
    flash f;

    EXPECT_FALSE(f.active);

    f.trigger();

    EXPECT_TRUE(f.active);
    EXPECT_FLOAT_EQ(f.timer, 0.0f);
}

/**
 * @brief Test flash multiple triggers
 */
TEST_F(EffectsTest, FlashMultipleTriggers) {
    flash f;

    f.trigger();
    f.timer = 0.1f;

    f.trigger(); // Trigger again, should reset timer

    EXPECT_TRUE(f.active);
    EXPECT_FLOAT_EQ(f.timer, 0.0f);
}

/**
 * @brief Test shake default constructor
 */
TEST_F(EffectsTest, ShakeDefaultConstructor) {
    shake s;

    EXPECT_FLOAT_EQ(s.amplitude, 5.0f);
    EXPECT_FLOAT_EQ(s.duration, 0.3f);
    EXPECT_FLOAT_EQ(s.timer, 0.0f);
    EXPECT_FALSE(s.active);
}

/**
 * @brief Test shake with custom parameters
 */
TEST_F(EffectsTest, ShakeCustomParameters) {
    shake s(10.0f, 0.5f);

    EXPECT_FLOAT_EQ(s.amplitude, 10.0f);
    EXPECT_FLOAT_EQ(s.duration, 0.5f);
}

/**
 * @brief Test shake trigger
 */
TEST_F(EffectsTest, ShakeTrigger) {
    shake s;

    EXPECT_FALSE(s.active);

    s.trigger();

    EXPECT_TRUE(s.active);
    EXPECT_FLOAT_EQ(s.timer, 0.0f);
}

/**
 * @brief Test particle_emitter default constructor
 */
TEST_F(EffectsTest, ParticleEmitterDefaultConstructor) {
    particle_emitter pe;

    EXPECT_FLOAT_EQ(pe.emissionRate, 10.0f);
    EXPECT_FLOAT_EQ(pe.lifetime, 1.0f);
    EXPECT_EQ(pe.maxParticles, 100);
    EXPECT_TRUE(pe.active);
}

/**
 * @brief Test particle_emitter activation
 */
TEST_F(EffectsTest, ParticleEmitterActivation) {
    particle_emitter pe;

    pe.active = false;
    EXPECT_FALSE(pe.active);

    pe.active = true;
    EXPECT_TRUE(pe.active);
}

/**
 * @brief Test trail_renderer default constructor
 */
TEST_F(EffectsTest, TrailRendererDefaultConstructor) {
    trail_renderer tr;

    EXPECT_EQ(tr.maxPoints, 20);
    EXPECT_FLOAT_EQ(tr.pointLifetime, 0.5f);
    EXPECT_FLOAT_EQ(tr.width, 5.0f);
    EXPECT_TRUE(tr.active);
}

/**
 * @brief Test trail_renderer with custom parameters
 */
TEST_F(EffectsTest, TrailRendererCustomParameters) {
    trail_renderer tr(30, 10.0f, BLUE);

    EXPECT_EQ(tr.maxPoints, 30);
    EXPECT_FLOAT_EQ(tr.width, 10.0f);
    EXPECT_EQ(tr.color.r, (BLUE).r);
    EXPECT_EQ(tr.color.g, (BLUE).g);
    EXPECT_EQ(tr.color.b, (BLUE).b);
}
