-- Power-Up Effect Script
-- Tracks active power-up and modifies player behavior
-- This is a global state tracker that the player script can query

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Configuration
local POWERUP_DURATION = 10.0
local INDICATOR_SIZE = 10

-- Global power-up state (shared across all scripts)
_G.active_powerups = _G.active_powerups or {}

local player_id = 0
local duration = POWERUP_DURATION
local elapsed = 0

-- State per powerup entity
local powerup_states = {}

local function get_state(id)
    if not powerup_states[id] then
        powerup_states[id] = {
            player_id = 0,
            duration = POWERUP_DURATION,
            elapsed = 0,
            initialized = false
        }
    end
    return powerup_states[id]
end

-- Find the player entity (layer 1)
local function find_player()
    local players = get_entities_by_layer(LAYERS.PLAYER)
    if players and #players > 0 then
        return players[1]
    end
    return 0
end

-- Spawn the green indicator square
local function spawn_indicator(player_id)
    local ok_pos, pos = pcall(function()
        local p = get_position(player_id)
        local _ = p.x
        return p
    end)

    if ok_pos then
        -- Spawn indicator to the right of player
        local indicator_x = pos.x + 70  -- Player width (66) + small gap
        local indicator_y = pos.y + 12  -- Centered vertically

        spawn(
            '{'
            .. '"position": { "x": ' .. indicator_x .. ', "y": ' .. indicator_y .. ' },'
            .. '"proposed_position": { "x": ' .. indicator_x .. ', "y": ' .. indicator_y .. ' },'
            .. '"velocity": { "x": 0.0, "y": 0.0 },'
            .. '"drawable": { "width": ' .. INDICATOR_SIZE .. ', "height": ' .. INDICATOR_SIZE .. ', "r": 0, "g": 255, "b": 0 },'
            .. '"script": { "file": "bonuses/powerup_indicator.lua" }'
            .. '}'
        )
    end
end

function on_update(entity_id, delta)
    local state = get_state(entity_id)

    -- Initialize player_id on first update
    if not state.initialized then
        state.player_id = find_player()
        state.initialized = true

        -- Register this power-up as active
        _G.active_powerups[state.player_id] = {
            speed_multiplier = 2.0,
            fire_rate_multiplier = 0.5,  -- Lower cooldown = faster fire rate
            charge_multiplier = 2.0,     -- 2x faster laser beam charging
            active = true,
            elapsed = 0,
            duration = POWERUP_DURATION
        }

        -- Spawn the visual indicator
        spawn_indicator(state.player_id)
    end

    -- Update elapsed in both local state and global state
    state.elapsed = state.elapsed + delta
    if _G.active_powerups[state.player_id] then
        -- Check if timer was reset (elapsed is 0 in global state)
        if _G.active_powerups[state.player_id].elapsed == 0 then
            state.elapsed = 0
        end
        _G.active_powerups[state.player_id].elapsed = state.elapsed
    end

    -- Check if power-up duration expired
    if state.elapsed >= state.duration then
        -- Remove power-up from global state
        if _G.active_powerups[state.player_id] then
            _G.active_powerups[state.player_id] = nil
        end
        powerup_states[entity_id] = nil
        kill(entity_id)
        return
    end
end

function input_manager(input, entity_id, delta)
end
