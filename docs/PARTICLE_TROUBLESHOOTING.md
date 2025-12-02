# Particle System Troubleshooting

## Current Status

Particles are being created (counter increases) but not visible on screen.

## Debug Steps Added

1. **Big red circle at center (400, 300)** - Verifies rendering pipeline works
2. **Particle counter** - Shows particles are created
3. **Console logging** - Shows how many particles are rendered each second

## What to Check

### When you run the program:

1. **Do you see the big red circle at center?**
   - YES → Rendering works, particle issue is specific
   - NO → General rendering problem

2. **Does particle counter increase when you press B?**
   - YES → Particles are being created
   - NO → Particle creation is broken

3. **Does console show "Rendered X particles"?**
   - YES → Render system is being called
   - NO → Render system not called

## Possible Issues

### Issue 1: Particles off-screen
**Symptom:** Counter increases, console shows rendering, but nothing visible
**Cause:** Particles spawning at wrong position or moving too fast
**Fix:** Check particle positions are within 0-800, 0-600

### Issue 2: Particles too small
**Symptom:** Counter increases but particles invisible
**Cause:** Size too small or shrinking too fast
**Fix:** Increased startSize to 20, endSize to 5

### Issue 3: Particles wrong color
**Symptom:** Particles blend with background
**Cause:** Color matches background
**Fix:** Using WHITE on DARKGRAY background

### Issue 4: Draw calls not working
**Symptom:** Everything else renders but not particles
**Cause:** DrawCircle/DrawRectangle not working in particle loop
**Fix:** Test with simple DrawCircle outside loop (DONE - red circle at center)

## Next Steps

If particles still not visible after these changes:

1. **Simplify particle_render_system** - Draw ONE hardcoded circle
2. **Check particle data** - Print first particle position/size/color
3. **Test without switch statement** - Use only CIRCLE shape
4. **Check if particles are active** - Print particle.active status

## Test Code

Add this to particle_render_system to force draw a test particle:

```cpp
// FORCE DRAW TEST PARTICLE
DrawCircle(400, 300, 30, GREEN);  // Should always be visible
```

If you see the green circle, rendering works and the issue is with particle data.
If you don't see it, there's a rendering pipeline issue.
