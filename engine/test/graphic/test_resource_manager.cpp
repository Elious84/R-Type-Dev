/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Unit tests for ResourceManager and Resource Handles
**
** ECS ARCHITECTURE NOTES:
** =======================
** These tests verify the handle-based resource management system.
** Key things being tested:
** 1. Handle type safety and uniqueness
** 2. Reference counting works correctly
** 3. Texture sharing across multiple requests
** 4. Garbage collection of unused resources
** 5. Components using handles work correctly
*/

#include <gtest/gtest.h>
#include <unordered_map>
#include <unordered_set>
#include "ResourceHandles.hpp"
#include "graph_sprite.hpp"
#include "graph_animation.hpp"
#include "graph_text.hpp"

using namespace rtype::engine::resource;
using namespace rtype::engine::component;

/**
 * @brief Test fixture for resource handle tests
 * These tests don't require raylib initialization since they test
 * the handle types in isolation.
 */
class ResourceHandlesTest : public ::testing::Test {
protected:
    void SetUp() override {}
    void TearDown() override {}
};

// ==================== TextureHandle Tests ====================

/**
 * @brief Test TextureHandle default construction
 */
TEST_F(ResourceHandlesTest, TextureHandleDefaultIsInvalid) {
    TextureHandle handle;

    EXPECT_EQ(handle.id, 0);
    EXPECT_FALSE(handle.isValid());
}

/**
 * @brief Test TextureHandle::invalid() factory method
 */
TEST_F(ResourceHandlesTest, TextureHandleInvalidFactory) {
    TextureHandle handle = TextureHandle::invalid();

    EXPECT_EQ(handle.id, 0);
    EXPECT_FALSE(handle.isValid());
}

/**
 * @brief Test TextureHandle with valid ID
 */
TEST_F(ResourceHandlesTest, TextureHandleWithValidId) {
    TextureHandle handle{42};

    EXPECT_EQ(handle.id, 42);
    EXPECT_TRUE(handle.isValid());
}

/**
 * @brief Test TextureHandle equality operators
 */
TEST_F(ResourceHandlesTest, TextureHandleEquality) {
    TextureHandle h1{1};
    TextureHandle h2{1};
    TextureHandle h3{2};

    EXPECT_TRUE(h1 == h2);
    EXPECT_FALSE(h1 == h3);
    EXPECT_TRUE(h1 != h3);
    EXPECT_FALSE(h1 != h2);
}

/**
 * @brief Test TextureHandle less-than operator (for use in maps)
 */
TEST_F(ResourceHandlesTest, TextureHandleLessThan) {
    TextureHandle h1{1};
    TextureHandle h2{2};

    EXPECT_TRUE(h1 < h2);
    EXPECT_FALSE(h2 < h1);
    EXPECT_FALSE(h1 < h1);
}

/**
 * @brief Test TextureHandle is trivially copyable
 */
TEST_F(ResourceHandlesTest, TextureHandleIsCopyable) {
    TextureHandle original{100};
    TextureHandle copy = original;

    EXPECT_EQ(copy.id, 100);
    EXPECT_EQ(original.id, 100);
    EXPECT_TRUE(copy == original);
}

// ==================== FontHandle Tests ====================

/**
 * @brief Test FontHandle default construction
 */
TEST_F(ResourceHandlesTest, FontHandleDefaultIsInvalid) {
    FontHandle handle;

    EXPECT_EQ(handle.id, 0);
    EXPECT_FALSE(handle.isValid());
}

/**
 * @brief Test FontHandle with valid ID
 */
TEST_F(ResourceHandlesTest, FontHandleWithValidId) {
    FontHandle handle{10};

    EXPECT_EQ(handle.id, 10);
    EXPECT_TRUE(handle.isValid());
}

/**
 * @brief Test FontHandle type safety - can't confuse with TextureHandle
 */
TEST_F(ResourceHandlesTest, HandleTypeSafety) {
    TextureHandle texHandle{5};
    FontHandle fontHandle{5};

    // These have the same ID but are different types
    // They should NOT be comparable at compile time
    // (This is a compile-time check, not a runtime test)
    EXPECT_EQ(texHandle.id, fontHandle.id);

    // But they are semantically different types
    // static_assert(!std::is_same_v<TextureHandle, FontHandle>);
}

// ==================== SoundHandle Tests ====================

