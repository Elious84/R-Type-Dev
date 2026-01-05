-- Enemy Shooter Script
-- Moves in pattern and fires bullets toward player

local SPEED = 90.0
local FIRE_RATE = 1.5  -- Seconds between shots
local BULLET_SPEED = 250.0
local PLAYER_ASSUMED_X = 100.0
local PLAYER_ASSUMED_Y = 300.0

local state = {
    last_fire_time = 0
}

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)
    local current_time = time.now
    local drawable = get_drawable(entity_id)

    -- Move left
    vel.x = -SPEED
    vel.y = 0

    -- Fire bullets at intervals
    if current_time - state.last_fire_time >= FIRE_RATE and pos.x < 750 then
        state.last_fire_time = current_time

        -- Calculate direction to assumed player position
        local bullet_x = pos.x
        local bullet_y = pos.y + drawable.height / 2

        local dx = PLAYER_ASSUMED_X - bullet_x
        local dy = PLAYER_ASSUMED_Y - bullet_y
        local distance = math.sqrt(dx * dx + dy * dy)

        local vel_x = -BULLET_SPEED
        local vel_y = 0

        if distance > 0 then
            vel_x = (dx / distance) * BULLET_SPEED
            vel_y = (dy / distance) * BULLET_SPEED
        end

        -- Spawn bullet
        spawn(
            '{'
            .. '"position": { "x": ' .. bullet_x .. ', "y": ' .. bullet_y .. ' },'
            .. '"proposed_position": { "x": ' .. bullet_x .. ', "y": ' .. bullet_y .. ' },'
            .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
            .. '"drawable": { "width": 8.0, "height": 8.0, "r": 255, "g": 0, "b": 0 },'
            .. '"layer": { "ids": [2] },'
            .. '"mask": { "ids": [1] },'
            .. '"rectangular_hitbox": { "width": 8, "height": 8 },'
            .. '"life_time": { "time": 5.0 },'
            .. '"script": { "file": "projectiles/bullet_enemy.lua" }'
            .. '}'
        )
    end

    -- Destroy if off-screen
    if pos.x < -50 then
        kill(entity_id)
        return  -- Exit early to avoid further processing
    end

    -- Check collision
    local collision = get_collision(entity_id)
    if collision then
        -- Hit by bullet
    end
end
