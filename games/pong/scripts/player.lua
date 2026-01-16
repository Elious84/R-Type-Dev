local SPEED = 200 -- Player speed.

function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)
    local up = 265
    local down = 264

    vel.x = 0
    vel.y = 0

    if input == up then
        vel.y = -SPEED
    end
    if input == down then
        vel.y = SPEED
    end
end
