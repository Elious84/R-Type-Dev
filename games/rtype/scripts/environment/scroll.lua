-- Scrolling Background Script
-- Creates infinite scrolling effect by wrapping position

local SCREEN_WIDTH = 800.0

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local drawable = get_drawable(entity_id)

    -- Wrap position when scrolling off-screen
    -- This creates seamless looping effect
    if pos.x <= -drawable.width then
        pos.x = 0
    end

    -- Note: Velocity is handled by the engine's velocity system
    -- This script only handles position wrapping for infinite scroll
end