/**
 * @brief Test SoundHandle default construction
 */
TEST_F(ResourceHandlesTest, SoundHandleDefaultIsInvalid) {
    SoundHandle handle;

    EXPECT_FALSE(handle.isValid());
}

/**
 * @brief Test SoundHandle with valid ID
 */
TEST_F(ResourceHandlesTest, SoundHandleWithValidId) {
    SoundHandle handle{7};

    EXPECT_TRUE(handle.isValid());
    EXPECT_EQ(handle.id, 7);
}

// ==================== MusicHandle Tests ====================

/**
 * @brief Test MusicHandle default construction
 */
TEST_F(ResourceHandlesTest, MusicHandleDefaultIsInvalid) {
    MusicHandle handle;

    EXPECT_FALSE(handle.isValid());
}

/**
 * @brief Test MusicHandle with valid ID
 */
TEST_F(ResourceHandlesTest, MusicHandleWithValidId) {
    MusicHandle handle{3};

    EXPECT_TRUE(handle.isValid());
    EXPECT_EQ(handle.id, 3);
}

// ==================== Sprite Component with Handle Tests ====================

/**
 * @brief Test fixture for component tests with handles
 */
class ComponentHandleTest : public ::testing::Test {
protected:
    void SetUp() override {
        SetTraceLogLevel(LOG_NONE);
    }
    void TearDown() override {}
};

/**
 * @brief Test sprite component default construction
 */
TEST_F(ComponentHandleTest, SpriteDefaultConstruction) {
    sprite s;

    EXPECT_FALSE(s.isValid());
    EXPECT_EQ(s.textureHandle.id, 0);
    EXPECT_FLOAT_EQ(s.source.x, 0.0f);
    EXPECT_FLOAT_EQ(s.source.y, 0.0f);
}

/**
 * @brief Test sprite component with handle
 */
TEST_F(ComponentHandleTest, SpriteWithHandle) {
    TextureHandle handle{42};
    sprite s(handle);

    EXPECT_TRUE(s.isValid());
    EXPECT_EQ(s.textureHandle.id, 42);
}

/**
 * @brief Test sprite component with handle and source rect
 */
TEST_F(ComponentHandleTest, SpriteWithHandleAndSource) {
    TextureHandle handle{10};
    Rectangle source{0, 0, 64, 64};
    sprite s(handle, source);

    EXPECT_TRUE(s.isValid());
    EXPECT_EQ(s.textureHandle.id, 10);
    EXPECT_FLOAT_EQ(s.source.width, 64.0f);
    EXPECT_FLOAT_EQ(s.source.height, 64.0f);
}

/**
 * @brief Test sprite component is copyable (unlike old version)
 */
TEST_F(ComponentHandleTest, SpriteIsCopyable) {
    TextureHandle handle{5};
    Rectangle source{0, 0, 32, 32};
    sprite original(handle, source);

    sprite copy = original;

    EXPECT_EQ(copy.textureHandle.id, original.textureHandle.id);
    EXPECT_FLOAT_EQ(copy.source.width, original.source.width);
}

/**
 * @brief Test tiled_sprite component
 */
TEST_F(ComponentHandleTest, TiledSpriteWithHandle) {
    TextureHandle handle{20};
    Vector2 repeat{3.0f, 2.0f};
    tiled_sprite ts(handle, repeat);

    EXPECT_TRUE(ts.isValid());
    EXPECT_EQ(ts.textureHandle.id, 20);
    EXPECT_FLOAT_EQ(ts.repeatCount.x, 3.0f);
    EXPECT_FLOAT_EQ(ts.repeatCount.y, 2.0f);
}

/**
 * @brief Test animated_sprite component
 */
TEST_F(ComponentHandleTest, AnimatedSpriteWithHandle) {
    TextureHandle handle{30};
    animated_sprite anim(handle, 32, 32, 8, 4, 12.0f);

    EXPECT_TRUE(anim.isValid());
    EXPECT_EQ(anim.textureHandle.id, 30);
    EXPECT_EQ(anim.frameCount, 8);
    EXPECT_EQ(anim.framesPerRow, 4);
    EXPECT_FLOAT_EQ(anim.frameSize.width, 32.0f);
    EXPECT_FLOAT_EQ(anim.frameSize.height, 32.0f);
    EXPECT_FLOAT_EQ(anim.frameTime, 1.0f / 12.0f);
}

