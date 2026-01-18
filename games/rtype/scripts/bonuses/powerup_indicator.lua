-- Power-Up Indicator Script
-- Green square that follows the player to show active power-up

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Offset from player position (to the right)
local OFFSET_X = 70  -- Player width (66) + small gap
local OFFSET_Y = 10  -- Centered vertically on player (player height 34)

local indicator_states = {}

local function get_state(id)
    if not indicator_states[id] then
        indicator_states[id] = {
            player_id = 0,
            initialized = false
        }
    end
    return indicator_states[id]
end

-- Find the player entity (layer 1)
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
    end

    -- Check if power-up is still active
    if not _G.active_powerups or not _G.active_powerups[state.player_id] then
        -- Power-up ended, destroy indicator
        indicator_states[entity_id] = nil
        kill(entity_id)
        return
    end

    -- Follow the player
    if state.player_id ~= 0 then
        local ok_pos, player_pos = pcall(function()
            local p = get_position(state.player_id)
            local _ = p.x
            return p
        end)

        if ok_pos then
            -- Update indicator position to follow player
            local ok_my_pos, my_pos = pcall(function()
                return get_position(entity_id)
            end)

            if ok_my_pos then
                my_pos.x = player_pos.x + OFFSET_X
                my_pos.y = player_pos.y + OFFSET_Y
            end
        end
    end
end

function input_manager(input, entity_id, delta)
end
