/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for particle and UI systems
*/

#include <gtest/gtest.h>
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_particle_sys.hpp"
#include "graph_ui_sys.hpp"

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

/**
 * @brief Test fixture for particle and UI systems
 */
class ParticleUISystemTest : public ::testing::Test {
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
 * @brief Test particle_system with active emitter
 */
TEST_F(ParticleUISystemTest, ParticleSystemActiveEmitter) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& emitters = registry->registerComponent<particle_emitter>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    auto& emitter = registry->addComponent<particle_emitter>(entity, particle_emitter{});
    emitter.value().active = true;

    float initialTimer = emitter.value().emissionTimer;

    particle_system(*registry, transforms, emitters);

    // Timer should have increased
    EXPECT_GE(emitter.value().emissionTimer, initialTimer);
}

/**
 * @brief Test particle_system with inactive emitter
 */
TEST_F(ParticleUISystemTest, ParticleSystemInactiveEmitter) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& emitters = registry->registerComponent<particle_emitter>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    auto& emitter = registry->addComponent<particle_emitter>(entity, particle_emitter{});
    emitter.value().active = false;

    float initialTimer = emitter.value().emissionTimer;

    particle_system(*registry, transforms, emitters);

    // Timer should not have changed
    EXPECT_FLOAT_EQ(emitter.value().emissionTimer, initialTimer);
}

/**
 * @brief Test particle_system with different emission rates
 */
TEST_F(ParticleUISystemTest, ParticleSystemDifferentEmissionRates) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& emitters = registry->registerComponent<particle_emitter>();

    auto slowEmitter = registry->spawnEntity();
    registry->addComponent<transform2d>(slowEmitter, transform2d{Vector2{100, 100}});
    auto& slow = registry->addComponent<particle_emitter>(slowEmitter, particle_emitter{});
    slow.value().emissionRate = 1.0f; // 1 particle per second

    auto fastEmitter = registry->spawnEntity();
    registry->addComponent<transform2d>(fastEmitter, transform2d{Vector2{200, 200}});
    auto& fast = registry->addComponent<particle_emitter>(fastEmitter, particle_emitter{});
    fast.value().emissionRate = 100.0f; // 100 particles per second

    EXPECT_NO_THROW(particle_system(*registry, transforms, emitters));
}

/**
 * @brief Test trail_system with active trail
 */
TEST_F(ParticleUISystemTest, TrailSystemActiveTrail) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& trails = registry->registerComponent<trail_renderer>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<trail_renderer>(entity, trail_renderer{20, 5.0f, WHITE});

    EXPECT_NO_THROW(trail_system(*registry, transforms, trails));
}

/**
 * @brief Test trail_system with inactive trail
 */
TEST_F(ParticleUISystemTest, TrailSystemInactiveTrail) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& trails = registry->registerComponent<trail_renderer>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    auto& trail = registry->addComponent<trail_renderer>(entity, trail_renderer{20, 5.0f, WHITE});
    trail.value().active = false;

    EXPECT_NO_THROW(trail_system(*registry, transforms, trails));
}

/**
 * @brief Test health_bar_render_system with visible bar
 */
TEST_F(ParticleUISystemTest, HealthBarRenderSystemVisible) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& healthBars = registry->registerComponent<health_bar>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<health_bar>(entity, health_bar{75.0f, 100.0f});

    EXPECT_NO_THROW(health_bar_render_system(*registry, transforms, healthBars));
}

/**
 * @brief Test health_bar_render_system with invisible bar
 */
TEST_F(ParticleUISystemTest, HealthBarRenderSystemInvisible) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& healthBars = registry->registerComponent<health_bar>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    auto& hpBar = registry->addComponent<health_bar>(entity, health_bar{75.0f, 100.0f});
    hpBar.value().visible = false;

    EXPECT_NO_THROW(health_bar_render_system(*registry, transforms, healthBars));
}

/**
 * @brief Test health_bar_render_system with full health
 */
TEST_F(ParticleUISystemTest, HealthBarRenderSystemFullHealth) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& healthBars = registry->registerComponent<health_bar>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<health_bar>(entity, health_bar{100.0f, 100.0f});

    EXPECT_NO_THROW(health_bar_render_system(*registry, transforms, healthBars));
}

/**
 * @brief Test health_bar_render_system with zero health
 */
TEST_F(ParticleUISystemTest, HealthBarRenderSystemZeroHealth) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& healthBars = registry->registerComponent<health_bar>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<health_bar>(entity, health_bar{0.0f, 100.0f});

    EXPECT_NO_THROW(health_bar_render_system(*registry, transforms, healthBars));
}

/**
 * @brief Test health_bar_render_system with multiple entities
 */
TEST_F(ParticleUISystemTest, HealthBarRenderSystemMultipleEntities) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& healthBars = registry->registerComponent<health_bar>();

    for (int i = 0; i < 10; i++) {
        auto entity = registry->spawnEntity();
        registry->addComponent<transform2d>(entity, transform2d{Vector2{float(i * 100), 100}});
        registry->addComponent<health_bar>(entity, health_bar{float(i * 10), 100.0f});
    }

    EXPECT_NO_THROW(health_bar_render_system(*registry, transforms, healthBars));
}
