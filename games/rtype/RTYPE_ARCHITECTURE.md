# R-Type Game Architecture Design

## Overview

This document describes the comprehensive R-Type game implementation using the ECS (Entity Component System) architecture. The design follows data-driven principles with JSON for all game data and Lua for all behavior logic, making it designer-friendly and easy to extend.

## Design Philosophy

### Separation of Concerns
- **Components (JSON)**: Pure data structures with no logic
- **Systems (Engine)**: Pure logic that operates on components
- **Scripts (Lua)**: Entity-specific behaviors
- **Configuration (JSON)**: All game data, balancing, and progression

### Data-Driven Design
- Designers can modify enemies, weapons, and waves without touching code
- All numerical values (health, damage, speeds, timings) in JSON
- Behavior patterns parameterized through Lua script properties
- Level progression defined in configuration files

## Component Architecture

### Existing Components (Already in Engine)

#### Simulation Components
- **sim_position**: Entity position (x, y)
- **sim_proposed_position**: Next position before collision resolution
- **sim_velocity**: Movement velocity (x, y)
- **sim_health**: Health points and max health
- **sim_collision**: Collision detection state
- **sim_rectangular_hitbox**: Rectangle collision box (width, height)
- **sim_circular_hitbox**: Circle collision box (radius)
- **sim_layer**: Collision layers entity belongs to
- **sim_mask**: Collision layers entity can collide with
- **sim_decay**: Component removal after time (for projectiles)
- **sim_regen**: Health regeneration over time

#### Graphics Components
- **graph_drawable**: Simple colored rectangle rendering
- **graph_sprite**: Sprite image rendering
- **graph_animation**: Sprite animation frames
- **graph_effects**: Visual effects (particles, trails)
- **graph_transform**: Position, rotation, scale

#### Logic Components
- **logic_controllable**: Player input handling
- **logic_elapsed_time**: Time tracking since entity creation
- **logic_entity_spawner**: Automatic entity spawning
- **logic_life_time**: Entity destruction after time

#### Utility Components
- **utl_script**: Lua script file attachment

### New Components Needed (To Be Implemented by Engine Developers)

The current engine components are sufficient for a basic R-Type implementation, but the following components would enhance the game significantly:

#### 1. Weapon System Component (Recommended)
```cpp
struct weapon {
    std::string weapon_type;      // "normal", "laser", "missile", "spread"
    uint32_t power_level;          // 1-5 weapon power
    float fire_rate;               // Shots per second
    float last_fire_time;          // Time of last shot
    bool auto_fire;                // Continuous firing
    uint32_t ammo;                 // Ammo count (-1 for unlimited)
};
```
**JSON Schema:**
```json
{
  "weapon": {
    "weapon_type": "normal",
    "power_level": 1,
    "fire_rate": 3.0,
    "auto_fire": false,
    "ammo": -1
  }
}
```

#### 2. Power-up Component (Recommended)
```cpp
struct powerup {
    std::string powerup_type;     // "force", "speed", "weapon_upgrade", "life"
    float duration;                // Effect duration (0 for permanent)
    float value;                   // Power-up value (speed multiplier, weapon level, etc.)
};
```
**JSON Schema:**
```json
{
  "powerup": {
    "powerup_type": "weapon_upgrade",
    "duration": 0.0,
    "value": 1.0
  }
}
```

#### 3. Score Component (Recommended)
```cpp
struct score {
    uint32_t points;              // Total score points
    uint32_t value;               // Points awarded when destroyed
    float multiplier;             // Score multiplier
};
```
**JSON Schema:**
```json
{
  "score": {
    "points": 0,
    "value": 100,
    "multiplier": 1.0
  }
}
```

#### 4. Lives Component (Recommended)
```cpp
struct lives {
    uint32_t remaining;           // Lives remaining
    float respawn_time;           // Time until respawn
    bool invulnerable;            // Invulnerability frames
    float invuln_duration;        // Duration of invulnerability
};
```
**JSON Schema:**
```json
{
  "lives": {
    "remaining": 3,
    "respawn_time": 2.0,
    "invulnerable": false,
    "invuln_duration": 0.0
  }
}
```

#### 5. Pattern Movement Component (Optional)
```cpp
struct pattern_movement {
    std::string pattern;          // "sine", "cosine", "circle", "spiral", "dive"
    float amplitude;              // Movement amplitude
    float frequency;              // Movement frequency
    float phase;                  // Starting phase
};
```
**JSON Schema:**
```json
{
  "pattern_movement": {
    "pattern": "sine",
    "amplitude": 100.0,
    "frequency": 2.0,
    "phase": 0.0
  }
}
```

**NOTE**: While these components would improve the architecture, **we can implement a fully functional R-Type game without them** by using Lua scripts to manage weapon states, power-ups, scoring, and movement patterns. The scripts will handle this logic using entity properties and script-local state.

## Entity Architecture

### Entity Categories

