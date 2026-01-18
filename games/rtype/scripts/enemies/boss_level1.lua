-- Boss Level 1 Script
-- Two-phase boss with projectiles and minion spawning
-- Phase 1 (100%-50% HP): Projectile-only spread attacks
-- Phase 2 (50%-0% HP): Minions + aimed projectiles

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- ============================================================================
-- CONFIGURATION
-- ============================================================================

-- Boss sprite dimensions (4 columns x 9 rows)
local FRAME_WIDTH = 163
local FRAME_HEIGHT = 214
local FRAME_COLS = 4
local FRAME_ROWS = 9
local TOTAL_FRAMES = FRAME_COLS * FRAME_ROWS  -- 36 frames
local ANIM_SPEED = 0.1  -- Seconds per frame
local BOSS_SCALE = 2.5  -- Scale factor for the boss sprite

local BOSS_WIDTH = FRAME_WIDTH * BOSS_SCALE   -- 408
local BOSS_HEIGHT = FRAME_HEIGHT * BOSS_SCALE -- 535

-- Health (must match bullet.lua ENEMY_MAX_HEALTH pattern)
local MAX_HEALTH = 100
local PHASE_2_THRESHOLD = 0.5  -- 50% health triggers phase 2

-- Movement
local SCROLL_SPEED = -156.25
local ENTRY_TARGET_X = 500     -- Stop scrolling at this X position
local BOB_AMPLITUDE = 0        -- Disabled - boss fills screen height
local BOB_SPEED = 0            -- Disabled - boss fills screen height

-- Phase 1: Projectile spread attacks only
local P1_FIRE_RATE = 2.5           -- Seconds between shots
local P1_SPREAD_COUNT = 3          -- Number of projectiles in spread
local P1_SPREAD_ANGLE = 30         -- Total spread angle in degrees
local PROJECTILE_SPEED = 180       -- Projectile speed

-- Phase 2: Minions + reduced aimed projectiles
local P2_FIRE_RATE = 3.5           -- Slower fire rate
local P2_MINION_SPAWN_RATE = 4.0   -- Seconds between minion spawns
local P2_MAX_MINIONS = 3           -- Max concurrent minions

-- Health bar UI
local HEALTH_BAR_WIDTH = 400
local HEALTH_BAR_HEIGHT = 20
local HEALTH_BAR_X = 200  -- Centered: (800 - 400) / 2
local HEALTH_BAR_Y = 30   -- Top of screen
local HEALTH_BAR_BORDER = 3

-- Projectile size (colored square)
local PROJ_SIZE = 20

-- Minion size (colored square)
local MINION_SIZE = 40

-- ============================================================================
-- GLOBAL TRACKING
-- ============================================================================

-- Initialize global tables if not exists
if not _G.enemy_health then
    _G.enemy_health = {}
end

if not _G.boss_minion_count then
    _G.boss_minion_count = 0
end

-- ============================================================================
-- STATE
-- ============================================================================

local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            initialized = false,
            phase = 1,

            -- Entry animation
            entering = true,

            -- Movement
            base_y = nil,
            bob_time = 0,

            -- Attack timers
            fire_timer = 0,
            minion_timer = 0,

            -- Health bar
            health_bar_spawned = false,
            health_bar_timer = 0,

            -- Phase transition
            phase_transition_done = false,

            -- Sprite animation
            anim_timer = 0,
            anim_frame = 0
        }
    end
    return states[id]
end

-- ============================================================================
-- HEALTH BAR UI
-- ============================================================================

