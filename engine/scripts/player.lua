function on_update(entity_id, delta)
end

function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)
    local up = 265
    local down = 264
    local left = 262
    local right = 263

    vel.x = 0
    vel.y = 0

    if input == up then
        vel.y = -100
    end
    if input == left then
        vel.x = 100
    end
    if input == down then
        vel.y = 100
    end
    if input == right then
        vel.x = -100
    end
end