#### 1. Player Entities
- **Player Ship**: Main player-controlled ship with weapons, health, lives
- **Force Pod**: Attachable shield/weapon module (R-Type signature mechanic)

#### 2. Enemy Entities
- **Basic Enemies**:
  - Patroller: Moves in simple patterns, low health
  - Dasher: Charges at player
  - Shooter: Fires projectiles while moving

- **Mid-Tier Enemies**:
  - Tank: High health, slow movement
  - Formation Leader: Leads enemy formations
  - Turret: Stationary, rapid fire

- **Mini-Boss**:
  - Formation Commander: Appears at wave end
  - Multiple weapon systems

- **Boss**:
  - Multi-phase health system
  - Multiple weak points
  - Complex attack patterns

#### 3. Projectile Entities
- **Player Projectiles**:
  - Normal bullet
  - Laser beam (continuous)
  - Missile (homing)
  - Spread shot

- **Enemy Projectiles**:
  - Enemy bullet
  - Aimed shot (targets player)
  - Spiral pattern
  - Bullet wall

#### 4. Power-up Entities
- **Force Pod**: Shield/weapon attachment
- **Speed Up**: Increase player speed
- **Weapon Upgrade**: Increase weapon power level
- **Missile**: Add missile weapon
- **Laser**: Add laser weapon
- **1-Up**: Extra life

#### 5. Environmental Entities
- **Background Layers**: Scrolling parallax backgrounds
- **Obstacles**: Destructible terrain
- **Hazards**: Environmental dangers (meteors, debris)

## Script Architecture

### Script Categories and Responsibilities

#### 1. Player Scripts
**player.lua**
- Input handling (movement, shooting, weapon switching)
- Weapon fire rate management
- Power-up collection detection
- Lives and respawn logic
- Screen boundary clamping

#### 2. Enemy AI Scripts
**enemy_patroller.lua**
- Simple sine wave movement
- Basic straight-line shooting

**enemy_dasher.lua**
- Detect player position
- Charge toward player
- Self-destruct on collision

**enemy_shooter.lua**
- Tracking player position
- Aimed shot firing
- Evasive movement patterns

**enemy_formation.lua**
- Formation position maintenance
- Synchronized movement
- Group attack patterns

**enemy_tank.lua**
- Slow, steady advance
- High health, low speed
- Burst fire patterns

#### 3. Boss Scripts
**boss_main.lua**
- Multi-phase health system
- Attack pattern switching based on health
- Weak point management
- Position control

#### 4. Projectile Scripts
**bullet_player.lua**
- Straight movement
- Screen boundary destruction

**bullet_enemy.lua**
- Aimed trajectory
- Pattern movement (spiral, wave)

**missile_homing.lua**
- Player tracking
- Acceleration toward target
- Turn rate limits

**laser_beam.lua**
- Continuous damage detection
- Visual beam rendering coordination

#### 5. Power-up Scripts
**powerup.lua**
- Floating movement pattern
- Collection detection
- Effect application on player

#### 6. Environment Scripts
**background_scroll.lua**
- Automatic scrolling
- Parallax speed calculation
- Looping/wrapping

## Wave/Level System

### Level Configuration Structure

Each level defines:
- Background layers and scroll speeds
- Wave sequence and timing
- Enemy spawn patterns
- Power-up drop rates
- Boss appearance conditions

### Wave Configuration

Each wave defines:
- Enemy types and counts
- Spawn timing and positions
- Formation patterns
- Completion criteria

### Spawn Patterns

Common spawn patterns:
- **Timed**: Spawn enemies at specific time intervals
- **Formation**: Spawn enemies in specific spatial patterns
- **Random**: Random enemy types from a pool
- **Scripted**: Specific sequence for dramatic moments

## File Organization

```
games/rtype/
├── RTYPE_ARCHITECTURE.md          # This file
├── rtype_config.json               # Main game configuration
├── entity_files/                   # Entity prefab definitions
│   ├── player/
│   │   ├── player.json            # Player ship
│   │   └── force_pod.json         # Force pod attachment
│   ├── enemies/
│   │   ├── basic/
│   │   │   ├── patroller.json
│   │   │   ├── dasher.json
│   │   │   └── shooter.json
│   │   ├── midtier/
│   │   │   ├── tank.json
│   │   │   ├── formation_leader.json
│   │   │   └── turret.json
│   │   ├── miniboss/
│   │   │   └── commander.json
│   │   └── boss/
│   │       └── boss_stage1.json
│   ├── projectiles/
│   │   ├── player/
│   │   │   ├── bullet_normal.json
│   │   │   ├── bullet_laser.json
│   │   │   ├── missile.json
│   │   │   └── bullet_spread.json
│   │   └── enemy/
│   │       ├── bullet_basic.json
│   │       ├── bullet_aimed.json
│   │       └── bullet_spiral.json
│   ├── powerups/
│   │   ├── force_pod.json
│   │   ├── speed_up.json
│   │   ├── weapon_upgrade.json
│   │   ├── missile.json
│   │   ├── laser.json
│   │   └── extra_life.json
│   ├── environment/
│   │   ├── background_far.json
│   │   ├── background_mid.json
│   │   ├── background_near.json
│   │   └── obstacle.json
│   └── spawners/
│       ├── wave1_spawner.json
│       ├── wave2_spawner.json
│       └── wave3_spawner.json
├── scripts/                        # Lua behavior scripts
│   ├── player/
│   │   └── player.lua
│   ├── enemies/
│   │   ├── patroller.lua
│   │   ├── dasher.lua
│   │   ├── shooter.lua
│   │   ├── tank.lua
│   │   ├── formation.lua
│   │   └── boss.lua
│   ├── projectiles/
│   │   ├── bullet.lua
│   │   ├── missile_homing.lua
│   │   └── laser.lua
│   ├── powerups/
│   │   └── powerup.lua
│   └── environment/
│       └── scroll.lua
├── levels/                         # Level configurations
│   ├── level1.json
│   ├── level2.json
│   └── level3.json
└── assets/                         # Game assets (sprites, sounds)
    ├── sprites/
    ├── sounds/
    └── music/
```

