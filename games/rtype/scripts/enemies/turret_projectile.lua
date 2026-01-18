-- Turret Projectile Script
-- Enemy projectile that travels toward the player
-- Destroys itself on collision with player or when off-screen
-- Animated sprite with 5 frames

-- Animation constants (image is 78x12, 5 frames)
local FRAME_WIDTH = 15.6  -- 78 / 5 ≈ 15.6, using 15
local FRAME_COUNT = 5
local FRAME_TIME = 0.1  -- seconds per frame

-- State per entity for animation
local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            anim_timer = 0,
            anim_frame = 0
        }
    end
    return states[id]
end

function on_update(entity_id, delta)
    local st = get_state(entity_id)

    -- Get position
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if not ok_pos then return end

    -- Get sprite for animation
    local ok_spr, sprite = pcall(function()
        local s = get_sprite(entity_id)
        local _ = s.srcX
        return s
    end)

    -- Update animation (play once, no loop)
    if ok_spr then
        st.anim_timer = st.anim_timer + delta
        if st.anim_timer >= FRAME_TIME and st.anim_frame < FRAME_COUNT - 1 then
            st.anim_frame = st.anim_frame + 1
            st.anim_timer = 0
        end
        sprite.srcX = st.anim_frame * FRAME_WIDTH
    end

    -- Destroy if off-screen
    if pos.x < -50 or pos.x > 1920 or pos.y < -50 or pos.y > 650 then
        states[entity_id] = nil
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
        -- Signal that this player was hit (for health system)
        if not _G.player_hit_by_projectile then
            _G.player_hit_by_projectile = {}
        end
        _G.player_hit_by_projectile[col.entityId] = true

        states[entity_id] = nil
        kill(entity_id)
        return
    end
end

function input_manager(input, entity_id, delta)
    -- Projectile doesn't respond to input
end
