-- Heart UI Script
-- Each heart manages its own display based on its OWNER's lives
-- Hearts only update their sprite if their owner is the LOCAL player on THIS client

-- Heart sprite configuration
local HEART_WIDTH = 117
local HEART_HEIGHT = 90
local HEART_RED_SRCX = 0     -- Column 0: red heart (full life)
local HEART_GRAY_SRCX = 117  -- Column 1: gray heart (lost life)

-- Heart UI position constants (must match player_shoot.lua)
local HEARTS_START_X = 10
local HEARTS_SPACING = 45

-- Track state PER HEART ENTITY (indexed by entity_id)
local heart_states = {}

-- Get or initialize state for a heart entity
local function get_heart_state(entity_id)
    if not heart_states[entity_id] then
        heart_states[entity_id] = {
            heart_index = nil,
            last_srcX = nil,
            initialized = false,
            owner_id = nil  -- The player entity_id that spawned this heart
        }
    end
    return heart_states[entity_id]
end

function on_update(entity_id, delta)
    local state = get_heart_state(entity_id)
    
    -- Get this heart's position to determine its index
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)
    
    if not ok_pos then return end
    
    -- Initialize on first update for THIS heart
    if not state.initialized then
        -- Calculate heart index from position (1 = leftmost, 4 = rightmost)
        state.heart_index = math.floor((pos.x - HEARTS_START_X) / HEARTS_SPACING + 0.5) + 1
        state.heart_index = math.max(1, math.min(4, state.heart_index))
        
        -- Capture the owner at spawn time
        -- _G.heart_spawn_owner is set by player_shoot.lua right before spawning hearts
        state.owner_id = _G.heart_spawn_owner
        
        state.initialized = true
    end
    
    -- CRITICAL: Only update sprite if this heart belongs to the LOCAL player on THIS client
    -- This prevents cross-client synchronization issues
    if state.owner_id ~= _G.local_player_entity_id then
        -- This heart belongs to another player, don't touch it
        -- Its sprite will be controlled by its owner's client
        return
    end
    
    -- Get local player's lives
    local lives = _G.local_player_lives or 4
    
    -- Determine if this heart should be red or gray
    local should_be_gray = state.heart_index > lives
    local target_srcX = should_be_gray and HEART_GRAY_SRCX or HEART_RED_SRCX
    
    -- Update sprite if needed
    if state.last_srcX ~= target_srcX then
        local ok_sprite, sprite = pcall(function()
            local s = get_sprite(entity_id)
            local _ = s.srcX
            return s
        end)
        
        if ok_sprite then
            sprite.srcX = target_srcX
            state.last_srcX = target_srcX
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Hearts don't respond to input
end
