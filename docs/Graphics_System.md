# Graphics System Documentation

## Table of Contents
1. [Overview](#overview)
2. [Core Concepts](#core-concepts)
3. [Graphics Components](#graphics-components)
4. [Graphics Systems](#graphics-systems)
5. [Usage Examples](#usage-examples)
6. [Best Practices](#best-practices)

---

## Overview

The R-Type engine uses an Entity-Component-System (ECS) architecture for its graphics rendering. The graphics subsystem is built on **Raylib** and provides a comprehensive set of components and systems for 2D rendering, animations, visual effects, and UI elements.

### Key Features
- **Component-based rendering** - Separate data (components) from logic (systems)
- **Multiple rendering primitives** - Sprites, shapes, text, animations, particles
- **Transform hierarchy** - Position, rotation, scale with origin support
- **Visual effects** - Flash, shake, particles, trails
- **Camera system** - Follow targets, parallax scrolling
- **Layer-based rendering** - Z-ordering for depth control
- **Efficient batching** - Optimized rendering through ECS iteration

---

## Core Concepts

### Entity-Component-System (ECS)

The graphics system follows the ECS paradigm:
- **Entities** are just IDs that group components together
- **Components** hold pure data (position, sprite, color, etc.)
- **Systems** contain the logic that processes components

### Rendering Pipeline

1. **Update Phase** - Animation systems update component data
2. **Render Phase** - Rendering systems draw entities based on their components
3. **Effects Phase** - Visual effects are applied during or after rendering

All rendering requires:
- A `transform2d` component for positioning
- At least one visual component (sprite, shape, text, etc.)

---

## Graphics Components

### Transform Component

**File:** `engine/components/include/graph_transform.hpp`

```cpp
#include "graph_transform.hpp"

rtype::engine::component::transform2d transform;
transform.position = {100.0f, 200.0f};  // X, Y position
transform.rotation = 45.0f;              // Rotation in degrees
transform.scale = {2.0f, 2.0f};         // Scale multiplier
transform.origin = {16.0f, 16.0f};      // Rotation/scale origin point
```

**Properties:**
- `position` (Vector2) - World position (x, y)
- `rotation` (float) - Rotation angle in degrees
- `scale` (Vector2) - Scale factors (x, y)
- `origin` (Vector2) - Origin point for rotation and scaling

---

### Sprite Component

**File:** `engine/components/include/graph_sprite.hpp`

Used for rendering static or single-frame textures.

```cpp
#include "graph_sprite.hpp"

// Simple sprite from texture file
auto sprite = rtype::engine::component::sprite("assets/player.png");

// Sprite with source rectangle (for sprite sheets)
Rectangle srcRect = {0, 0, 32, 32};  // x, y, width, height
auto spriteSheet = rtype::engine::component::sprite("assets/sheet.png", srcRect);

// Modify sprite properties
sprite.tint = RED;  // Color tint/modulation
```

**Properties:**
- `texture` (Texture2D) - Raylib texture handle
- `source` (Rectangle) - Source rectangle in texture (for sprite sheets)
- `tint` (Color) - Color modulation/tint
- `loaded` (bool) - Whether texture is successfully loaded

**Notes:**
- Textures are automatically loaded and unloaded
- Non-copyable (use move semantics)
- Requires `transform2d` component for rendering

---

### Animated Sprite Component

**File:** `engine/components/include/graph_animation.hpp`

For sprite sheet animations with multiple frames.

```cpp
#include "graph_animation.hpp"

// Create animated sprite: texture path, frame width, frame height, total frames, FPS
auto anim = rtype::engine::component::animated_sprite(
    "assets/explosion.png",
    64,    // Frame width
    64,    // Frame height
    16,    // Total frames
    15.0f  // Frames per second
);

// Control animation
anim.loop = true;       // Loop animation
anim.playing = true;    // Play/pause
anim.tint = WHITE;      // Color tint
```

**Properties:**
- `texture` (Texture2D) - Sprite sheet texture
- `frameSize` (Rectangle) - Dimensions of a single frame
- `frameCount` (int) - Total number of frames
- `currentFrameIndex` (int) - Current frame being displayed
- `framesPerRow` (int) - Frames per row in sprite sheet
- `frameTime` (float) - Duration of each frame (1.0 / FPS)
- `timer` (float) - Internal timer for frame advancement
- `loop` (bool) - Whether animation loops
- `playing` (bool) - Whether animation is playing
- `tint` (Color) - Color modulation

**How it works:**
1. The `animation_system` updates `timer` each frame
2. When `timer >= frameTime`, it advances to the next frame
3. Frames wrap to 0 if `loop` is true, or stop at last frame if false
4. The `animated_sprite_render_system` draws the current frame

---

### Shape Component

**File:** `engine/components/include/graph_shape.hpp`

For rendering basic geometric shapes.

```cpp
#include "graph_shape.hpp"

// Rectangle
auto rect = rtype::engine::component::shape_renderer(100.0f, 50.0f, BLUE);

// Circle
auto circle = rtype::engine::component::shape_renderer::circle(25.0f, RED);

// Customize shape
rect.filled = false;      // Outline only
rect.thickness = 2.0f;    // Line thickness for outlines
rect.color = GREEN;       // Change color
```

**Shape Types:**
- `RECTANGLE` - Rectangular shape
- `CIRCLE` - Circular shape
- `LINE` - Line segment
- `TRIANGLE` - Triangle shape

**Properties:**
- `type` (ShapeType) - Shape type
- `size` (Vector2) - Size (width/height for rect, radius for circle)
- `color` (Color) - Shape color
- `filled` (bool) - Filled or outline only
- `thickness` (float) - Line thickness for outlines

---

### Text Component

**File:** `engine/components/include/graph_text.hpp`

For rendering text strings.

```cpp
#include "graph_text.hpp"

auto text = rtype::engine::component::text_renderer("Score: 1000", 20, WHITE);

// Modify text
text.text = "Score: 1500";
text.fontSize = 24;
text.color = YELLOW;
text.spacing = 2.0f;  // Character spacing
```

**Properties:**
- `text` (std::string) - Text to display
- `fontSize` (int) - Font size in pixels
- `color` (Color) - Text color
- `font` (Font) - Font to use (default: Raylib default font)
- `spacing` (float) - Character spacing multiplier

---

### Tiled Sprite Component

**File:** `engine/components/include/graph_sprite.hpp`

For repeating textures (backgrounds, tiles).

```cpp
#include "graph_sprite.hpp"

// Create tiled sprite with repetition count
Vector2 repeat = {5.0f, 3.0f};  // Repeat 5 times horizontally, 3 times vertically
auto tiled = rtype::engine::component::tiled_sprite("assets/tile.png", repeat);

tiled.tileSize = {64.0f, 64.0f};  // Size of each tile
tiled.tint = WHITE;
```

**Properties:**
- `texture` (Texture2D) - Texture to tile
- `tileSize` (Vector2) - Size of each tile
- `repeatCount` (Vector2) - Number of repetitions (x, y)
- `tint` (Color) - Color tint
- `loaded` (bool) - Whether texture is loaded

---

### Animation Effects Components

**File:** `engine/components/include/graph_animation.hpp`

#### Rotation Speed

Auto-rotates an entity continuously.

```cpp
auto rotSpeed = rtype::engine::component::rotation_speed(90.0f);  // 90 degrees per second
```

#### Bobbing Motion

Creates a floating/bobbing effect.

```cpp
auto bob = rtype::engine::component::bobbing();
bob.amplitude = 10.0f;   // How far to bob (pixels)
bob.frequency = 2.0f;    // Bobbing speed (Hz)
```

#### Scrolling Background

Auto-scrolls backgrounds continuously.

```cpp
auto scroll = rtype::engine::component::scrolling_background();
scroll.scrollSpeed = {-50.0f, 0.0f};  // Scroll left at 50 pixels/second
scroll.autoScroll = true;
```

---

### Visual Effects Components

**File:** `engine/components/include/graph_effects.hpp`

#### Flash Effect

For damage/hit feedback.

```cpp
auto flash = rtype::engine::component::flash(0.2f, RED);  // Flash red for 0.2 seconds
flash.trigger();  // Activate flash
```

#### Shake Effect

Screen shake or entity shake.

```cpp
auto shake = rtype::engine::component::shake(5.0f, 0.3f);  // Shake with 5px amplitude for 0.3s
shake.trigger();  // Activate shake
```

#### Particle System

For explosions, trails, effects.

```cpp
// See particle system documentation (more complex)
auto particles = rtype::engine::component::particle_emitter();
particles.maxParticles = 100;
particles.emissionRate = 50.0f;
particles.startColor = YELLOW;
particles.endColor = RED;
```

---

### Camera Components

**File:** `engine/components/include/graph_camera.hpp`

#### Camera Target

Makes the camera follow an entity.

```cpp
auto camTarget = rtype::engine::component::camera_target({0.0f, 0.0f}, 0.1f);
camTarget.offset = {0.0f, -100.0f};  // Offset from target
camTarget.smoothing = 0.1f;           // Smooth follow (0-1)
camTarget.active = true;
```

#### Parallax Scrolling

Creates depth effect with background layers.

```cpp
// Background layer (moves slower)
auto parallaxBg = rtype::engine::component::parallax(0.5f, 0.5f);  // Half speed

// Foreground layer (moves faster)
auto parallaxFg = rtype::engine::component::parallax(1.5f, 1.5f);  // 1.5x speed
```

---

## Graphics Systems

Systems process components and handle the actual rendering or updates.

### Rendering Systems

**File:** `engine/systems/include/graph_render_sys.hpp`

#### Sprite Render System

```cpp
void sprite_render_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<sprite>& sprites
);
```

**Purpose:** Draws all entities with `sprite` and `transform2d` components.

**Usage:** Automatically called by the engine's render loop.

---

#### Animated Sprite Render System

```cpp
void animated_sprite_render_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<animated_sprite>& animations
);
```

**Purpose:** Draws the current frame of all animated sprites.

**Usage:** Call after `animation_system` updates frame indices.

---

#### Shape Render System

```cpp
void shape_render_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<shape_renderer>& shapes
);
```

**Purpose:** Renders geometric shapes (rectangles, circles, lines, triangles).

---

#### Text Render System

```cpp
void text_render_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<text_renderer>& texts
);
```

**Purpose:** Renders text strings at transformed positions.

---

#### Tiled Sprite Render System

```cpp
void tiled_sprite_render_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<tiled_sprite>& tiledSprites
);
```

**Purpose:** Draws repeating tiled textures for backgrounds.

---

### Animation Systems

**File:** `engine/systems/include/graph_animation_sys.hpp`

#### Animation System

```cpp
void animation_system(
    Registry& registry,
    hybrid_array<animated_sprite>& animations
);
```

**Purpose:** Updates animation frame indices based on time.

**Behavior:**
- Increments internal timer by `deltaTime`
- Advances frame when `timer >= frameTime`
- Loops or stops based on `loop` flag
- Respects `playing` flag

**Usage:** Call every frame before rendering.

---

#### Rotation Speed System

```cpp
void rotation_speed_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<rotation_speed>& rotationSpeeds
);
```

**Purpose:** Auto-rotates entities over time.

---

#### Bobbing System

```cpp
void bobbing_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<bobbing>& bobbings
);
```

**Purpose:** Creates floating/bobbing motion effect.

---

#### Scrolling Background System

```cpp
void scrolling_background_system(
    Registry& registry,
    hybrid_array<transform2d>& transforms,
    hybrid_array<scrolling_background>& scrollingBgs
);
```

**Purpose:** Auto-scrolls background entities.

---

## Usage Examples

### Example 1: Creating a Simple Sprite Entity

```cpp
#include "Registry.hpp"
#include "graph_comp.hpp"

// Create entity
auto entity = registry.spawn_entity();

// Add transform
registry.addComponent(entity, rtype::engine::component::transform2d(
    {100.0f, 200.0f},  // Position
    0.0f,               // Rotation
    {1.0f, 1.0f}       // Scale
));

// Add sprite
registry.addComponent(entity, 
    rtype::engine::component::sprite("assets/player.png")
);
```

**Result:** A sprite rendered at position (100, 200).

---

### Example 2: Creating an Animated Character

```cpp
// Create entity
auto player = registry.spawn_entity();

// Add transform
registry.addComponent(player, rtype::engine::component::transform2d({400.0f, 300.0f}));

// Add animated sprite (walk cycle)
registry.addComponent(player, rtype::engine::component::animated_sprite(
    "assets/player_walk.png",
    32,   // Frame width
    32,   // Frame height
    8,    // 8 frames
    12.0f // 12 FPS
));

// In your update loop:
// registry.run_system(animation_system);        // Update animations
// registry.run_system(animated_sprite_render_system);  // Render
```

---

### Example 3: Text with Effects

```cpp
auto textEntity = registry.spawn_entity();

// Position
registry.addComponent(textEntity, rtype::engine::component::transform2d({50.0f, 50.0f}));

// Text
registry.addComponent(textEntity, rtype::engine::component::text_renderer(
    "Game Over!",
    48,    // Font size
    RED    // Color
));

// Add flash effect
auto flash = rtype::engine::component::flash(0.5f, YELLOW);
registry.addComponent(textEntity, flash);

// Trigger flash
flash.trigger();
```

---

### Example 4: Scrolling Background

```cpp
auto background = registry.spawn_entity();

// Transform
registry.addComponent(background, rtype::engine::component::transform2d({0.0f, 0.0f}));

// Tiled sprite
Vector2 repeat = {10.0f, 10.0f};
registry.addComponent(background, 
    rtype::engine::component::tiled_sprite("assets/stars.png", repeat)
);

// Auto-scroll
auto scroll = rtype::engine::component::scrolling_background();
scroll.scrollSpeed = {-30.0f, 0.0f};  // Scroll left
scroll.autoScroll = true;
registry.addComponent(background, scroll);

// Add parallax for depth
registry.addComponent(background, rtype::engine::component::parallax(0.3f, 0.3f));
```

---

### Example 5: Shape with Rotation

```cpp
auto shapeEntity = registry.spawn_entity();

// Transform
registry.addComponent(shapeEntity, rtype::engine::component::transform2d({300.0f, 300.0f}));

// Circle shape
auto circle = rtype::engine::component::shape_renderer::circle(50.0f, GREEN);
circle.filled = false;
circle.thickness = 3.0f;
registry.addComponent(shapeEntity, circle);

// Auto-rotate
registry.addComponent(shapeEntity, rtype::engine::component::rotation_speed(180.0f));  // 180°/s
```

---

### Example 6: Complete Game Loop

```cpp
// In your game loop:
void GameLoop(rtype::engine::Registry& registry) {
    
    while (!WindowShouldClose()) {
        
        // === UPDATE PHASE ===
        registry.run_system(animation_system);
        registry.run_system(rotation_speed_system);
        registry.run_system(bobbing_system);
        registry.run_system(scrolling_background_system);
        
        // === RENDER PHASE ===
        BeginDrawing();
        ClearBackground(BLACK);
        
        // Render systems (order matters for layering)
        registry.run_system(tiled_sprite_render_system);      // Backgrounds first
        registry.run_system(shape_render_system);             // Shapes
        registry.run_system(sprite_render_system);            // Sprites
        registry.run_system(animated_sprite_render_system);   // Animated sprites
        registry.run_system(text_render_system);              // Text on top
        
        EndDrawing();
    }
}
```

---

## Best Practices

### 1. Component Organization

- **Keep components small and focused** - Each component should represent one concept
- **Use composition** - Combine multiple components for complex behaviors
- **Avoid logic in components** - Components should be pure data

### 2. System Order

Render systems should be called in this order for correct layering:
1. Backgrounds (tiled sprites, parallax layers)
2. Shapes
3. Sprites
4. Animated sprites
5. Effects (particles)
6. UI (text, buttons)

### 3. Performance

- **Minimize texture loads** - Load textures once, reuse across entities
- **Use sprite sheets** - Batch multiple sprites into one texture
- **Avoid unnecessary components** - Only add what you need
- **Layer-based rendering** - Use z-order components for depth sorting

### 4. Resource Management

- **Sprites are non-copyable** - Use move semantics or pointers
- **Textures auto-unload** - Component destructors handle cleanup
- **Check loaded flag** - Verify `sprite.loaded` before assuming texture exists

### 5. Transform Hierarchy

- Set `origin` for proper rotation (usually center of sprite)
- Use `scale` for size changes (affects sprite and children)
- `rotation` is in degrees, not radians
- `position` is in world coordinates

### 6. Animation Control

```cpp
// Pause animation
animatedSprite.playing = false;

// Resume
animatedSprite.playing = true;

// Reset to first frame
animatedSprite.currentFrameIndex = 0;
animatedSprite.timer = 0.0f;

// Play once (no loop)
animatedSprite.loop = false;
```

### 7. Visual Effects

- Use `flash` for damage feedback
- Use `shake` for impacts
- Combine multiple effects for rich visual feedback
- Remember to call `trigger()` to activate effects

---

## Additional Resources

- **ECS Registry Documentation** - See `engine.md`
- **Component Registration** - See `Components_registering.md`
- **Raylib Documentation** - [raylib.com](https://www.raylib.com/)
- **Network Graphics** - See `Documentation_réseau.md`

---

## Common Issues & Solutions

### Issue: Sprite not rendering

**Solution:**
- Ensure entity has both `transform2d` AND `sprite` components
- Check `sprite.loaded` is true
- Verify texture path is correct
- Confirm render system is being called

### Issue: Animation not playing

**Solution:**
- Verify `animation_system` is called before render system
- Check `animatedSprite.playing` is true
- Ensure `frameTime` is set correctly
- Verify sprite sheet dimensions match frame size

### Issue: Transform not applying

**Solution:**
- Check `scale` values (0 will make invisible)
- Verify `origin` point makes sense for your sprite
- Ensure transform is modified before render phase

### Issue: Z-ordering problems

**Solution:**
- Call render systems in correct order (see Best Practices)
- Consider using layered render system
- Render backgrounds first, UI last

---

**End of Graphics System Documentation**
