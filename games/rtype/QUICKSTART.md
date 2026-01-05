# R-Type Quick Start Guide

Get the R-Type game running in 5 minutes!

## Running the Game

### Step 1: Build the Engine (if not already built)
```bash
cd /home/lycoris/anneeTek3/RType/R-Type-Dev
cmake --build build --parallel
```

### Step 2: Launch the Game
```bash
cd /home/lycoris/anneeTek3/RType/R-Type-Dev/build
./bin/engine -c ../games/rtype/rtype_game_config.json
```

### Step 3: Play!
- **Arrow Keys**: Move your ship
- **Space**: Fire weapon
- **W**: Switch weapons

## What You'll See

1. **Three background layers** scrolling left (dark blue shades)
2. **Green player ship** at the left side of screen
3. **Red enemies** appearing from the right side
4. **White/colored bullets** when you shoot

## First Game Session

### Wave 1 (First 30 seconds)
- Red patroller enemies moving in sine waves
- Orange dasher enemies charging at you
- Shoot them down with Space!

### Wave 2 (Next 35 seconds)
- Purple shooter enemies that fire back
- Gray tank enemies with more health

### Wave 3 (Boss Fight)
- Huge red boss appears from the right
- Dodge its bullet patterns
- Defeat it to win!

## Weapons Guide

Press **W** to cycle through weapons:

1. **Normal** (White bullets): Balanced, good fire rate
2. **Laser** (Cyan bullets): Fast, high damage
3. **Missile** (Orange bullets): Powerful, slower
4. **Spread** (Yellow bullets): 3-way shot

## Lives System

- You start with **3 lives**
- Colliding with enemies costs a life
- You respawn after 2 seconds
- You're invulnerable for 3 seconds (ship blinks white)
- Game over when lives reach 0

## Power-ups (Collectibles)

Flying colored squares:
- **Gold**: Weapon upgrade
- **Green**: Speed boost
- **Magenta**: Extra life

## Quick Tips

1. **Stay mobile**: Don't stop moving!
2. **Watch bullet patterns**: Boss attacks in phases
3. **Use spread weapon**: Great for crowds
4. **Switch weapons**: Different situations need different weapons
5. **Dodge first**: Don't try to shoot everything

## Troubleshooting

### Game won't start
```bash
# Make sure you're in the build directory
cd /home/lycoris/anneeTek3/RType/R-Type-Dev/build

# Check the engine exists
ls -la bin/engine

# Try running with full path
./bin/engine -c ../games/rtype/rtype_game_config.json
```

### No enemies appear
- Wait 2 seconds for first spawn
- Check console for errors
- Verify spawner files exist in `entity_files/spawners/`

### Controls don't work
- Arrow keys: 265 (up), 264 (down), 262 (left), 263 (right)
- Space: 32
- Make sure window has focus

### Game is too hard/easy
Edit `/home/lycoris/anneeTek3/RType/R-Type-Dev/games/rtype/scripts/player/player.lua`:
```lua
-- Line 13-19: Change these values
lives = 5,              -- More lives = easier
speed = 300.0,          -- Higher speed = easier to dodge
weapon_level = 3        -- Higher level = more damage
```

Or edit enemy spawners to change difficulty:
```bash
nano /home/lycoris/anneeTek3/RType/R-Type-Dev/games/rtype/entity_files/spawners/wave1_spawner.json
# Change "amount" (fewer = easier) and "spawnInterval" (higher = easier)
```

## File Locations

### Configuration
- Main config: `games/rtype/rtype_game_config.json`
- Player stats: `games/rtype/scripts/player/player.lua`
- Wave spawners: `games/rtype/entity_files/spawners/`

### Enemies
- Basic enemies: `games/rtype/entity_files/enemies/basic/`
- Strong enemies: `games/rtype/entity_files/enemies/midtier/`
- Boss: `games/rtype/entity_files/enemies/boss/`

### Documentation
- **RTYPE_ARCHITECTURE.md**: Complete technical design
- **DESIGNER_GUIDE.md**: How to modify the game
- **README.md**: Full feature documentation
- **DELIVERABLES.md**: What was implemented

## Next Steps

### For Players
1. Try different weapon combinations
2. Learn enemy patterns
3. Reach the boss and defeat it!

### For Designers
1. Read **DESIGNER_GUIDE.md** to modify enemies
2. Adjust difficulty in spawner files
3. Create new enemy types by copying existing ones

### For Developers
1. Read **RTYPE_ARCHITECTURE.md** for full design
2. Add new Lua scripts for custom behaviors
3. Extend with new components (see architecture doc)

## Common Modifications

### Make Player Faster
Edit `games/rtype/scripts/player/player.lua`, line 16:
```lua
speed = 350.0,  -- Change from 250.0
```

### Add More Starting Lives
Edit `games/rtype/scripts/player/player.lua`, line 13:
```lua
lives = 5,  -- Change from 3
```

### Make Enemies Weaker
Edit any enemy JSON, change health:
```json
"health": {"points": 10, "maxPoints": 10}  // Was 20
```

### Spawn More Enemies
Edit spawner JSON:
```json
"amount": 20,           // Was 10
"spawnInterval": 1.0    // Was 2.0 (faster spawning)
```

## Performance

Typical performance:
- 60 FPS target
- ~150 entities max
- Smooth scrolling
- No lag with proper cleanup

If experiencing lag:
- Reduce enemy spawn amounts
- Increase spawn intervals
- Check console for errors

## Getting Help

1. Check error messages in console
2. Verify JSON syntax with https://jsonlint.com/
3. Compare your changes with original files
4. Read the documentation files

## Have Fun!

Enjoy the classic R-Type experience! This is a complete, data-driven implementation where you can modify almost anything without touching engine code.

**Pro tip**: Master the weapon switching. The right weapon at the right time makes all the difference!

---

**Documentation**: See README.md for full documentation
**Modifications**: See DESIGNER_GUIDE.md for customization
**Architecture**: See RTYPE_ARCHITECTURE.md for technical details