local function spawn_health_bar_background()
    -- Dark border/background
    spawn(
        '{'
        .. '"position": { "x": ' .. (HEALTH_BAR_X - HEALTH_BAR_BORDER) .. ', "y": ' .. (HEALTH_BAR_Y - HEALTH_BAR_BORDER) .. ' },'
        .. '"proposed_position": { "x": ' .. (HEALTH_BAR_X - HEALTH_BAR_BORDER) .. ', "y": ' .. (HEALTH_BAR_Y - HEALTH_BAR_BORDER) .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. (HEALTH_BAR_WIDTH + HEALTH_BAR_BORDER * 2) .. ', "height": ' .. (HEALTH_BAR_HEIGHT + HEALTH_BAR_BORDER * 2) .. ', "r": 30, "g": 30, "b": 30 },'
        .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] }'
        .. '}'
    )

    -- Empty bar background (dark red)
    spawn(
        '{'
        .. '"position": { "x": ' .. HEALTH_BAR_X .. ', "y": ' .. HEALTH_BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. HEALTH_BAR_X .. ', "y": ' .. HEALTH_BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. HEALTH_BAR_WIDTH .. ', "height": ' .. HEALTH_BAR_HEIGHT .. ', "r": 80, "g": 20, "b": 20 },'
        .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] }'
        .. '}'
    )
end

local function spawn_health_bar_fill(health_percent)
    local fill_width = math.max(1, math.floor(health_percent * HEALTH_BAR_WIDTH))

    -- Simple green color for health
    local r = 50
    local g = 200
    local b = 50

    -- Spawn fill bar (short life so old bars don't stack)
    spawn(
        '{'
        .. '"position": { "x": ' .. HEALTH_BAR_X .. ', "y": ' .. HEALTH_BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. HEALTH_BAR_X .. ', "y": ' .. HEALTH_BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. fill_width .. ', "height": ' .. HEALTH_BAR_HEIGHT .. ', "r": ' .. r .. ', "g": ' .. g .. ', "b": ' .. b .. ' },'
        .. '"life_time": { "time": 0.1 },'
        .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] }'
        .. '}'
    )
end

-- ============================================================================
-- PLAYER FINDING
-- ============================================================================

local function find_nearest_player(my_pos)
    local players = get_entities_by_layer(LAYERS.PLAYER)
    local nearest = nil
    local min_dist = math.huge

    for _, player_id in ipairs(players) do
        local ok, player_pos = pcall(function()
            local p = get_position(player_id)
            local _ = p.x
            return p
        end)

        if ok and player_pos then
            local dx = player_pos.x - my_pos.x
            local dy = player_pos.y - my_pos.y
            local dist = math.sqrt(dx * dx + dy * dy)

            if dist < min_dist then
                min_dist = dist
                nearest = {
                    id = player_id,
                    x = player_pos.x,
                    y = player_pos.y,
                    dist = dist,
                    dx = dx,
                    dy = dy
                }
            end
        end
    end

    return nearest
end

-- ============================================================================
-- ATTACK PATTERNS
-- ============================================================================

local function spawn_projectile(boss_pos, angle)
    local rad = math.rad(angle)
    local vel_x = math.cos(rad) * PROJECTILE_SPEED
    local vel_y = math.sin(rad) * PROJECTILE_SPEED

    -- Spawn from boss left side, center height
    local spawn_x = boss_pos.x - 10
    local spawn_y = boss_pos.y + BOSS_HEIGHT / 2

    spawn(
        '{'
        .. '"position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"proposed_position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
        .. '"drawable": { "width": ' .. PROJ_SIZE .. ', "height": ' .. PROJ_SIZE .. ', "r": 255, "g": 200, "b": 50 },'
        .. '"collision": {},'
        .. '"rectangular_hitbox": { "width": ' .. PROJ_SIZE .. ', "height": ' .. PROJ_SIZE .. ' },'
        .. '"layer": { "ids": [' .. LAYERS.ENEMY_PROJECTILE .. '] },'
        .. '"mask": { "ids": [' .. LAYERS.PLAYER .. '] },'
        .. '"script": { "file": "enemies/boss_projectile.lua" }'
        .. '}'
    )
end

local function fire_spread_pattern(boss_pos, spread_count, spread_angle)
    local base_angle = 180  -- Firing left
    local angle_step = spread_angle / (spread_count - 1)
    local start_angle = base_angle - spread_angle / 2

    for i = 0, spread_count - 1 do
        local angle = start_angle + (i * angle_step)
        spawn_projectile(boss_pos, angle)
    end
end

