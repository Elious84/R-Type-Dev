function on_update(entity_id, delta)
end

function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)

    if input == 0 then
        vel.x = 0
        vel.y = 0
    end
    if input == 9 then
        vel.y = -100
    end
    if input == 6 then
        vel.x = 100
    end
    if input == 8 then
        vel.y = 100
    end
    if input == 7 then
        vel.x = -100
    end
end
