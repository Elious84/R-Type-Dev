# Rotation Fix for Shape Renderer

## Problem
The rotating square wasn't rotating because `DrawRectangleRec()` doesn't support rotation.

## Solution
Changed both layered and non-layered shape renderers to use `DrawRectanglePro()` which supports rotation.

## Changes Made

### 1. Updated `layered_shape_render_system` (engine/systems/src/graph_layered_render.cpp)
```cpp
// Before:
DrawRectangleRec(rect, shape->color);

// After:
DrawRectanglePro(rect, transform->origin, transform->rotation, shape->color);
```

### 2. Updated `shape_render_system` (engine/systems/src/graph_render_sys.cpp)
```cpp
// Before:
DrawRectangleRec(rect, shape.color);

// After:
DrawRectanglePro(rect, transform.origin, transform.rotation, shape.color);
```

### 3. Set Origin Point for Rotating Square (engine/Main.cpp)
```cpp
auto& rotTransform = registry.addComponent(rotating, COMPONENT::transform2d{{300, 200}});
rotTransform->origin = {30, 30}; // Rotate around center (half of 60x60)
```

## How It Works

**DrawRectanglePro Parameters:**
- `Rectangle rect` - Position and size
- `Vector2 origin` - Rotation pivot point (relative to rect position)
- `float rotation` - Rotation angle in degrees
- `Color color` - Fill color

**Origin Point:**
- `{0, 0}` = Rotate around top-left corner
- `{width/2, height/2}` = Rotate around center
- For a 60x60 square: `{30, 30}` = center rotation

## Result
✅ The green square now rotates smoothly at 90 degrees per second around its center point.

## Applies To
- All rectangle shapes with `transform2d.rotation` != 0
- Both layered and non-layered rendering systems
- Filled and outlined rectangles

## Note
Circles don't need rotation support since they look the same at any angle. Lines and triangles could be enhanced similarly if needed.
