-- Sine Wave Enemy: Moves in a wave pattern
local time_elapsed = 0
local amplitude = 100
local frequency = 3.0
local base_y = nil

function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    -- Store initial Y position
    if base_y == nil then
        base_y = pos.y
    end

    time_elapsed = time_elapsed + delta

    -- Move left while oscillating vertically
    vel.x = -120
    vel.y = math.cos(time_elapsed * frequency) * amplitude
end