## Collision Layer System

### Layer Definitions
- **Layer 1**: Player and player projectiles
- **Layer 2**: Enemies and enemy projectiles
- **Layer 3**: Power-ups
- **Layer 4**: Environmental objects
- **Layer 5**: Boss weak points

### Mask Definitions
- **Player**: Can collide with Layer 2 (enemies), Layer 3 (power-ups), Layer 4 (environment)
- **Player Projectiles**: Can collide with Layer 2 (enemies), Layer 4 (destructible environment)
- **Enemies**: Can collide with Layer 1 (player projectiles), Layer 4 (environment)
- **Enemy Projectiles**: Can collide with Layer 1 (player)
- **Power-ups**: Can collide with Layer 1 (player)

## Game Flow

### 1. Initialization
- Load main configuration
- Load level 1 configuration
- Spawn player
- Initialize background layers
- Start first wave

### 2. Wave Progression
- Spawn enemies according to wave configuration
- Track enemy defeats
- When wave complete, start next wave
- Drop power-ups on enemy destruction

### 3. Boss Phase
- Spawn boss at specific wave
- Multi-phase health system
- Victory condition: Boss defeated
- Defeat condition: Player out of lives

### 4. Game Over Conditions
- **Victory**: All waves and boss defeated
- **Defeat**: Player lives reach zero

## Performance Considerations

### Entity Pooling
- Pre-create bullet pools to avoid runtime allocation
- Reuse destroyed entities instead of creating new ones
- Limit maximum simultaneous entities

### Spatial Optimization
- Destroy off-screen entities automatically
- Use screen boundaries to cull collision checks
- Limit enemy count per wave

### Script Optimization
- Cache frequently accessed components
- Minimize entity queries in Lua
- Use const getters when not modifying data
- Batch similar operations

## Extensibility

### Adding New Enemy Types
1. Create JSON entity prefab in `entity_files/enemies/`
2. Create Lua behavior script in `scripts/enemies/`
3. Add to wave configuration in `levels/`
4. No engine code changes required

### Adding New Weapons
1. Create projectile prefab in `entity_files/projectiles/player/`
2. Create projectile script in `scripts/projectiles/`
3. Update player script to spawn new weapon type
4. Add power-up prefab to enable weapon

### Adding New Levels
1. Create level configuration in `levels/`
2. Define wave sequence and spawn patterns
3. Add to main configuration entity list
4. No engine code changes required

## Testing Strategy

### Component Testing
- Validate JSON schemas load correctly
- Test component composition in prefabs
- Verify collision layers and masks

### Script Testing
- Test enemy AI movement patterns
- Verify player controls and shooting
- Test power-up collection
- Validate boss phase transitions

### Integration Testing
- Test full wave progression
- Verify game over conditions
- Test performance with maximum entities
- Validate save/load (if implemented)

## Future Enhancements

### Recommended Engine Additions
1. **Animation System**: Frame-based sprite animation
2. **Particle System**: Explosion and trail effects
3. **Audio System Integration**: Sound effects and music
4. **Score Persistence**: Save high scores
5. **Network Multiplayer**: 2-player cooperative mode

### Game Feature Additions
1. Multiple player ships with different characteristics
2. Branching level paths
3. Secret areas and bonus stages
4. Achievement system
5. Difficulty settings

## Conclusion

This architecture provides a complete, data-driven R-Type game implementation that:
- Separates data (JSON) from logic (Lua) from engine (C++)
- Empowers designers to modify gameplay without coding
- Scales to complex enemy behaviors and patterns
- Maintains performance through ECS principles
- Allows easy extension with new content

The implementation uses only existing engine components with Lua scripts handling weapon management, power-up logic, and complex behaviors, demonstrating the power and flexibility of the data-driven ECS architecture.