local function spawn_aimed_projectile(boss_pos, dir_x, dir_y)
    local vel_x = dir_x * PROJECTILE_SPEED
    local vel_y = dir_y * PROJECTILE_SPEED

    local spawn_x = boss_pos.x - 10
    local spawn_y = boss_pos.y + BOSS_HEIGHT / 2

    spawn(
        '{'
        .. '"position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"proposed_position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
        .. '"drawable": { "width": ' .. PROJ_SIZE .. ', "height": ' .. PROJ_SIZE .. ', "r": 255, "g": 200, "b": 50 },'
        .. '"collision": {},'
        .. '"rectangular_hitbox": { "width": ' .. PROJ_SIZE .. ', "height": ' .. PROJ_SIZE .. ' },'
        .. '"layer": { "ids": [' .. LAYERS.ENEMY_PROJECTILE .. '] },'
        .. '"mask": { "ids": [' .. LAYERS.PLAYER .. '] },'
        .. '"script": { "file": "enemies/boss_projectile.lua" }'
        .. '}'
    )
end

local function fire_aimed_pattern(boss_pos, player)
    if not player then
        -- No player, fire straight left
        spawn_projectile(boss_pos, 180)
        return
    end

    -- Calculate normalized direction to player
    local dist = player.dist
    if dist < 1 then dist = 1 end
    local dir_x = player.dx / dist
    local dir_y = player.dy / dist

    -- Fire main shot toward player
    spawn_aimed_projectile(boss_pos, dir_x, dir_y)

    -- Fire two offset shots (rotated slightly)
    -- Simple rotation: rotate by ~15 degrees
    local cos15 = 0.966  -- cos(15 degrees)
    local sin15 = 0.259  -- sin(15 degrees)

    -- Rotate clockwise
    local dir_x1 = dir_x * cos15 + dir_y * sin15
    local dir_y1 = -dir_x * sin15 + dir_y * cos15
    spawn_aimed_projectile(boss_pos, dir_x1, dir_y1)

    -- Rotate counter-clockwise
    local dir_x2 = dir_x * cos15 - dir_y * sin15
    local dir_y2 = dir_x * sin15 + dir_y * cos15
    spawn_aimed_projectile(boss_pos, dir_x2, dir_y2)
end

local function spawn_minion(boss_pos)
    -- Spawn minion from boss position with slight Y variation
    local spawn_x = boss_pos.x - 50
    local spawn_y = boss_pos.y + BOSS_HEIGHT / 2 + (math.random() - 0.5) * 80

    -- Clamp Y to screen bounds
    spawn_y = math.max(50, math.min(spawn_y, 550))

    spawn(
        '{'
        .. '"position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"proposed_position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"velocity": { "x": -100.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. MINION_SIZE .. ', "height": ' .. MINION_SIZE .. ', "r": 255, "g": 100, "b": 50 },'
        .. '"collision": {},'
        .. '"trigger": {},'
        .. '"rectangular_hitbox": { "width": ' .. MINION_SIZE .. ', "height": ' .. MINION_SIZE .. ' },'
        .. '"layer": { "ids": [' .. LAYERS.ENEMY .. '] },'
        .. '"mask": { "ids": [' .. LAYERS.PLAYER .. ', ' .. LAYERS.PROJECTILE .. '] },'
        .. '"script": { "file": "enemies/boss_minion.lua" }'
        .. '}'
    )

    _G.boss_minion_count = _G.boss_minion_count + 1
end

-- ============================================================================
-- EXPLOSION EFFECT
-- ============================================================================

local function spawn_death_explosion(pos)
    -- Spawn multiple explosions for boss death
    for i = 1, 5 do
        local exp_x = pos.x + math.random(-100, 100)
        local exp_y = pos.y + math.random(-80, 80)

        spawn(
            '{'
            .. '"position": { "x": ' .. exp_x .. ', "y": ' .. exp_y .. ' },'
            .. '"proposed_position": { "x": ' .. exp_x .. ', "y": ' .. exp_y .. ' },'
            .. '"velocity": { "x": 0.0, "y": 0.0 },'
            .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": 3.0, "scaleY": 3.0 },'
            .. '"sprite": { "path": "engine/assets/sprites/explosion-tir.png", "srcX": 0, "srcY": 0, "srcWidth": 32, "srcHeight": 32 },'
            .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] },'
            .. '"mask": { "ids": [] },'
            .. '"script": { "file": "explosion_normal.lua" }'
            .. '}'
        )
    end
