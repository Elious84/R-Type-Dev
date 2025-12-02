# Graphics System Quick Reference

## Component Overview

### Transform & Position
- `transform2d` - Position, rotation, scale (new system)
- `position` - Simple x,y position (legacy system)

### Rendering
- `sprite` - Static texture rendering
- `animated_sprite` - Sprite sheet animation
- `shape_renderer` - Rectangles, circles, lines, triangles
- `text_renderer` - Text display
- `tiled_sprite` - Repeating textures
- `drawable` - Simple colored rectangle (legacy)

### Rendering Control
- `render_layer` - Z-order (0=back, higher=front)
- `visible` - Visibility flag for culling
- `alpha` - Opacity control (0.0-1.0)
- `flip` - Horizontal/vertical mirroring

### Animation & Effects
- `rotation_speed` - Auto-rotation
- `bobbing` - Floating/sine wave motion
- `scrolling_background` - Auto-scrolling
- `flash` - Damage flash effect
- `shake` - Screen shake effect

### Camera
- `camera_target` - Camera follow behavior
- `parallax` - Parallax scrolling layers

### UI
- `health_bar` - Visual health display

## System Quick Reference

### Rendering Systems (Use ONE of these approaches)

**Approach 1: Simple (No layers, no culling)**
```cpp
registry.addSystem<COMPONENT::position, COMPONENT::drawable>(SYSTEM::draw_system);
```

**Approach 2: Advanced (With layers and culling) - RECOMMENDED**
```cpp
// In render loop:
SYSTEM::layered_shape_render_system(registry);
SYSTEM::layered_sprite_render_system(registry);
SYSTEM::layered_animated_sprite_render_system(registry);
```

### Animation Systems
```cpp
registry.addSystem<COMPONENT::animated_sprite>(SYSTEM::animation_system);
registry.addSystem<COMPONENT::transform2d, COMPONENT::rotation_speed>(SYSTEM::rotation_speed_system);
registry.addSystem<COMPONENT::transform2d, COMPONENT::bobbing>(SYSTEM::bobbing_system);
registry.addSystem<COMPONENT::transform2d, COMPONENT::scrolling_background>(SYSTEM::scrolling_background_system);
```

### Camera Systems
```cpp
// Camera follow
Camera2D camera = {0};
camera.zoom = 1.0f;
registry.addSystem<COMPONENT::transform2d, COMPONENT::camera_target>(
    [&camera](auto& reg, auto& transforms, auto& targets) {
        SYSTEM::camera_follow_system(reg, transforms, targets, camera);
    }
);

// Parallax
registry.addSystem<COMPONENT::transform2d, COMPONENT::parallax>(
    [&camera](auto& reg, auto& transforms, auto& parallaxes) {
        SYSTEM::parallax_system(reg, transforms, parallaxes, camera);
    }
);

// Culling
registry.addSystem<COMPONENT::transform2d, COMPONENT::visible>(
    [&camera](auto& reg, auto& transforms, auto& visibles) {
        SYSTEM::culling_system(reg, transforms, visibles, camera, 800, 600);
    }
);
```

### Effects Systems
```cpp
registry.addSystem<COMPONENT::flash>(SYSTEM::flash_system);
registry.addSystem<COMPONENT::transform2d, COMPONENT::shake>(SYSTEM::shake_system);
registry.addSystem<COMPONENT::sprite, COMPONENT::alpha>(SYSTEM::alpha_system);
registry.addSystem<COMPONENT::sprite, COMPONENT::flip>(SYSTEM::flip_system);
```

### UI Systems
```cpp
registry.addSystem<COMPONENT::transform2d, COMPONENT::health_bar>(SYSTEM::health_bar_render_system);
```

## Common Patterns

### Creating a Sprite Entity
```cpp
auto entity = registry.spawnEntity();
registry.addComponent(entity, COMPONENT::transform2d{{100, 100}});
registry.addComponent(entity, COMPONENT::sprite{"assets/player.png"});
registry.addComponent(entity, COMPONENT::render_layer{1});
registry.addComponent(entity, COMPONENT::visible{true});
```

### Creating an Animated Entity
```cpp
auto entity = registry.spawnEntity();
registry.addComponent(entity, COMPONENT::transform2d{{200, 200}});
registry.addComponent(entity, COMPONENT::animated_sprite{"spritesheet.png", 32, 32, 8, 10.0f});
registry.addComponent(entity, COMPONENT::render_layer{1});
registry.addComponent(entity, COMPONENT::visible{true});
```

### Creating a Shape
```cpp
auto entity = registry.spawnEntity();
registry.addComponent(entity, COMPONENT::transform2d{{300, 300}});
registry.addComponent(entity, COMPONENT::shape_renderer::circle(50, RED));
registry.addComponent(entity, COMPONENT::render_layer{0});
registry.addComponent(entity, COMPONENT::visible{true});
```

### Adding Effects
```cpp
// Rotation
registry.addComponent(entity, COMPONENT::rotation_speed{90.0f}); // 90 deg/sec

// Bobbing
registry.addComponent(entity, COMPONENT::bobbing{10.0f, 2.0f}); // amplitude, frequency

// Flash on damage
auto& flash = registry.addComponent(entity, COMPONENT::flash{0.2f, WHITE});
flash.trigger(); // Activate the flash

// Transparency
registry.addComponent(entity, COMPONENT::alpha{0.5f}); // 50% opacity
```

## Performance Tips

1. **Use layered rendering** - It automatically skips invisible entities
2. **Use culling system** - Marks off-screen entities as invisible
3. **Group by layer** - Entities on same layer render together
4. **Minimize layer count** - 3-5 layers is usually enough (background, game, effects, UI)
5. **Reuse textures** - Multiple entities can share the same texture

## Render Order Example

```
Layer 0: Backgrounds, parallax layers
Layer 1: Game world, enemies, items
Layer 2: Player, important objects
Layer 3: Effects, particles
Layer 4: UI, HUD, text
```
