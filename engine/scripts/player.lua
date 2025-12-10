function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    vel.x = 0;
    vel.y = 0;

    -- if input == 9 then
    --     vel.y = 20;
    -- end
    -- if input == 6 then
    --     vel.x = 20;
    -- end
    -- if input == 8 then
    --     vel.y = 20;
    -- end
    -- if input == 7 then
    --     vel.x = 20;
    -- end

    if input == 9 then
        pos.y = pos.y - 20;
    end
    if input == 6 then
        pos.x = pos.x + 20;
    end
    if input == 8 then
        pos.y = pos.y + 20;
    end
    if input == 7 then
        pos.x = pos.x - 20;
    end
end