end

-- ============================================================================
-- MAIN UPDATE
-- ============================================================================

function on_update(entity_id, delta)
    local st = get_state(entity_id)

    -- Get position
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)
    if not ok_pos then return end

    -- Get velocity
    local ok_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x
        return v
    end)
    if not ok_vel then return end

    -- Get sprite
    local ok_spr, sprite = pcall(function()
        local s = get_sprite(entity_id)
        local _ = s.srcX
        return s
    end)
    if not ok_spr then return end

    -- Update sprite animation
    st.anim_timer = st.anim_timer + delta
    if st.anim_timer >= ANIM_SPEED then
        st.anim_frame = (st.anim_frame + 1) % TOTAL_FRAMES
        st.anim_timer = 0
    end

    -- Calculate sprite source position (read columns first, then rows)
    local col = st.anim_frame % FRAME_COLS
    local row = math.floor(st.anim_frame / FRAME_COLS)
    sprite.srcX = col * FRAME_WIDTH
    sprite.srcY = row * FRAME_HEIGHT

    -- Initialize
    if not st.initialized then
        st.base_y = pos.y
        -- Initialize boss health in global tracker (for bullet.lua compatibility)
        _G.enemy_health[entity_id] = MAX_HEALTH
        st.initialized = true
    end

    -- Entry: scroll in until reaching target position
    if st.entering then
        if pos.x <= ENTRY_TARGET_X then
            st.entering = false
            vel.x = 0  -- Stop scrolling

            -- Spawn health bar
            spawn_health_bar_background()
            spawn_health_bar_fill(1.0)  -- Initial full health bar
            st.health_bar_spawned = true
        else
            return  -- Don't attack while entering
        end
    end

    -- Get current health from global tracker
    local current_health = _G.enemy_health[entity_id] or 0
    local health_percent = current_health / MAX_HEALTH

    -- Refresh health bar periodically (every 0.08s to stay visible)
    if st.health_bar_spawned then
        st.health_bar_timer = st.health_bar_timer + delta
        if st.health_bar_timer >= 0.08 then
            spawn_health_bar_fill(health_percent)
            st.health_bar_timer = 0
        end
    end

    -- Check for death
    if current_health <= 0 then
        spawn_death_explosion(pos)
        _G.enemy_health[entity_id] = nil
        _G.boss_minion_count = 0
        states[entity_id] = nil
        kill(entity_id)
        return
    end

    -- Check for phase transition
    if st.phase == 1 and health_percent <= PHASE_2_THRESHOLD and not st.phase_transition_done then
        st.phase = 2
        st.phase_transition_done = true
        -- Reset attack timers for phase 2
        st.fire_timer = 0
        st.minion_timer = 0
        _G.boss_minion_count = 0
    end

    -- Bobbing movement
    st.bob_time = st.bob_time + delta * BOB_SPEED
    local bob_offset = math.sin(st.bob_time * math.pi * 2) * BOB_AMPLITUDE
    pos.y = st.base_y + bob_offset

    -- Find nearest player for attacks
    local nearest_player = find_nearest_player(pos)

    -- Attack logic based on phase
    if st.phase == 1 then
        -- Phase 1: Projectile spread attacks
        st.fire_timer = st.fire_timer + delta
        if st.fire_timer >= P1_FIRE_RATE then
            fire_spread_pattern(pos, P1_SPREAD_COUNT, P1_SPREAD_ANGLE)
            st.fire_timer = 0
        end
    else
        -- Phase 2: Minions + aimed shots
        st.fire_timer = st.fire_timer + delta
        st.minion_timer = st.minion_timer + delta

        -- Aimed projectile attack
        if st.fire_timer >= P2_FIRE_RATE then
            fire_aimed_pattern(pos, nearest_player)
            st.fire_timer = 0
        end

        -- Spawn minions (no limit, spawns until boss dies)
        if st.minion_timer >= P2_MINION_SPAWN_RATE then
            spawn_minion(pos)
            st.minion_timer = 0
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Boss doesn't respond to input
end
