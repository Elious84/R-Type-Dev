function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local events = read_events(EventType.Collision)

    for _, e in ipairs(events) do
        print("Collision:", e.first, e.second)
    end

    vel.x = -100
end
