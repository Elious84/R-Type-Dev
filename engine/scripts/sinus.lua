function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)

    vel.x = -100
    vel.y = math.sin(delta * 10) * 1000

    if pos.x < 0 then
        pos.x = 800
    end
end
