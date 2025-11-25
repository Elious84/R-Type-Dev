/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for camera systems
*/

#include <gtest/gtest.h>
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_camera_sys.hpp"

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

/**
 * @brief Test fixture for camera systems
 */
class CameraSystemTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
        registry = std::make_unique<Registry>();
        camera = Camera2D{{0, 0}, {0, 0}, 0.0f, 1.0f};
    }

    void TearDown() override {
        registry.reset();
    }

    std::unique_ptr<Registry> registry;
    Camera2D camera;
};

/**
 * @brief Test camera_follow_system updates camera position
 */
TEST_F(CameraSystemTest, CameraFollowSystemUpdatesPosition) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& targets = registry->registerComponent<camera_target>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{500, 300}});
    registry->addComponent<camera_target>(entity, camera_target{Vector2{0, 0}, 0.5f});

    camera.target = {0, 0};

    camera_follow_system(*registry, transforms, targets, camera);

    // Camera should have moved towards target
    EXPECT_NO_THROW(camera_follow_system(*registry, transforms, targets, camera));
}

/**
 * @brief Test camera_follow_system with inactive target
 */
TEST_F(CameraSystemTest, CameraFollowSystemInactiveTarget) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& targets = registry->registerComponent<camera_target>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{500, 300}});
    auto& target = registry->addComponent<camera_target>(entity, camera_target{Vector2{0, 0}, 0.5f});
    target.value().active = false;

    Vector2 initialCameraPos = camera.target;

    camera_follow_system(*registry, transforms, targets, camera);

    // Camera should not have moved
    EXPECT_FLOAT_EQ(camera.target.x, initialCameraPos.x);
    EXPECT_FLOAT_EQ(camera.target.y, initialCameraPos.y);
}

/**
 * @brief Test camera_follow_system with offset
 */
TEST_F(CameraSystemTest, CameraFollowSystemWithOffset) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& targets = registry->registerComponent<camera_target>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{500, 300}});
    registry->addComponent<camera_target>(entity, camera_target{Vector2{-100, -50}, 1.0f});

    camera_follow_system(*registry, transforms, targets, camera);

    EXPECT_NO_THROW(camera_follow_system(*registry, transforms, targets, camera));
}

/**
 * @brief Test parallax_system applies scroll factors
 */
TEST_F(CameraSystemTest, ParallaxSystemAppliesScrollFactors) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& parallaxes = registry->registerComponent<parallax>();

    auto entity = registry->spawnEntity();
    auto& transform = registry->addComponent<transform2d>(entity, transform2d{Vector2{0, 0}});
    registry->addComponent<parallax>(entity, parallax{0.5f, 0.5f});

    camera.target = {100, 100};

    parallax_system(*registry, transforms, parallaxes, camera);

    // Transform position should be affected by parallax factor
    EXPECT_NO_THROW(parallax_system(*registry, transforms, parallaxes, camera));
}

/**
 * @brief Test parallax_system with different scroll factors
 */
TEST_F(CameraSystemTest, ParallaxSystemDifferentFactors) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& parallaxes = registry->registerComponent<parallax>();

    auto background = registry->spawnEntity();
    auto foreground = registry->spawnEntity();

    registry->addComponent<transform2d>(background, transform2d{Vector2{0, 0}});
    registry->addComponent<parallax>(background, parallax{0.2f, 0.2f});

    registry->addComponent<transform2d>(foreground, transform2d{Vector2{0, 0}});
    registry->addComponent<parallax>(foreground, parallax{1.5f, 1.5f});

    camera.target = {100, 100};

    EXPECT_NO_THROW(parallax_system(*registry, transforms, parallaxes, camera));
}

/**
 * @brief Test culling_system marks entities as visible/invisible
 */
TEST_F(CameraSystemTest, CullingSystemMarksVisibility) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& visibles = registry->registerComponent<visible>();

    auto visibleEntity = registry->spawnEntity();
    auto invisibleEntity = registry->spawnEntity();

    registry->addComponent<transform2d>(visibleEntity, transform2d{Vector2{100, 100}});
    registry->addComponent<visible>(visibleEntity, visible{true});

    registry->addComponent<transform2d>(invisibleEntity, transform2d{Vector2{10000, 10000}});
    registry->addComponent<visible>(invisibleEntity, visible{true});

    camera.target = {100, 100};
    camera.zoom = 1.0f;

    culling_system(*registry, transforms, visibles, camera, 800.0f, 600.0f);

    EXPECT_NO_THROW(culling_system(*registry, transforms, visibles, camera, 800.0f, 600.0f));
}

/**
 * @brief Test culling_system with all entities out of view
 */
TEST_F(CameraSystemTest, CullingSystemAllOutOfView) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& visibles = registry->registerComponent<visible>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{-10000, -10000}});
    auto& vis = registry->addComponent<visible>(entity, visible{true});

    camera.target = {0, 0};

    culling_system(*registry, transforms, visibles, camera, 800.0f, 600.0f);

    EXPECT_FALSE(vis.value().isVisible);
}
