-- Boss Script
-- Multi-phase boss with different attack patterns based on health

local MOVEMENT_SPEED = 60.0
local PHASE_1_HEALTH = 500  -- Full health
local PHASE_2_HEALTH = 300  -- 60% health
local PHASE_3_HEALTH = 100  -- 20% health

-- Attack patterns
local SPIRAL_FIRE_RATE = 0.3
local BURST_FIRE_RATE = 1.5
local SPRAY_FIRE_RATE = 0.1
local BULLET_SPEED = 180.0

local state = {
    phase = 1,
    last_fire_time = 0,
    movement_direction = 1,  -- 1 for down, -1 for up
    attack_timer = 0,
    spiral_angle = 0,
    burst_count = 0,
    spray_count = 0
}

-- Helper: Spawn a bullet at angle
local function spawn_bullet_at_angle(x, y, angle, speed)
    local vel_x = math.cos(math.rad(angle)) * speed
    local vel_y = math.sin(math.rad(angle)) * speed

    spawn(
        '{'
        .. '"position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
        .. '"proposed_position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
        .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
        .. '"drawable": { "width": 12.0, "height": 12.0, "r": 255, "g": 50, "b": 50 },'
        .. '"layer": { "ids": [2] },'
        .. '"mask": { "ids": [1] },'
        .. '"circular_hitbox": { "radius": 6 },'
        .. '"life_time": { "time": 6.0 },'
        .. '"script": { "file": "projectiles/bullet_enemy.lua" }'
        .. '}'
    )
end

-- Phase 1: Spiral pattern
local function attack_phase_1(entity_id, current_time, pos, drawable)
    if current_time - state.last_fire_time >= SPIRAL_FIRE_RATE then
        state.last_fire_time = current_time

        -- Fire bullet in spiral
        local bullet_x = pos.x
        local bullet_y = pos.y + drawable.height / 2

        spawn_bullet_at_angle(bullet_x, bullet_y, state.spiral_angle, BULLET_SPEED)

        state.spiral_angle = state.spiral_angle + 30
        if state.spiral_angle >= 360 then
            state.spiral_angle = 0
        end
    end
end

-- Phase 2: Burst pattern
local function attack_phase_2(entity_id, current_time, pos, drawable)
    if state.burst_count > 0 then
        if current_time - state.last_fire_time >= 0.1 then
            state.last_fire_time = current_time
            state.burst_count = state.burst_count - 1

            local bullet_x = pos.x
            local bullet_y = pos.y + drawable.height / 2

            -- Fire 5 bullets in spread
            for i = -2, 2 do
                local angle = 180 + (i * 20)
                spawn_bullet_at_angle(bullet_x, bullet_y, angle, BULLET_SPEED)
            end
        end
    elseif current_time - state.last_fire_time >= BURST_FIRE_RATE then
        state.last_fire_time = current_time
        state.burst_count = 3
    end
end

-- Phase 3: Rapid spray
local function attack_phase_3(entity_id, current_time, pos, drawable)
    if current_time - state.last_fire_time >= SPRAY_FIRE_RATE then
        state.last_fire_time = current_time

        local bullet_x = pos.x
        local bullet_y = pos.y + drawable.height / 2

        -- Random spray
        local angle = 180 + math.random(-45, 45)
        spawn_bullet_at_angle(bullet_x, bullet_y, angle, BULLET_SPEED * 1.2)
    end
end

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)
    local current_time = time.now
    local drawable = get_drawable(entity_id)

    -- Determine phase based on health (estimated from collisions)
    -- Note: In full implementation, we would check actual health component
    -- For now, phase transitions happen based on time
    if current_time > 30 and state.phase == 1 then
        state.phase = 2
        state.burst_count = 0
    elseif current_time > 60 and state.phase == 2 then
        state.phase = 3
    end

    -- Vertical movement pattern
    vel.x = 0
    vel.y = MOVEMENT_SPEED * state.movement_direction

    -- Bounce between vertical bounds
    if pos.y <= 50 then
        state.movement_direction = 1
        vel.y = MOVEMENT_SPEED
    elseif pos.y >= 450 then
        state.movement_direction = -1
        vel.y = -MOVEMENT_SPEED
    end

    -- Execute attack pattern based on phase
    if state.phase == 1 then
        attack_phase_1(entity_id, current_time, pos, drawable)
    elseif state.phase == 2 then
        attack_phase_2(entity_id, current_time, pos, drawable)
    elseif state.phase == 3 then
        attack_phase_3(entity_id, current_time, pos, drawable)
    end

    -- Visual feedback based on phase
    if state.phase == 2 then
        drawable.r = 255
        drawable.g = 100
        drawable.b = 0
    elseif state.phase == 3 then
        drawable.r = 200
        drawable.g = 0
        drawable.b = 200
    end

    -- Check collision
    local collision = get_collision(entity_id)
    if collision then
        -- Hit by bullet
    end
end
