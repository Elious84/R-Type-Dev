# Particle System Debug Guide

## How the Explosion Should Work

When you press **B**, the following happens:

1. **Entity Creation**
   - A new entity is spawned at position (400, 300) - center of screen
   - A particle_emitter component is added to it

2. **Burst Configuration**
   - `burst = true` - Emit all particles at once
   - `oneShot = true` - Emit once then deactivate
   - `maxParticles = 100` - Create 100 particles
   - `velocity = {0, 0}` - No base velocity
   - `velocityVariation = {200, 200}` - Random velocity in all directions
   - `gravity = {0, 300}` - Particles fall down

3. **Particle Appearance**
   - Start: White, size 15
   - End: Orange transparent, size 2
   - Lifetime: 2 seconds
   - Should spread outward then fall

4. **What You Should See**
   - 100 white particles explode from center
   - They spread in all directions
   - Gravity pulls them down
   - They fade to orange and shrink
   - They disappear after 2 seconds

## Troubleshooting

### If you see NOTHING:

**Check 1: Are particles being created?**
- Look for console message: "BURST: Emitted X particles at (400, 300)"
- If you don't see this, the burst isn't triggering

**Check 2: Are particles being rendered?**
- The particle_render_system must be called BEFORE layered_shape_render_system
- Check Main.cpp render order

**Check 3: Are particles visible?**
- White particles on white background = invisible!
- Try changing background to BLACK in Main.cpp

### If continuous particles (orange fire) don't show:

**Check 1: Emitter is active**
- `pe->active = true` must be set

**Check 2: Emission rate**
- Should emit 30 particles/second
- Check console for any errors

**Check 3: Position**
- Emitter at (100, 500) - bottom left
- Particles go upward (negative Y velocity)

## Quick Fix

If nothing shows, try this in Main.cpp:

```cpp
// Change background to see white particles
BeginDrawing();
ClearBackground(BLACK);  // Changed from RAYWHITE
```

## Expected Behavior

### Continuous Emitter (Orange Fire)
- **Location**: Bottom-left corner (100, 500)
- **Appearance**: Orange particles rising up
- **Count**: ~60-80 particles visible at once
- **Behavior**: Continuous stream, affected by gravity

### Burst Emitter (Explosion)
- **Location**: Center (400, 300)
- **Appearance**: White particles exploding outward
- **Count**: 100 particles
- **Behavior**: One-time burst, falls with gravity, fades out

## Debug Commands

Add this to Main.cpp to see particle counts:

```cpp
// In render loop, after systems update
auto& emitters = registry.getComponents<COMPONENT::particle_emitter>();
int totalParticles = 0;
for (auto&& emitter : emitters) {
    if (emitter) {
        totalParticles += emitter->particles.size();
    }
}
DrawText(TextFormat("Particles: %d", totalParticles), 10, 200, 14, RED);
```

This will show you how many particles are active.

## Common Issues

1. **White on white** - Can't see white particles on white background
2. **Off-screen** - Particles might be spawning outside visible area
3. **Too fast** - Particles might be moving too fast to see
4. **Not rendering** - Render system not called or called in wrong order

## Solution

The most likely issue is **white particles on white background**. 

Change this line in Main.cpp:
```cpp
ClearBackground(RAYWHITE);  // OLD
ClearBackground(BLACK);     // NEW - See white particles!
```

Or change particle colors to be more visible:
```cpp
peBurst->startColor = {255, 0, 0, 255};  // RED instead of white
```
