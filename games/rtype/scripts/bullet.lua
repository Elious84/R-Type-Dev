-- Bullet Script
-- Simple projectile that destroys itself when off-screen or on collision
-- Uses both collision component and events for reliable detection
-- On collision: spawns animated explosion from explosion-tir.png (7 frames)
-- Deals 1 damage to enemies (3 hits to kill)

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Damage settings
local BULLET_DAMAGE = 1
local ENEMY_MAX_HEALTH = 3

-- Explosion sprite settings (224x32 total, 7 frames of 32x32 each)
local EXPLOSION_SPRITE = "engine/assets/sprites/explosion-tir.png"
local EXPLOSION_FRAME_WIDTH = 32
local EXPLOSION_FRAME_HEIGHT = 32

-- Enemy death explosion scale (bigger than bullet explosion)
local ENEMY_DEATH_EXPLOSION_SCALE = 2.5

-- Scrolling speed to match background (156.25 pixels/sec to the left)
local SCROLL_SPEED_X = -156.25

-- Global enemy health tracking
if not _G.enemy_health then
    _G.enemy_health = {}
end

-- Initialize enemy health if not exists
local function init_enemy_health(enemy_id)
    if not _G.enemy_health[enemy_id] then
        _G.enemy_health[enemy_id] = ENEMY_MAX_HEALTH
    end
end

-- Deal damage to enemy, returns true if enemy died
local function deal_damage_to_enemy(enemy_id, damage)
    init_enemy_health(enemy_id)
    _G.enemy_health[enemy_id] = _G.enemy_health[enemy_id] - damage
    return _G.enemy_health[enemy_id] <= 0
end

-- Helper function to spawn explosion animation
local function spawn_explosion(x, y, scale)
    scale = scale or 1.5
    -- Center the explosion on the impact point
    local exp_x = x - EXPLOSION_FRAME_WIDTH / 2
    local exp_y = y - EXPLOSION_FRAME_HEIGHT / 2

    spawn(
        '{'
        .. '"position": { "x": ' .. exp_x .. ', "y": ' .. exp_y .. ' },'
        .. '"proposed_position": { "x": ' .. exp_x .. ', "y": ' .. exp_y .. ' },'
        .. '"velocity": { "x": ' .. SCROLL_SPEED_X .. ', "y": 0.0 },'
        .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": ' .. scale .. ', "scaleY": ' .. scale .. ' },'
        .. '"sprite": { "path": "' .. EXPLOSION_SPRITE .. '", "srcX": 0, "srcY": 0, "srcWidth": ' .. EXPLOSION_FRAME_WIDTH .. ', "srcHeight": ' .. EXPLOSION_FRAME_HEIGHT .. ' },'
        .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] },'
        .. '"mask": { "ids": [] },'
        .. '"script": { "file": "explosion_normal.lua" }'
        .. '}'
    )
end

-- Helper to spawn bonus at collision location
local function spawn_bonus_chance(x, y)
    -- 30% chance to spawn a bonus
    local rand = math.random()
    if rand < 0.3 then
        -- 50/50 chance for power-up or shield
        local bonus_type = math.random()
        local color_r, color_g, color_b
        local script_file

        if bonus_type < 0.5 then
            -- Green power-up bonus
            color_r = 0
            color_g = 255
            color_b = 0
            script_file = "bonuses/powerup_bonus.lua"
        else
            -- Blue shield bonus
            color_r = 0
            color_g = 100
            color_b = 255
            script_file = "bonuses/shield_bonus.lua"
        end

        spawn(
            '{'
            .. '"position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
            .. '"proposed_position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
            .. '"velocity": { "x": -100.0, "y": 0.0 },'
            .. '"drawable": { "width": 20.0, "height": 20.0, "r": ' .. color_r .. ', "g": ' .. color_g .. ', "b": ' .. color_b .. ' },'
            .. '"collision": {},'
            .. '"trigger": {},'
            .. '"rectangular_hitbox": { "width": 20.0, "height": 20.0 },'
            .. '"layer": { "ids": [' .. LAYERS.BONUS .. '] },'
            .. '"mask": { "ids": [' .. LAYERS.PLAYER .. '] },'
            .. '"script": { "file": "' .. script_file .. '" }'
            .. '}'
        )
    end
end

-- Helper to handle collision and spawn explosion
local function handle_collision(entity_id, pos, collision_entity_id)
    -- Normal bullet: 16x4 at 2x scale = 32x8
    local impact_x = pos.x + 32  -- Right edge of sprite
    local impact_y = pos.y + 4   -- Center vertically

    -- Always spawn bullet impact explosion (small)
    spawn_explosion(impact_x, impact_y, 1.5)

    -- Check if we hit an enemy
    if collision_entity_id and collision_entity_id ~= 0 then
        -- Additional safety check: ensure entity still exists
        local entity_exists = pcall(function()
            get_collision(collision_entity_id)
            return true
        end)
        
        if not entity_exists then
            return -- Entity no longer exists, skip processing
        end
        
        local ok_layer, layer = pcall(function()
            return get_layer(collision_entity_id)
        end)

        if ok_layer and layer and layer:has_layer(LAYERS.ENEMY) then
            -- Deal damage to enemy
            local enemy_died = deal_damage_to_enemy(collision_entity_id, BULLET_DAMAGE)

            if enemy_died then
                -- Get enemy position for death explosion
                local ok_enemy_pos, enemy_pos = pcall(function()
                    local p = get_position(collision_entity_id)
                    local _ = p.x
                    return p
                end)

                if ok_enemy_pos then
                    -- Spawn big death explosion at enemy position
                    spawn_explosion(enemy_pos.x + 33, enemy_pos.y + 33, ENEMY_DEATH_EXPLOSION_SCALE)
                    -- Spawn bonus chance
                    spawn_bonus_chance(enemy_pos.x, enemy_pos.y)
                end

                -- Clean up enemy health tracking
                _G.enemy_health[collision_entity_id] = nil
                -- Kill the enemy
                kill(collision_entity_id)
            end
        end
    end

    -- Kill the bullet
    kill(entity_id)
end

function on_update(entity_id, delta)
    -- Get position
    local success_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if not success_pos then
        return
    end

    -- Destroy if off-screen
    if pos.x > 1920 or pos.x < -50 then
        kill(entity_id)
        return
    end

    -- Method 1: Check collision component directly (most reliable)
    local success_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if success_col and col.toi < 1.0 then
        handle_collision(entity_id, pos, col.entityId)
        return
    end

    -- Method 2: Check collision events (backup)
    local collisions = read_events(EventType.Collision)
    for _, event in ipairs(collisions) do
        if event.senderId == entity_id then
            handle_collision(entity_id, pos, 0)
            return
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Bullet doesn't respond to input
end
