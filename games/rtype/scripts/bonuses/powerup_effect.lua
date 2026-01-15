-- Power-Up Effect Script
-- Tracks active power-up and modifies player behavior
-- This is a global state tracker that the player script can query

-- Configuration
local POWERUP_DURATION = 10.0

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
    local players = get_entities_by_layer(1)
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
        
        -- Register this power-up as active
        _G.active_powerups[state.player_id] = {
            speed_multiplier = 1.5,
            fire_rate_multiplier = 0.5,  -- Lower cooldown = faster fire rate
            active = true
        }
    end
    
    state.elapsed = state.elapsed + delta
    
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