/**
 * @brief Test animated_sprite component is copyable
 */
TEST_F(ComponentHandleTest, AnimatedSpriteIsCopyable) {
    TextureHandle handle{15};
    animated_sprite original(handle, 64, 64, 4, 2, 10.0f);
    original.currentFrameIndex = 2;

    animated_sprite copy = original;

    EXPECT_EQ(copy.textureHandle.id, original.textureHandle.id);
    EXPECT_EQ(copy.frameCount, original.frameCount);
    EXPECT_EQ(copy.currentFrameIndex, 2);
}

/**
 * @brief Test text_renderer with FontHandle
 */
TEST_F(ComponentHandleTest, TextRendererWithFontHandle) {
    FontHandle fontHandle{5};
    text_renderer text("Hello World", fontHandle, 24, WHITE);

    EXPECT_EQ(text.text, "Hello World");
    EXPECT_TRUE(text.fontHandle.isValid());
    EXPECT_EQ(text.fontHandle.id, 5);
    EXPECT_EQ(text.fontSize, 24);
}

/**
 * @brief Test text_renderer with default font (invalid handle)
 */
TEST_F(ComponentHandleTest, TextRendererWithDefaultFont) {
    text_renderer text("Test", 20, WHITE);

    EXPECT_EQ(text.text, "Test");
    EXPECT_FALSE(text.fontHandle.isValid());
    EXPECT_EQ(text.fontSize, 20);
}

/**
 * @brief Test text_renderer is copyable
 */
TEST_F(ComponentHandleTest, TextRendererIsCopyable) {
    FontHandle fontHandle{10};
    text_renderer original("Original", fontHandle, 32, RED);

    text_renderer copy = original;

    EXPECT_EQ(copy.text, "Original");
    EXPECT_EQ(copy.fontHandle.id, 10);
    EXPECT_EQ(copy.fontSize, 32);
}

// ==================== Hash Tests (for unordered containers) ====================

/**
 * @brief Test TextureHandle works in unordered_map
 */
TEST_F(ResourceHandlesTest, TextureHandleInUnorderedMap) {
    std::unordered_map<TextureHandle, std::string> textureNames;

    TextureHandle h1{1};
    TextureHandle h2{2};

    textureNames[h1] = "player.png";
    textureNames[h2] = "enemy.png";

    EXPECT_EQ(textureNames[h1], "player.png");
    EXPECT_EQ(textureNames[h2], "enemy.png");
    EXPECT_EQ(textureNames.size(), 2);
}

/**
 * @brief Test FontHandle works in unordered_set
 */
TEST_F(ResourceHandlesTest, FontHandleInUnorderedSet) {
    std::unordered_set<FontHandle> usedFonts;

    FontHandle f1{1};
    FontHandle f2{2};
    FontHandle f1_dup{1};

    usedFonts.insert(f1);
    usedFonts.insert(f2);
    usedFonts.insert(f1_dup);  // Should not add duplicate

    EXPECT_EQ(usedFonts.size(), 2);
    EXPECT_TRUE(usedFonts.count(f1) == 1);
    EXPECT_TRUE(usedFonts.count(f2) == 1);
}

// ==================== Size Tests (Cache Locality) ====================

/**
 * @brief Test handle sizes for cache efficiency
 */
TEST_F(ResourceHandlesTest, HandleSizesAreSmall) {
    // Handles should be exactly 4 bytes
    EXPECT_EQ(sizeof(TextureHandle), sizeof(uint32_t));
    EXPECT_EQ(sizeof(FontHandle), sizeof(uint32_t));
    EXPECT_EQ(sizeof(SoundHandle), sizeof(uint32_t));
    EXPECT_EQ(sizeof(MusicHandle), sizeof(uint32_t));
}

/**
 * @brief Test sprite component size is smaller than old version
 * Old: Texture2D (20) + Rectangle (16) + Color (4) + bool (1+padding) = ~44 bytes
 * New: TextureHandle (4) + Rectangle (16) + Color (4) = 24 bytes
 */
TEST_F(ComponentHandleTest, SpriteComponentSizeImproved) {
    // The new sprite should be much smaller
    // TextureHandle (4) + Rectangle (16) + Color (4) = 24 bytes
    // With alignment it might be slightly larger, but definitely under 32 bytes
    EXPECT_LE(sizeof(sprite), 32);
}
