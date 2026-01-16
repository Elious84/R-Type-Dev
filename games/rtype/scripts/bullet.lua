-- Bullet Script
-- Simple projectile that destroys itself when off-screen or on collision
-- Uses both collision component and events for reliable detection
-- On collision: spawns animated explosion from explosion-tir.gif (6 frames)

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Explosion sprite settings (194x24 total, 6 frames of 32x24 each)
local EXPLOSION_SPRITE = "engine/assets/sprites/explosion-tir.gif"
local EXPLOSION_FRAME_WIDTH = 32
local EXPLOSION_FRAME_HEIGHT = 24

-- Scrolling speed to match background (156.25 pixels/sec to the left)
local SCROLL_SPEED_X = -156.25

-- Helper function to spawn explosion animation
local function spawn_explosion(x, y)
    -- Center the explosion on the impact point
    local exp_x = x - EXPLOSION_FRAME_WIDTH / 2
    local exp_y = y - EXPLOSION_FRAME_HEIGHT / 2

    spawn(
        '{'
        .. '"position": { "x": ' .. exp_x .. ', "y": ' .. exp_y .. ' },'
        .. '"proposed_position": { "x": ' .. exp_x .. ', "y": ' .. exp_y .. ' },'
        .. '"velocity": { "x": ' .. SCROLL_SPEED_X .. ', "y": 0.0 },'
        .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": 1.5, "scaleY": 1.5 },'
        .. '"sprite": { "path": "' .. EXPLOSION_SPRITE .. '", "srcX": 0, "srcY": 0, "srcWidth": ' .. EXPLOSION_FRAME_WIDTH .. ', "srcHeight": ' .. EXPLOSION_FRAME_HEIGHT .. ' },'
        .. '"layer": { "ids": [5] },'
        .. '"mask": { "ids": [] },'
        .. '"script": { "file": "explosion_normal.lua" }'
        .. '}'
    )
end

-- Helper to spawn bonus at collision location
local function spawn_bonus_chance(x, y, collision_entity_id)
    -- Check if we hit an enemy (layer 2)
    local is_enemy = false
    local ok_layer, layer = pcall(function()
        return get_layer(collision_entity_id)
    end)
    
    if ok_layer and layer and layer:has_layer(LAYERS.ENEMY) then
        is_enemy = true
    end
    
    if is_enemy then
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
end

-- Helper to handle collision and spawn explosion
local function handle_collision(entity_id, pos, collision_entity_id)
    -- Normal bullet: 16x4 at 2x scale = 32x8
    local impact_x = pos.x + 32  -- Right edge of sprite
    local impact_y = pos.y + 4   -- Center vertically

    spawn_explosion(impact_x, impact_y)
    
    -- Try to spawn bonus if we hit an enemy
    if collision_entity_id and collision_entity_id ~= 0 then
        spawn_bonus_chance(impact_x, impact_y, collision_entity_id)
    end
    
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
