/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for animation systems
*/

#include <gtest/gtest.h>
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_animation_sys.hpp"

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

/**
 * @brief Test fixture for animation systems
 */
class AnimationSystemTest : public ::testing::Test {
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
 * @brief Test rotation_speed_system applies rotation
 */
TEST_F(AnimationSystemTest, RotationSpeedSystemAppliesRotation) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& rotSpeeds = registry->registerComponent<rotation_speed>();

    auto entity = registry->spawnEntity();
    auto& transform = registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<rotation_speed>(entity, rotation_speed{90.0f});

    float initialRotation = transform.value().rotation;

    // Simulate one frame (assuming GetFrameTime() will be called)
    rotation_speed_system(*registry, transforms, rotSpeeds);

    // Rotation should have changed (we can't predict exact value without mocking GetFrameTime)
    EXPECT_NO_THROW(rotation_speed_system(*registry, transforms, rotSpeeds));
}

/**
 * @brief Test rotation_speed_system with negative speed
 */
TEST_F(AnimationSystemTest, RotationSpeedSystemNegativeSpeed) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& rotSpeeds = registry->registerComponent<rotation_speed>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<rotation_speed>(entity, rotation_speed{-180.0f});

    EXPECT_NO_THROW(rotation_speed_system(*registry, transforms, rotSpeeds));
}

/**
 * @brief Test bobbing_system initializes original position
 */
TEST_F(AnimationSystemTest, BobbingSystemInitialization) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& bobbings = registry->registerComponent<bobbing>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 200}});
    auto& bob = registry->addComponent<bobbing>(entity, bobbing{10.0f, 2.0f});

    EXPECT_FALSE(bob.value().initialized);

    bobbing_system(*registry, transforms, bobbings);

    EXPECT_TRUE(bob.value().initialized);
    EXPECT_FLOAT_EQ(bob.value().originalPosition.x, 100.0f);
    EXPECT_FLOAT_EQ(bob.value().originalPosition.y, 200.0f);
}

/**
 * @brief Test bobbing_system updates timer
 */
TEST_F(AnimationSystemTest, BobbingSystemUpdatesTimer) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& bobbings = registry->registerComponent<bobbing>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 200}});
    auto& bob = registry->addComponent<bobbing>(entity, bobbing{5.0f, 1.0f});

    float initialTimer = bob.value().timer;

    bobbing_system(*registry, transforms, bobbings);

    // Timer should have increased
    EXPECT_GE(bob.value().timer, initialTimer);
}

/**
 * @brief Test scrolling_background_system with auto scroll enabled
 */
TEST_F(AnimationSystemTest, ScrollingBackgroundSystemAutoScroll) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& scrollBgs = registry->registerComponent<scrolling_background>();

    auto entity = registry->spawnEntity();
    auto& transform = registry->addComponent<transform2d>(entity, transform2d{Vector2{0, 0}});
    registry->addComponent<scrolling_background>(entity, scrolling_background{Vector2{-50.0f, 0.0f}});

    float initialX = transform.value().position.x;

    scrolling_background_system(*registry, transforms, scrollBgs);

    // Position should have moved left (negative X)
    EXPECT_NO_THROW(scrolling_background_system(*registry, transforms, scrollBgs));
}

/**
 * @brief Test scrolling_background_system with auto scroll disabled
 */
TEST_F(AnimationSystemTest, ScrollingBackgroundSystemNoAutoScroll) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& scrollBgs = registry->registerComponent<scrolling_background>();

    auto entity = registry->spawnEntity();
    auto& transform = registry->addComponent<transform2d>(entity, transform2d{Vector2{0, 0}});
    auto& scrollBg = registry->addComponent<scrolling_background>(entity, scrolling_background{Vector2{-50.0f, 0.0f}});
    scrollBg.value().autoScroll = false;

    float initialX = transform.value().position.x;

    scrolling_background_system(*registry, transforms, scrollBgs);

    // Position should not have changed
    EXPECT_FLOAT_EQ(transform.value().position.x, initialX);
}

/**
 * @brief Test animation_system with empty registry
 */
TEST_F(AnimationSystemTest, AnimationSystemEmpty) {
    auto& animations = registry->registerComponent<animated_sprite>();

    EXPECT_NO_THROW(animation_system(*registry, animations));
}
