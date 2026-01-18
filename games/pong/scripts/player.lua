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

function on_update(entity_id, delta)
    local events = read_events(EventType.ScoreInt)
    
    for _, e in ipairs(events) do
        -- Check if this player is the one who scored
        if e.entity_id == entity_id then
            local score = get_score_int(entity_id)
            local name = get_name(entity_id).name
            
            score.score = score.score + e.score
            print(name .. " scored! New score:", score.score)
        end
    end
end
