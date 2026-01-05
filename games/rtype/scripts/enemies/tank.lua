-- Enemy Tank Script
-- Slow, heavily armored enemy with burst fire

local SPEED = 50.0
local FIRE_RATE = 2.0  -- Seconds between bursts
local BURST_COUNT = 3
local BURST_DELAY = 0.15
local BULLET_SPEED = 200.0

local state = {
    last_fire_time = -2.0,  -- Start ready to fire
    burst_count = 0,
    burst_timer = 0
}

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)
    local current_time = time.now
    local drawable = get_drawable(entity_id)

    -- Move slowly left
    vel.x = -SPEED
    vel.y = 0

    -- Handle burst firing
    if state.burst_count > 0 then
        state.burst_timer = state.burst_timer + delta
        if state.burst_timer >= BURST_DELAY then
            state.burst_timer = 0
            state.burst_count = state.burst_count - 1

            -- Fire bullet
            local bullet_x = pos.x
            local bullet_y = pos.y + drawable.height / 2

            spawn(
                '{'
                .. '"position": { "x": ' .. bullet_x .. ', "y": ' .. bullet_y .. ' },'
                .. '"proposed_position": { "x": ' .. bullet_x .. ', "y": ' .. bullet_y .. ' },'
                .. '"velocity": { "x": ' .. -BULLET_SPEED .. ', "y": 0.0 },'
                .. '"drawable": { "width": 10.0, "height": 10.0, "r": 200, "g": 200, "b": 0 },'
                .. '"layer": { "ids": [2] },'
                .. '"mask": { "ids": [1] },'
                .. '"rectangular_hitbox": { "width": 10, "height": 10 },'
                .. '"life_time": { "time": 5.0 },'
                .. '"script": { "file": "projectiles/bullet_enemy.lua" }'
                .. '}'
            )
        end
    elseif current_time - state.last_fire_time >= FIRE_RATE and pos.x < 750 then
        -- Start new burst
        state.last_fire_time = current_time
        state.burst_count = BURST_COUNT
        state.burst_timer = 0
    end

    -- Destroy if off-screen
    if pos.x < -60 then
        -- Will be cleaned up
    end

    -- Check collision
    local collision = get_collision(entity_id)
    if collision then
        -- Hit by bullet
    end
end
