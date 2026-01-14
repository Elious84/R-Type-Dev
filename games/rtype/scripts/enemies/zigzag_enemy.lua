-- Zigzag Enemy: Moves in sharp zigzag pattern
local direction = 1
local zigzag_timer = 0
local zigzag_interval = 0.5
local vertical_speed = 180

function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    zigzag_timer = zigzag_timer + delta

    -- Switch direction periodically
    if zigzag_timer >= zigzag_interval then
        zigzag_timer = 0
        direction = direction * -1
    end

    -- Move left with zigzag vertical movement
    vel.x = -140
    vel.y = vertical_speed * direction
end
