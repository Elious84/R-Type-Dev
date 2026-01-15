-- Turret Projectile Script
-- Enemy projectile that travels toward the player
-- Destroys itself on collision with player or when off-screen

function on_update(entity_id, delta)
    -- Get position
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if not ok_pos then return end

    -- Destroy if off-screen
    if pos.x < -50 or pos.x > 1920 or pos.y < -50 or pos.y > 650 then
        kill(entity_id)
        return
    end

    -- Check collision
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    -- Handle collision - destroy projectile on any collision
    -- Since our mask is [1] (player layer only), any collision means we hit a player
    if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
        -- TODO: Deal damage to player here later
        kill(entity_id)
        return
    end
end

function input_manager(input, entity_id, delta)
    -- Projectile doesn't respond to input
end
