# R-Type Designer Guide

Quick reference for game designers to modify and extend the R-Type game without programming knowledge.

## How to Modify Existing Entities

### Changing Enemy Stats

Open any enemy JSON file (e.g., `entity_files/enemies/basic/patroller.json`):

```json
{
    "components": {
        "health": {
            "points": 20,      // ← Change this to make enemy tougher/weaker
            "maxPoints": 20
        },
        "velocity": {
            "x": -100.0,       // ← Change this to make enemy faster/slower
            "y": 0.0
        },
        "drawable": {
            "width": 35.0,     // ← Change size
            "height": 35.0,
            "r": 255,          // ← Change color (Red)
            "g": 50,           // ← (Green)
            "b": 50            // ← (Blue)
        }
    }
}
```

### Changing Wave Difficulty

Open spawner files (e.g., `entity_files/spawners/wave1_spawner.json`):

```json
{
    "entity_spawner": {
        "amount": 10,           // ← How many enemies to spawn
        "spawnInterval": 2.0    // ← Seconds between each spawn
    }
}
```

**Examples:**
- More challenging: `"amount": 20, "spawnInterval": 1.0` (20 enemies, spawn every 1 second)
- Easier: `"amount": 5, "spawnInterval": 5.0` (5 enemies, spawn every 5 seconds)

### Changing Player Stats

Open `entity_files/player/player.json` and modify:
- `health.points`: Player max health
- `drawable.width/height`: Player size (affects hitbox)

Open `scripts/player/player.lua` and modify these values:
```lua
local player_state = {
    lives = 3,              -- ← Starting lives
    speed = 250.0,          -- ← Movement speed
    weapon_level = 1        -- ← Starting weapon power
}

local WEAPON_CONFIGS = {
    normal = {
        fire_rate = 0.15,       -- ← Shots per second
        bullet_speed = 400.0,   -- ← How fast bullets move
        damage_multiplier = 1.0 -- ← Damage scaling
    }
}
```

## Creating New Content

### Adding a New Enemy Type

1. **Copy an existing enemy file** that's similar to what you want:
   ```bash
   cp entity_files/enemies/basic/patroller.json entity_files/enemies/basic/my_new_enemy.json
   ```

2. **Edit the JSON file**:
   ```json
   {
       "entities": [{
           "name": "MyNewEnemy",  // ← Change name
           "components": {
               "position": {"x": 800.0, "y": 200.0},
               "health": {"points": 30, "maxPoints": 30},  // ← Adjust stats
               "velocity": {"x": -120.0, "y": 0.0},         // ← Change speed
               "drawable": {
                   "width": 45.0,
                   "height": 40.0,
                   "r": 100, "g": 200, "b": 100  // ← New color
               },
               "script": {"file": "enemies/patroller.lua"}  // ← Reuse existing AI
           }
       }]
   }
   ```

3. **Add to a spawner** to make it appear in game:
   ```json
   // In entity_files/spawners/wave1_spawner.json
   {
       "entityComponents": {
           // Copy all components from your new enemy here
       }
   }
   ```

### Adding a New Wave

1. **Create new spawner file**:
   ```bash
   cp entity_files/spawners/wave1_spawner.json entity_files/spawners/wave4_spawner.json
   ```

2. **Edit spawn patterns** - mix and match enemies:
   ```json
   {
       "entities": [
           {
               "name": "Wave4PatrollerSpawner",
               "entity_spawner": {
                   "amount": 15,
                   "spawnInterval": 1.5,
                   "entityComponents": {
                       // Enemy definition here
                   }
               }
           }
       ]
   }
   ```

3. **Add to main config** in `rtype_game_config.json`:
   ```json
   {
       "entity_config": [
           "entity_files/spawners/wave1_spawner.json",
           "entity_files/spawners/wave4_spawner.json"  // ← Add your new wave
       ]
   }
   ```

### Creating New Weapons

To add a new weapon type, edit `scripts/player/player.lua`:

```lua
local WEAPON_CONFIGS = {
    normal = { ... },
    laser = { ... },
    my_new_weapon = {           // ← Add new weapon
        fire_rate = 0.1,        // Fast firing
        bullet_speed = 600.0,   // Very fast
        bullet_width = 30.0,
        bullet_height = 2.0,
        damage_multiplier = 2.5
    }
}
```

Then update the weapon switching logic:
```lua
if input == KEYS.WEAPON_SWITCH then
    if player_state.weapon_type == "spread" then
        player_state.weapon_type = "my_new_weapon"  // ← Add to cycle
    elseif player_state.weapon_type == "my_new_weapon" then
        player_state.weapon_type = "normal"
    -- ... rest of cycle
end
```

## Color Reference

RGB values range from 0-255:

| Color          | R   | G   | B   | Visual        |
|----------------|-----|-----|-----|---------------|
| Red            | 255 | 0   | 0   | Enemy         |
| Green          | 0   | 255 | 0   | Player/Powerup|
| Blue           | 0   | 0   | 255 | Shields       |
| Yellow         | 255 | 255 | 0   | Spread weapon |
| Cyan           | 0   | 255 | 255 | Laser         |
| Magenta        | 255 | 0   | 255 | Boss/Powerup  |
| Orange         | 255 | 100 | 0   | Missile       |
| White          | 255 | 255 | 255 | Normal bullet |
| Gray           | 150 | 150 | 150 | Tank enemy    |

