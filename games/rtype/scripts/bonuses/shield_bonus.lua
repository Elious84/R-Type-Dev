-- Shield Bonus Script
-- Blue bonus that adds a shield to the player
-- Collides with player only, not enemies

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

local SCROLL_SPEED = -156.25
local BONUS_SIZE = 20

-- Shield settings
local SHIELD_DURATION = 3.0  -- Shield lasts 30 seconds

-- Check if collided with player
local function is_player_collision(entity_id)
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if not ok_col or not col or col.toi >= 1.0 or col.entityId == 0 then
        return false
    end

    -- Additional safety check: ensure entity still exists
    local entity_exists = pcall(function()
        get_collision(col.entityId)
        return true
    end)
    
    if not entity_exists then
        return false -- Entity no longer exists
    end

    -- Check if collision entity is a player
    local ok_layer, layer = pcall(function()
        return get_layer(col.entityId)
    end)

    if ok_layer and layer then
        return layer:has_layer(LAYER.PLAYER)
    end

    return false
end

-- Global shield state
_G.active_shields = _G.active_shields or {}

-- Apply shield to player
local function apply_shield(player_id)
    -- Check if player already has a shield - if so, just reset timer
    if _G.active_shields and _G.active_shields[player_id] and _G.active_shields[player_id].active then
        _G.active_shields[player_id].elapsed = 0
        return  -- Don't spawn new shield visual
    end

    -- Get player position to spawn shield visual
    local ok_pos, pos = pcall(function()
        local p = get_position(player_id)
        local _ = p.x
        return p
    end)

    if ok_pos then
        -- Spawn shield visual (blue aura behind player)
        -- Using layer 0 (BACKGROUND) so it renders behind player (layer 1)
        spawn(
            '{'
            .. '"position": { "x": ' .. (pos.x - 10) .. ', "y": ' .. (pos.y - 10) .. ' },'
            .. '"proposed_position": { "x": ' .. (pos.x - 10) .. ', "y": ' .. (pos.y - 10) .. ' },'
            .. '"velocity": { "x": 0.0, "y": 0.0 },'
            .. '"drawable": { "width": 86.0, "height": 54.0, "r": 50, "g": 150, "b": 255 },'
            .. '"layer": { "ids": [0] },'
            .. '"script": { "file": "bonuses/shield_effect.lua" }'
            .. '}'
        )

        -- Spawn blue flash particles
        for i = 1, 12 do
            local angle = (i / 12) * math.pi * 2
            local offset_x = math.cos(angle) * 35
            local offset_y = math.sin(angle) * 35

            spawn(
                '{'
                .. '"position": { "x": ' .. (pos.x + offset_x) .. ', "y": ' .. (pos.y + offset_y) .. ' },'
                .. '"proposed_position": { "x": ' .. (pos.x + offset_x) .. ', "y": ' .. (pos.y + offset_y) .. ' },'
                .. '"velocity": { "x": ' .. (math.cos(angle) * 50) .. ', "y": ' .. (math.sin(angle) * 50) .. ' },'
                .. '"drawable": { "width": 5.0, "height": 5.0, "r": 100, "g": 150, "b": 255 },'
                .. '"script": { "file": "bonuses/particle_fade.lua" }'
                .. '}'
            )
        end
    end
end

function on_update(entity_id, delta)
    -- Get position
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if not ok_pos then return end

    -- Check collision with player (Method 1: Direct collision component check)
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
        -- Additional safety check: ensure entity still exists
        local entity_exists = pcall(function()
            get_collision(col.entityId)
            return true
        end)
        
        if not entity_exists then
            return -- Entity no longer exists
        end
        
        -- Check if collision entity is a player
        local ok_layer, layer = pcall(function()
            return get_layer(col.entityId)
        end)

        if ok_layer and layer and layer:has_layer(LAYERS.PLAYER) then
            apply_shield(col.entityId)
            kill(entity_id)
            return
        end
    end

    -- Method 2: Check collision events (backup)
    local collisions = read_events(EventType.Collision)
    for _, event in ipairs(collisions) do
        if event.senderId == entity_id then
            -- Additional safety check: ensure entity still exists
            local entity_exists = pcall(function()
                get_collision(event.receiverId)
                return true
            end)
            
            if not entity_exists then
                goto continue -- Entity no longer exists, skip to next event
            end
            
            -- We collided with something, check if it's a player
            local ok_layer, layer = pcall(function()
                return get_layer(event.receiverId)
            end)

            if ok_layer and layer and layer:has_layer(LAYERS.PLAYER) then
                apply_shield(event.receiverId)
                kill(entity_id)
                return
            end
        end
        ::continue::
    end

    -- Destroy if off screen
    if pos.x < -50 then
        kill(entity_id)
    end
end

function input_manager(input, entity_id, delta)
    -- Bonus doesn't respond to input
end
