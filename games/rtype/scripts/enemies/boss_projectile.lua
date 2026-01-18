-- Boss Projectile Script
-- Orange orb projectile fired by the boss
-- Destroys itself on collision with player or when off-screen

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Sprite settings (orange orbs at bottom of boss sprite sheet)
local SPRITE_WIDTH = 17
local SPRITE_HEIGHT = 17

function on_update(entity_id, delta)
    -- Get position
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if not ok_pos then return end

    -- Destroy if off-screen
    if pos.x < -50 or pos.x > 900 or pos.y < -50 or pos.y > 650 then
        kill(entity_id)
        return
    end

    -- Check collision
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    -- Handle collision - since mask is [PLAYER], any collision means we hit a player
    if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
        -- Signal that this player was hit by projectile
        if not _G.player_hit_by_projectile then
            _G.player_hit_by_projectile = {}
        end
        _G.player_hit_by_projectile[col.entityId] = true

        kill(entity_id)
        return
    end
end

function input_manager(input, entity_id, delta)
    -- Projectile doesn't respond to input
end
