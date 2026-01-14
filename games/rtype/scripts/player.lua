function input_manager(input, entity_id, delta)
    -- Safely get components and test property access
    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x  -- Test property access
        return v
    end)
    if not success_vel then return end

    local success_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x  -- Test property access
        return p
    end)
    if not success_pos then return end

    -- Try to get drawable (optional - some entities use sprites instead)
    local drawable = nil
    local success_draw = pcall(function()
        local d = get_drawable(entity_id)
        local _ = d.width  -- Test property access
        return d
    end)
    if success_draw then
        drawable = success_draw
    end

    local up = 265
    local down = 264
    local left = 262
    local right = 263
    local fire = 32

    vel.x = 0
    vel.y = 0

    if input == fire then
        -- Use sprite dimensions if drawable not available
        local bulletX = pos.x
        local bulletY = pos.y
        if drawable then
            bulletX = pos.x + drawable.width
            bulletY = pos.y + drawable.height / 2
        else
            -- Default bullet spawn position (sprite is 33x17, scaled 2x = 66x34)
            bulletX = pos.x + 66
            bulletY = pos.y + 17
        end
        spawn(
            '{'
            .. '"position": { "x": ' .. bulletX .. ', "y": ' .. bulletY .. ' },'
            .. '"proposed_position": { "x": ' .. bulletX .. ', "y": ' .. bulletY .. ' },'
            .. '"velocity": { "x": 350.0, "y": 0.0 },'
            .. '"drawable": { "width": 20.0, "height": 5.0, "r": 255, "g": 255, "b": 255 },'
            .. '"script": { "file": "bullet.lua"}'
            .. '}'
        )
    end
    if input == up then
        vel.y = -100
    end
    if input == left then
        vel.x = 100
    end
    if input == down then
        vel.y = 100
    end
    if input == right then
        vel.x = -100
    end
end

function on_update(entity_id, delta)
    -- Safely get velocity component and test property access
    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x  -- Test property access
        local _ = v.y  -- Test property access
        return v
    end)
    if not success_vel then
        return
    end

    -- Safely try to get sprite component and test property access
    local success_sprite, sprite = pcall(function()
        local s = get_sprite(entity_id)
        local _ = s.srcX  -- Test property access
        return s
    end)
    if not success_sprite then
        return  -- Entity doesn't have a sprite component
    end

    -- Sprite animation columns (5 columns total, 33 pixels each)
    -- Columns 0-1: Animation vers le bas (use column 0)
    -- Column 2: Position neutre (milieu)
    -- Columns 3-4: Animation vers le haut (use column 3)
    local COL_DOWN = 0      -- Column 0: down animation (first of columns 1-2)
    local COL_NEUTRAL = 66  -- Column 2: neutral position (2 * 33)
    local COL_UP = 99       -- Column 3: up animation (first of columns 4-5, 3 * 33)

    -- Update sprite based on vertical velocity (protect property access)
    local success_update = pcall(function()
        local vel_y = vel.y  -- Access property inside pcall
        if vel_y < -10 then
            sprite.srcX = COL_UP
        elseif vel_y > 10 then
            sprite.srcX = COL_DOWN
        else
            sprite.srcX = COL_NEUTRAL
        end
    end)
end
