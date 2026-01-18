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
    local name = get_name(entity_id).name
    local player_nb = name:match("Player (%d+)")
    
    for _, e in ipairs(events) do
        local player = e.entity_id
        local score_proxy = get_score_int(entity_id)
        -- Add +1 to the player's score if its name contains the ID of the player who scored.
        if player_nb and tonumber(player_nb) == player then
            local current = score_proxy:get_score()
            score_proxy:set_score(current + 1)
        end
        print(name .. ":\t", score_proxy:get_score())
    end
end
