-- Chaser Enemy: Slowly tracks toward player position
local chase_speed = 80
local horizontal_drift = -50

function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    -- Try to get player position (assuming player is entity 0 or use a fixed target)
    local target_y = 300  -- Default target, replace with player tracking if available

    -- Calculate direction to target
    local diff_y = target_y - pos.y

    -- Normalize and apply chase speed
    if math.abs(diff_y) > 10 then
        if diff_y > 0 then
            vel.y = chase_speed
        else
            vel.y = -chase_speed
        end
    else
        vel.y = 0
    end

    -- Always drift left
    vel.x = horizontal_drift
end
