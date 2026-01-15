-- Turret Projectile Script
-- Enemy projectile that travels toward the player
-- Destroys itself on collision with player or when off-screen

local LAYER_PLAYER = 1

-- Check if collided entity is player
local function is_player(entity_id)
    if entity_id == 0 then return false end
    local ok, layer = pcall(function()
        return get_layer(entity_id)
    end)
    if ok and layer then
        return layer:has_layer(LAYER_PLAYER)
    end
    return false
end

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

    -- Handle collision with player
    if ok_col and col.toi < 1.0 then
        local hit_entity = col.entityId

        if is_player(hit_entity) then
            -- TODO: Deal damage to player here later
            kill(entity_id)
            return
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Projectile doesn't respond to input
end
