-- Bullet Script
-- Simple projectile that destroys itself when off-screen or on collision
-- Uses both collision component and events for reliable detection

-- Helper function to spawn impact particles
local function spawn_impact_particles(x, y)
    spawn(
        '{'
        .. '"transform2d": { "x": ' .. x .. ', "y": ' .. y .. ', "rotation": 0.0, "scaleX": 1.0, "scaleY": 1.0 },'
        .. '"position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
        .. '"proposed_position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
        .. '"velocity": { "x": -156.25, "y": 0.0 },'
        .. '"particle_emitter": {'
        .. '  "velocityX": -156.25, "velocityY": 0.0,'
        .. '  "velocityVarX": 30.0, "velocityVarY": 30.0,'
        .. '  "gravityX": 0.0, "gravityY": 0.0,'
        .. '  "lifetime": 0.6, "lifetimeVar": 0.1,'
        .. '  "emissionRate": 50.0, "maxParticles": 12,'
        .. '  "startR": 255, "startG": 255, "startB": 100, "startA": 255,'
        .. '  "endR": 255, "endG": 100, "endB": 0, "endA": 0,'
        .. '  "startSize": 6.0, "endSize": 2.0,'
        .. '  "shape": 0,'
        .. '  "active": true, "oneShot": true, "burst": true'
        .. '},'
        .. '"life_time": { "time": 0.5 }'
        .. '}'
    )
end

-- Helper to handle collision and spawn particles
local function handle_collision(entity_id, pos)
    -- Sprite-based projectile: 32x16 at 2x scale = 64x32
    local impact_x = pos.x + 64  -- Right edge of sprite
    local impact_y = pos.y + 16  -- Center vertically

    spawn_impact_particles(impact_x, impact_y)
    kill(entity_id)
end

function on_update(entity_id, delta)
    -- Get position
    local success_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if not success_pos then
        return
    end

    -- Destroy if off-screen
    if pos.x > 1920 or pos.x < -50 then
        kill(entity_id)
        return
    end

    -- Method 1: Check collision component directly (most reliable)
    local success_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if success_col and col.toi < 1.0 then
        handle_collision(entity_id, pos)
        return
    end

    -- Method 2: Check collision events (backup)
    local collisions = read_events(EventType.Collision)
    for _, event in ipairs(collisions) do
        if event.senderId == entity_id then
            handle_collision(entity_id, pos)
            return
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Bullet doesn't respond to input
end
