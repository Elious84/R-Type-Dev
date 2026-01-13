-- Turret Enemy: Stationary, fires in multiple directions
local fire_timer = 0
local fire_rate = 1.5
local burst_count = 0
local max_bursts = 3

function on_update(entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)

    -- Stationary
    vel.x = 0
    vel.y = 0

    fire_timer = fire_timer + delta
    if fire_timer >= fire_rate then
        fire_timer = 0

        -- Fire spread shot (3 bullets)
        local angles = {-30, 0, 30}
        for i, angle in ipairs(angles) do
            local rad = math.rad(angle)
            local speed = 200
            local vx = -math.cos(rad) * speed
            local vy = math.sin(rad) * speed

            spawn(
                '{'
                .. '"position": { "x": ' .. pos.x - 10 .. ', "y": ' .. pos.y + 15 .. ' },'
                .. '"proposed_position": { "x": ' .. pos.x - 10 .. ', "y": ' .. pos.y + 15 .. ' },'
                .. '"velocity": { "x": ' .. vx .. ', "y": ' .. vy .. ' },'
                .. '"drawable": { "width": 10.0, "height": 10.0, "r": 255, "g": 100, "b": 0 },'
                .. '"script": { "file": "bullet.lua"}'
                .. '}'
            )
        end
    end
end
