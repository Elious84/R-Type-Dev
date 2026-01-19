-- Explosion Boost Script
-- Animated explosion when boost shot hits collision
-- 3 frames animation from explosion-boost.gif, then self-destruct

-- Animation settings (179x52 total, 3 frames of 59x52 each)
local SPRITE_PATH = "games/rtype/assets/sprites/explosion-boost.gif"
local FRAME_WIDTH = 59
local FRAME_HEIGHT = 52

local FRAME_COUNT = 3
local FRAME_DURATION = 0.15  -- Duration per frame in seconds

-- Animation state per entity (to avoid shared state between explosions)
local entity_states = {}

function on_update(entity_id, delta)
    -- Initialize state for this entity if not exists
    if not entity_states[entity_id] then
        entity_states[entity_id] = {
            animation_time = 0,
            current_frame = 0
        }
    end

    local state = entity_states[entity_id]

    -- Update animation timer
    state.animation_time = state.animation_time + delta

    -- Calculate current frame
    local new_frame = math.floor(state.animation_time / FRAME_DURATION)

    -- Check if animation is complete
    if new_frame >= FRAME_COUNT then
        entity_states[entity_id] = nil  -- Clean up state
        kill(entity_id)
        return
    end

    -- Update sprite frame if changed
    if new_frame ~= state.current_frame then
        state.current_frame = new_frame

        -- Get sprite and update srcX for new frame
        local success_sprite, sprite = pcall(function()
            local s = get_sprite(entity_id)
            local _ = s.srcX
            return s
        end)

        if success_sprite then
            sprite.srcX = state.current_frame * FRAME_WIDTH
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Explosion doesn't respond to input
end
