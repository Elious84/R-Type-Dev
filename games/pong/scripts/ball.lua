function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local events = read_events(EventType.Collision)

    for _, e in ipairs(events) do
        local entity_1 = e.first
        local entity_2 = e.second

        print("Collision between", entity_1, "and", entity_2)
        print(entity_1 .. ":", get_name(entity_1).name, "(" .. get_group(entity_1).group .. ")")
        print(entity_2 .. ":", get_name(entity_2).name, "(" .. get_group(entity_2).group .. ")")
    end

    vel.x = -300
end
