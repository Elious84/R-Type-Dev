/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for rendering systems
*/

#include <gtest/gtest.h>
#include "Registry.hpp"
#include "graph_comp.hpp"
#include "graph_render_sys.hpp"

using namespace rtype::engine;
using namespace rtype::engine::component;
using namespace rtype::engine::system;

/**
 * @brief Test fixture for rendering systems
 */
class RenderSystemTest : public ::testing::Test {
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
 * @brief Test sprite_render_system with valid entities
 */
TEST_F(RenderSystemTest, SpriteRenderSystemWithValidEntities) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& sprites = registry->registerComponent<sprite>();

    auto entity1 = registry->spawnEntity();
    auto entity2 = registry->spawnEntity();

    registry->addComponent<transform2d>(entity1, transform2d{Vector2{100, 100}});
    registry->addComponent<transform2d>(entity2, transform2d{Vector2{200, 200}});

    // Note: sprite requires texture loading, so we just test the system doesn't crash
    EXPECT_NO_THROW(sprite_render_system(*registry, transforms, sprites));
}

/**
 * @brief Test sprite_render_system with empty registry
 */
TEST_F(RenderSystemTest, SpriteRenderSystemEmpty) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& sprites = registry->registerComponent<sprite>();

    EXPECT_NO_THROW(sprite_render_system(*registry, transforms, sprites));
}

/**
 * @brief Test shape_render_system with rectangle
 */
TEST_F(RenderSystemTest, ShapeRenderSystemRectangle) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& shapes = registry->registerComponent<shape_renderer>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{100, 100}});
    registry->addComponent<shape_renderer>(entity, shape_renderer{50.0f, 30.0f, RED});

    EXPECT_NO_THROW(shape_render_system(*registry, transforms, shapes));
}

/**
 * @brief Test shape_render_system with circle
 */
TEST_F(RenderSystemTest, ShapeRenderSystemCircle) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& shapes = registry->registerComponent<shape_renderer>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{150, 150}});
    auto& shape = registry->addComponent<shape_renderer>(entity, shape_renderer::circle(25.0f, BLUE));

    EXPECT_NO_THROW(shape_render_system(*registry, transforms, shapes));
}

/**
 * @brief Test text_render_system with text
 */
TEST_F(RenderSystemTest, TextRenderSystem) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& texts = registry->registerComponent<text_renderer>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{50, 50}});
    registry->addComponent<text_renderer>(entity, text_renderer{"Test Text", 20, WHITE});

    EXPECT_NO_THROW(text_render_system(*registry, transforms, texts));
}

/**
 * @brief Test text_render_system with empty text
 */
TEST_F(RenderSystemTest, TextRenderSystemEmptyText) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& texts = registry->registerComponent<text_renderer>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{50, 50}});
    registry->addComponent<text_renderer>(entity, text_renderer{"", 20, WHITE});

    EXPECT_NO_THROW(text_render_system(*registry, transforms, texts));
}

/**
 * @brief Test tiled_sprite_render_system
 */
TEST_F(RenderSystemTest, TiledSpriteRenderSystem) {
    auto& transforms = registry->registerComponent<transform2d>();
    auto& tiledSprites = registry->registerComponent<tiled_sprite>();

    auto entity = registry->spawnEntity();
    registry->addComponent<transform2d>(entity, transform2d{Vector2{0, 0}});

    EXPECT_NO_THROW(tiled_sprite_render_system(*registry, transforms, tiledSprites));
}
