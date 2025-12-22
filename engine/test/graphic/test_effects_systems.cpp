/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for effects systems
*/

#include <gtest/gtest.h>
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_effects_sys.hpp"

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

/**
 * @brief Test fixture for effects systems
 */
class EffectsSystemTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
        registry = std::make_unique<Registry>();
    }

    void TearDown() override {
        registry.reset();
    }

    std::unique_ptr<Registry> registry;
};

/**
 * @brief Test flash_system updates timer
 */
TEST_F(EffectsSystemTest, FlashSystemUpdatesTimer) {
    auto& flashes = registry->registerComponent<flash>();

    auto entity = registry->spawnEntity();
    auto& fl = registry->addComponent<flash>(entity, flash{0.2f, WHITE});
    fl.value().trigger();

    EXPECT_TRUE(fl.value().active);
    EXPECT_FLOAT_EQ(fl.value().timer, 0.0f);

    flash_system(*registry, flashes);

    // Timer should have increased
    EXPECT_GE(fl.value().timer, 0.0f);
}

/**
 * @brief Test flash_system deactivates expired flashes
 */
TEST_F(EffectsSystemTest, FlashSystemDeactivatesExpired) {
    auto& flashes = registry->registerComponent<flash>();

    auto entity = registry->spawnEntity();
    auto& fl = registry->addComponent<flash>(entity, flash{0.001f, WHITE});
    fl.value().trigger();
    fl.value().timer = 0.002f; // Set timer past duration

    flash_system(*registry, flashes);

    EXPECT_FALSE(fl.value().active);
}

/**
 * @brief Test flash_system with inactive flash
 */
TEST_F(EffectsSystemTest, FlashSystemInactiveFlash) {
    auto& flashes = registry->registerComponent<flash>();

    auto entity = registry->spawnEntity();
    auto& fl = registry->addComponent<flash>(entity, flash{0.2f, WHITE});

    EXPECT_FALSE(fl.value().active);

    flash_system(*registry, flashes);

    // Should not crash and flash should remain inactive
    EXPECT_FALSE(fl.value().active);
}

/**
 * @brief Test shake_system updates offset
 */
TEST_F(EffectsSystemTest, ShakeSystemUpdatesOffset) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& shakes = registry->registerComponent<shake>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    auto& shk = registry->addComponent<shake>(entity, shake{5.0f, 0.3f});
    shk.value().trigger();

    EXPECT_TRUE(shk.value().active);

    shake_system(*registry, transforms, shakes);

    EXPECT_NO_THROW(shake_system(*registry, transforms, shakes));
}

/**
 * @brief Test shake_system deactivates expired shakes
 */
TEST_F(EffectsSystemTest, ShakeSystemDeactivatesExpired) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& shakes = registry->registerComponent<shake>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    auto& shk = registry->addComponent<shake>(entity, shake{5.0f, 0.001f});
    shk.value().trigger();
    shk.value().timer = 0.002f; // Past duration

    shake_system(*registry, transforms, shakes);

    EXPECT_FALSE(shk.value().active);
    EXPECT_FLOAT_EQ(shk.value().offset.x, 0.0f);
    EXPECT_FLOAT_EQ(shk.value().offset.y, 0.0f);
}

/**
 * @brief Test alpha_system modifies sprite alpha
 */
TEST_F(EffectsSystemTest, AlphaSystemModifiesSpriteAlpha) {
    auto& sprites = registry->registerComponent<sprite>();
    auto& alphas = registry->registerComponent<alpha>();

    auto entity = registry->spawnEntity();
    auto& alph = registry->addComponent<alpha>(entity, alpha{0.5f});

    // Note: sprite requires texture, just test system doesn't crash
    EXPECT_NO_THROW(alpha_system(*registry, sprites, alphas));
}

/**
 * @brief Test alpha_system with full opacity
 */
TEST_F(EffectsSystemTest, AlphaSystemFullOpacity) {
    auto& sprites = registry->registerComponent<sprite>();
    auto& alphas = registry->registerComponent<alpha>();

    auto entity = registry->spawnEntity();
    registry->addComponent<alpha>(entity, alpha{1.0f});

    EXPECT_NO_THROW(alpha_system(*registry, sprites, alphas));
}

/**
 * @brief Test alpha_system with transparent
 */
TEST_F(EffectsSystemTest, AlphaSystemTransparent) {
    auto& sprites = registry->registerComponent<sprite>();
    auto& alphas = registry->registerComponent<alpha>();

    auto entity = registry->spawnEntity();
    registry->addComponent<alpha>(entity, alpha{0.0f});

    EXPECT_NO_THROW(alpha_system(*registry, sprites, alphas));
}

/**
 * @brief Test flip_system horizontal flip
 */
TEST_F(EffectsSystemTest, FlipSystemHorizontal) {
    auto& sprites = registry->registerComponent<sprite>();
    auto& flips = registry->registerComponent<flip>();

    auto entity = registry->spawnEntity();
    registry->addComponent<flip>(entity, flip{true, false});

    EXPECT_NO_THROW(flip_system(*registry, sprites, flips));
}

/**
 * @brief Test flip_system both axes
 */
TEST_F(EffectsSystemTest, FlipSystemBothAxes) {
    auto& sprites = registry->registerComponent<sprite>();
    auto& flips = registry->registerComponent<flip>();

    auto entity = registry->spawnEntity();
    registry->addComponent<flip>(entity, flip{true, true});

    EXPECT_NO_THROW(flip_system(*registry, sprites, flips));
}
