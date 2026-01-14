-- Laser Beam Script
-- Charged laser projectile that destroys itself when off-screen or on collision
-- Uses both collision component and events for reliable detection

-- Helper function to spawn big impact particles
local function spawn_laser_impact_particles(x, y)
    spawn(
        '{'
        .. '"transform2d": { "x": ' .. x .. ', "y": ' .. y .. ', "rotation": 0.0, "scaleX": 1.0, "scaleY": 1.0 },'
        .. '"position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
        .. '"proposed_position": { "x": ' .. x .. ', "y": ' .. y .. ' },'
        .. '"velocity": { "x": -156.25, "y": 0.0 },'
        .. '"particle_emitter": {'
        .. '  "velocityX": -156.25, "velocityY": 0.0,'
        .. '  "velocityVarX": 150.0, "velocityVarY": 150.0,'
        .. '  "gravityX": 0.0, "gravityY": 30.0,'
        .. '  "lifetime": 0.8, "lifetimeVar": 0.2,'
        .. '  "emissionRate": 100.0, "maxParticles": 60,'
        .. '  "startR": 100, "startG": 200, "startB": 255, "startA": 255,'
        .. '  "endR": 0, "endG": 100, "endB": 255, "endA": 0,'
        .. '  "startSize": 10.0, "endSize": 2.0,'
        .. '  "shape": 0,'
        .. '  "active": true, "oneShot": true, "burst": true'
        .. '},'
        .. '"life_time": { "time": 0.5 }'
        .. '}'
    )
end

-- Helper to handle collision and spawn particles
local function handle_collision(entity_id, pos)
    -- Sprite-based projectile: 32x16 at variable scale (2.0-3.5)
    -- Use hitbox to get actual size
    local impact_x = pos.x + 80  -- Approximate right edge
    local impact_y = pos.y + 24  -- Center vertically

    spawn_laser_impact_particles(impact_x, impact_y)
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
    -- Laser beam doesn't respond to input
end
