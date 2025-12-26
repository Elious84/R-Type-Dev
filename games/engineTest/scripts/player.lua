function on_update(entity_id, delta)
    local collisions = read_events(EventType.Collision)

    for _, e in ipairs(collisions) do
        print(e.entity_id)
    end
end

function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)
    local  pos = get_position(entity_id)
    local drawable = get_drawable(entity_id)
    local up = 265
    local down = 264
    local left = 262
    local right = 263
    local fire = 32

    vel.x = 0
    vel.y = 0

    if input == fire then
        spawn(
            '{'
            .. '"position": { "x": ' .. pos.x + drawable.width .. ', "y": ' .. pos.y + drawable.height / 2 .. ' },'
            .. '"proposed_position": { "x": ' .. pos.x + drawable.width .. ', "y": ' .. pos.y + drawable.height / 2 .. ' },'
            .. '"velocity": { "x": 350.0, "y": 0.0 },'
            .. '"drawable": { "width": 20.0, "height": 5.0, "r": 255, "g": 255, "b": 255 }'
            .. '}'
        )
    end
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