## Balancing Guide

### Enemy Health Values
- **Basic enemies**: 15-25 HP (1-2 shots to kill)
- **Mid-tier enemies**: 40-80 HP (3-5 shots to kill)
- **Mini-boss**: 150-200 HP
- **Boss**: 300-500 HP

### Speed Values
- **Player**: 200-300 units/second
- **Slow enemies**: 40-60 units/second
- **Normal enemies**: 80-120 units/second
- **Fast enemies**: 150-200 units/second
- **Bullets**: 300-500 units/second

### Fire Rates
- **Fast**: 0.08 seconds (12.5 shots/second)
- **Normal**: 0.15 seconds (6.7 shots/second)
- **Slow**: 0.3 seconds (3.3 shots/second)

### Spawn Rates
- **Continuous**: 1.0-2.0 seconds between spawns
- **Waves**: 3.0-5.0 seconds between spawns
- **Boss**: Single spawn at specific time

## Common Modifications

### Make Game Easier
1. Increase player lives: `lives = 5` in player.lua
2. Increase player health: `"points": 150` in player.json
3. Reduce enemy spawn rates: `"spawnInterval": 5.0`
4. Reduce enemy health: `"points": 10`
5. Increase weapon fire rate: `fire_rate = 0.05`

### Make Game Harder
1. Reduce player lives: `lives = 1`
2. Reduce player health: `"points": 50`
3. Increase enemy spawn rates: `"spawnInterval": 0.5`
4. Increase enemy health: `"points": 50`
5. Reduce weapon fire rate: `fire_rate = 0.3`

### Change Visual Style
1. **Bright colorful**: Use saturated colors (255, 0, 0)
2. **Dark moody**: Use muted colors (100, 50, 50)
3. **Neon**: Cyan (0, 255, 255), Magenta (255, 0, 255)
4. **Military**: Greens and browns (100, 150, 50)

## Testing Your Changes

After modifying files:

```bash
# From build directory
./bin/engine -c ../games/rtype/rtype_game_config.json
```

**Important**: Save your JSON files before testing. The game reads files on startup.

## File Organization

```
entity_files/
├── player/          ← Player ship definition
├── enemies/         ← All enemy types
│   ├── basic/       ← Weak enemies (copy these for new types)
│   ├── midtier/     ← Stronger enemies
│   └── boss/        ← Boss enemies
├── powerups/        ← Collectible power-ups
├── environment/     ← Background layers
└── spawners/        ← Wave configurations (edit these for difficulty)

scripts/
├── player/          ← Player behavior (weapon stats here)
├── enemies/         ← Enemy AI (movement patterns)
├── projectiles/     ← Bullet behaviors
├── powerups/        ← Power-up collection
└── environment/     ← Background scrolling
```

## JSON Syntax Tips

**Valid JSON:**
```json
{
    "name": "Enemy",
    "health": 50,
    "colors": [255, 0, 0]
}
```

**Common Mistakes:**
```json
{
    "name": "Enemy",      // ✗ No comments in JSON!
    "health": 50,         // ✗ No trailing commas!
}
```

**Use a JSON validator** before running the game:
- https://jsonlint.com/
- Or use VSCode with JSON extension

## Quick Reference: Component Types

| Component            | Purpose                    | Key Fields           |
|---------------------|----------------------------|----------------------|
| `position`          | Location on screen         | x, y                 |
| `velocity`          | Movement speed             | x, y                 |
| `health`            | Hit points                 | points, maxPoints    |
| `drawable`          | Visual appearance          | width, height, r,g,b |
| `rectangular_hitbox`| Collision detection        | width, height        |
| `script`            | Behavior script            | file                 |
| `entity_spawner`    | Auto-spawn entities        | amount, spawnInterval|
| `life_time`         | Auto-destroy after time    | time                 |
| `layer`             | Collision layer            | ids (array)          |
| `mask`              | What to collide with       | ids (array)          |

## Getting Help

If something doesn't work:
1. Check JSON syntax with validator
2. Check file paths are correct
3. Verify component names match exactly
4. Check console for error messages
5. Compare with working example files

## Example: Complete New Enemy

Here's a complete example of creating a "Fast Zigzag Enemy":

**File**: `entity_files/enemies/basic/zigzag.json`
```json
{
    "entities": [{
        "name": "EnemyZigzag",
        "components": {
            "position": {"x": 800.0, "y": 300.0},
            "proposed_position": {"x": 800.0, "y": 300.0},
            "velocity": {"x": -150.0, "y": 0.0},
            "health": {"points": 18, "maxPoints": 18},
            "drawable": {
                "width": 28.0,
                "height": 28.0,
                "r": 200, "g": 100, "b": 200
            },
            "collision": {},
            "rectangular_hitbox": {"width": 28, "height": 28},
            "layer": {"ids": [2]},
            "mask": {"ids": [1]},
            "script": {"file": "enemies/patroller.lua"},
            "elapsed_time": {}
        }
    }]
}
```

This creates a purple, medium-sized, fast enemy that uses the sine wave pattern. Fast, easy, no code!

---

**Remember**: You can modify any number value or color. Experiment! The engine will handle the rest.
