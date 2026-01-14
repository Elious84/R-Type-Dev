-- Basic Enemy: Moves straight left, fires periodically
local fire_timer = 0
local fire_rate = 2.0

function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    -- Move left at constant speed
    vel.x = -150
    vel.y = 0

    -- Fire periodically
    fire_timer = fire_timer + delta
    if fire_timer >= fire_rate then
        fire_timer = 0
        spawn(
            '{'
            .. '"position": { "x": ' .. pos.x - 10 .. ', "y": ' .. pos.y + 15 .. ' },'
            .. '"proposed_position": { "x": ' .. pos.x - 10 .. ', "y": ' .. pos.y + 15 .. ' },'
            .. '"velocity": { "x": -300.0, "y": 0.0 },'
            .. '"drawable": { "width": 15.0, "height": 5.0, "r": 255, "g": 0, "b": 0 },'
            .. '"script": { "file": "bullet.lua"}'
            .. '}'
        )
    end
end
