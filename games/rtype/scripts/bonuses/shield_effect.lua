-- Shield Effect Script
-- Protective aura that follows the player and absorbs damage
-- Collides with enemies and enemy projectiles
-- Does NOT collide with walls or bonuses

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Configuration
local SHIELD_DURATION = 3.0  -- Change this to adjust shield duration

-- State per shield entity
local shield_states = {}

local function get_state(id)
    if not shield_states[id] then
        shield_states[id] = {
            player_id = 0,
            duration = SHIELD_DURATION,
            elapsed = 0,
            pulse_timer = 0,
            initialized = false
        }
    end
    return shield_states[id]
end

-- Find the player entity
local function find_player()
    local players = get_entities_by_layer(LAYERS.PLAYER)
    if players and #players > 0 then
        return players[1]  -- Return first player
    end
    return 0
end

function on_update(entity_id, delta)
    local state = get_state(entity_id)

    -- Initialize player_id on first update
    if not state.initialized then
        state.player_id = find_player()
        state.initialized = true
    end

    state.elapsed = state.elapsed + delta
    state.pulse_timer = state.pulse_timer + delta

    -- Check if shield duration expired
    if state.elapsed >= state.duration then
        shield_states[entity_id] = nil
        kill(entity_id)
        return
    end

    -- Try to follow player position
    local ok_player_pos, player_pos = pcall(function()
        local p = get_position(state.player_id)
        local _ = p.x
        return p
    end)

    if ok_player_pos then
        -- Calculate velocity to follow player
        local ok_pos, pos = pcall(function()
            local p = get_position(entity_id)
            local _ = p.x
            return p
        end)

        local ok_vel, vel = pcall(function()
            local v = get_velocity(entity_id)
            local _ = v.x
            return v
        end)

        if ok_pos and ok_vel then
            -- Target position (centered on player with -15 offset)
            local target_x = player_pos.x - 15
            local target_y = player_pos.y - 15

            -- Calculate difference
            local diff_x = target_x - pos.x
            local diff_y = target_y - pos.y

            -- Set velocity to move towards target (fast tracking)
            vel.x = diff_x * 20  -- Multiply by high value for instant tracking
            vel.y = diff_y * 20
        end

        -- Check if shield absorbed a hit (collided with enemy or enemy projectile)
        local ok_col, col = pcall(function()
            local c = get_collision(entity_id)
            local _ = c.toi
            return c
        end)

        if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
            -- Check if we hit an enemy (layer 2) or enemy projectile (layer 4)
            local ok_layer, layer = pcall(function()
                return get_layer(col.entityId)
            end)

            if ok_layer and layer then
                if layer:has_layer(LAYERS.ENEMY) or layer:has_layer(LAYERS.ENEMY_PROJECTILE) then
                    -- Shield absorbed the hit - destroy the enemy/projectile
                    kill(col.entityId)

                    -- Spawn impact effect
                    local ok_pos2, pos2 = pcall(function()
                        local p = get_position(entity_id)
                        local _ = p.x
                        return p
                    end)

                    if ok_pos2 then
                        spawn(
                            '{'
                            .. '"position": { "x": ' .. (pos2.x + 48) .. ', "y": ' .. (pos2.y + 48) .. ' },'
                            .. '"proposed_position": { "x": ' .. (pos2.x + 48) .. ', "y": ' .. (pos2.y + 48) .. ' },'
                            .. '"velocity": { "x": 0.0, "y": 0.0 },'
                            .. '"drawable": { "width": 30.0, "height": 30.0, "r": 150, "g": 200, "b": 255 },'
                            .. '"script": { "file": "bonuses/particle_fade.lua" }'
                            .. '}'
                        )
                    end
                end
            end
        end

        -- Note: Can't modify drawable colors after creation in this engine
        -- Shield will maintain its initial blue color (50, 150, 255)
    else
        -- Player doesn't exist anymore, remove shield
        shield_states[entity_id] = nil
        kill(entity_id)
    end
end

function input_manager(input, entity_id, delta)
end
