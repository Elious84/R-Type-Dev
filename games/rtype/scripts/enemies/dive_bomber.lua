-- Dive Bomber: Enters from top, dives toward player position, then exits
local state = "enter"
local target_y = 100
local dive_speed = 250
local horizontal_speed = -180

function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    if state == "enter" then
        -- Move down and left until reaching target height
        vel.x = horizontal_speed
        vel.y = 150
        if pos.y >= target_y then
            state = "dive"
        end
    elseif state == "dive" then
        -- Dive diagonally down-left
        vel.x = -dive_speed
        vel.y = dive_speed * 0.8
        if pos.y >= 400 then
            state = "exit"
        end
    elseif state == "exit" then
        -- Exit upward and left
        vel.x = horizontal_speed
        vel.y = -200
    end
end
