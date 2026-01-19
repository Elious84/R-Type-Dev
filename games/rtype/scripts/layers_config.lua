-- Layer Configuration
-- Centralized layer IDs for the game
-- Change these values here and they will be used everywhere
--
-- NOTE: When changing layer IDs here, also update the corresponding
-- JSON entity files (players.json, enemies.json, walls.json, etc.)
-- JSON files use these IDs in "layer" and "mask" components.

-- Only initialize if not already set (allows single definition)
if not _G.LAYERS then
    _G.LAYERS = {
        BACKGROUND = 0,    -- Background elements
        PLAYER = 1,        -- Player entities
        ENEMY = 2,         -- Enemy entities
        PROJECTILE = 3,    -- Bullets, lasers, etc.
        ENEMY_PROJECTILE = 4,  -- Enemy projectiles
        WALL = 5,          -- Walls and obstacles
        BONUS = 6,         -- Bonus items (power-ups, shields)
        SHIELD = 7,        -- Shield effects
        EFFECT = 8,        -- Visual effects (explosions, particles)
        BOSS = 9,          -- Boss entities (for win condition tracking)
    }
end

-- Shortcut for easy access
LAYERS = _G.LAYERS
