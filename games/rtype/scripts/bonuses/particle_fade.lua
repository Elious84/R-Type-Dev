-- Particle Fade Script
-- Simple particle that fades out and disappears

local lifetime = 0
local max_lifetime = 0.5  -- Fade out over 0.5 seconds

function on_update(entity_id, delta)
    lifetime = lifetime + delta

    if lifetime >= max_lifetime then
        kill(entity_id)
        return
    end

    -- Fade out by reducing alpha (we'll just kill it for now)
end

function input_manager(input, entity_id, delta)
end
