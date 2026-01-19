-- Game Manager Script
-- Handles game win/lose conditions for R-Type
--
-- Win condition: Kill the boss
-- Lose condition: All players are dead

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Game State enum values (must match C++ enum)
local STATE_PLAYING = 0
local STATE_WON = 1
local STATE_LOST = 2

-- Track if we've already triggered a state change
local state_triggered = false

-- Track if boss/players have been seen
local boss_was_seen = false
local players_were_seen = false

-- Time tracking
local game_time = 0

-- Delay before checking conditions (let entities spawn)
local STARTUP_DELAY = 1.0

-- ============================================================================
-- WIN CONDITION: Boss is killed
-- ============================================================================

local function check_win_condition()
    -- Get all entities with BOSS layer
    local boss_entities = get_entities_by_layer(LAYERS.BOSS)

    -- Check if boss exists now
    local boss_exists = boss_entities and #boss_entities > 0

    -- If boss exists, mark that we've seen it
    if boss_exists then
        boss_was_seen = true
    end

    -- Win if boss was seen but no longer exists (killed)
    if boss_was_seen and not boss_exists then
        return true
    end

    return false
end

-- ============================================================================
-- LOSE CONDITION: All players are dead
-- ============================================================================

local function check_lose_condition()
    -- Get all entities with PLAYER layer
    local player_entities = get_entities_by_layer(LAYERS.PLAYER)

    -- Check if any player exists now
    local players_exist = player_entities and #player_entities > 0

    -- If players exist, mark that we've seen them
    if players_exist then
        players_were_seen = true
    end

    -- Lose if players were seen but none exist now (all dead)
    if players_were_seen and not players_exist then
        return true
    end

    return false
end

-- ============================================================================
-- MAIN UPDATE FUNCTION
-- ============================================================================

function on_update(entity_id, delta)
    -- Track game time
    game_time = game_time + delta

    -- Wait for startup delay before checking conditions
    if game_time < STARTUP_DELAY then
        return
    end

    -- Don't check conditions if we've already triggered a state change
    if state_triggered then
        return
    end

    -- Get the game state component
    local ok, game_state = pcall(function()
        return get_game_state(entity_id)
    end)

    if not ok or not game_state then
        return
    end

    -- Check if the game_state component actually exists
    if not game_state:has_component() then
        return
    end

    -- Only check conditions if we're in PLAYING state
    if game_state.state ~= STATE_PLAYING then
        return
    end

    -- Check win condition first (boss killed)
    if check_win_condition() then
        game_state.state = STATE_WON
        state_triggered = true
        return
    end

    -- Check lose condition (all players dead)
    if check_lose_condition() then
        game_state.state = STATE_LOST
        state_triggered = true
        return
    end
end

-- Input manager (not used but required by script system)
function input_manager(input, entity_id, delta)
    -- Game manager doesn't handle input
end
