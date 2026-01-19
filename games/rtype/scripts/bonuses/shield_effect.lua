-- Shield Effect Script
-- Visual aura that follows the player
-- Tracks active shield state so player ignores damage while active
-- Does NOT collide with anything - just visual + protection tracking

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Configuration
local SHIELD_DURATION = 400.0

-- Global shield state
_G.active_shields = _G.active_shields or {}

-- State per shield entity
local shield_states = {}

local function get_state(id)
    if not shield_states[id] then
        shield_states[id] = {
            player_id = 0,
            duration = SHIELD_DURATION,
            elapsed = 0,
            initialized = false
        }
    end
    return shield_states[id]
end

-- Find the player entity
local function find_player()
    local players = get_entities_by_layer(LAYERS.PLAYER)
    if players and #players > 0 then
        return players[1]
    end
    return 0
end

function on_update(entity_id, delta)
    local state = get_state(entity_id)

    -- Initialize player_id on first update
    if not state.initialized then
        state.player_id = find_player()
        state.initialized = true

        -- Register shield as active in global state
        _G.active_shields[state.player_id] = {
            active = true,
            elapsed = 0,
            duration = SHIELD_DURATION
        }
    end

    -- Update elapsed time
    state.elapsed = state.elapsed + delta

    -- Check if timer was reset (picking up new shield)
    if _G.active_shields[state.player_id] and _G.active_shields[state.player_id].elapsed == 0 and state.elapsed > 0.1 then
        state.elapsed = 0
    end

    -- Sync elapsed to global state
    if _G.active_shields[state.player_id] then
        _G.active_shields[state.player_id].elapsed = state.elapsed
    end

    -- Check if shield duration expired
    if state.elapsed >= state.duration then
        -- Remove shield from global state
        if _G.active_shields[state.player_id] then
            _G.active_shields[state.player_id] = nil
        end
        shield_states[entity_id] = nil
        kill(entity_id)
        return
    end

    -- Follow player position
    local ok_player_pos, player_pos = pcall(function()
        local p = get_position(state.player_id)
        local _ = p.x
        return p
    end)

    if ok_player_pos then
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
            -- Target position (aura behind player, slightly larger)
            local target_x = player_pos.x - 10
            local target_y = player_pos.y - 10

            -- Calculate difference
            local diff_x = target_x - pos.x
            local diff_y = target_y - pos.y

            -- Set velocity to move towards target (fast tracking)
            vel.x = diff_x * 20
            vel.y = diff_y * 20
        end
    else
        -- Player doesn't exist anymore, remove shield
        if _G.active_shields[state.player_id] then
            _G.active_shields[state.player_id] = nil
        end
        shield_states[entity_id] = nil
        kill(entity_id)
    end
end

function input_manager(input, entity_id, delta)
end
