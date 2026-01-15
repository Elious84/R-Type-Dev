-- Walker Enemy Script
-- Sprite: 6 colonnes x 2 lignes (33x33 pixels par frame)
--   - Colonnes 0-2: direction gauche
--   - Colonnes 3-5: direction droite
--   - Ligne 0: animation marche
--   - Ligne 1: animation saut

local FRAME_WIDTH = 33
local FRAME_HEIGHT = 33
local SCROLL_SPEED = -156.25
local WALK_SPEED = 40

-- State per entity
local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            dir = -1,              -- -1=gauche, 1=droite
            anim_timer = 0,
            anim_frame = 0,
            jumping = false,
            jump_timer = 0
        }
    end
    return states[id]
end

function on_update(entity_id, delta)
    local st = get_state(entity_id)

    -- Get components
    local ok_pos, pos = pcall(function() local p = get_position(entity_id); local _ = p.x; return p end)
    if not ok_pos then return end

    local ok_vel, vel = pcall(function() local v = get_velocity(entity_id); local _ = v.x; return v end)
    if not ok_vel then return end

    local ok_spr, sprite = pcall(function() local s = get_sprite(entity_id); local _ = s.srcX; return s end)
    if not ok_spr then return end

    -- Update animation timer
    st.anim_timer = st.anim_timer + delta
    if st.anim_timer > 0.1 then
        st.anim_frame = (st.anim_frame + 1) % 3
        st.anim_timer = 0
    end

    -- Check collision with player (layer 1)
    local ok_col, col = pcall(function() return get_collision(entity_id) end)
    if ok_col and col and col.toi < 1.0 then
        -- Collision detected - jump and change direction
        if not st.jumping then
            st.jumping = true
            st.jump_timer = 0
        end
        st.dir = st.dir * -1
    end

    -- Handle jump animation (0.4 sec)
    if st.jumping then
        st.jump_timer = st.jump_timer + delta
        if st.jump_timer > 0.4 then
            st.jumping = false
        end
    end

    -- Set velocity: scroll + walk direction
    vel.x = SCROLL_SPEED + (WALK_SPEED * st.dir)
    vel.y = 0

    -- Set sprite frame based on direction
    if st.dir < 0 then
        -- Gauche: colonnes 0, 1, 2
        sprite.srcX = st.anim_frame * FRAME_WIDTH
    else
        -- Droite: colonnes 3, 4, 5
        sprite.srcX = (3 + st.anim_frame) * FRAME_WIDTH
    end

    -- Set sprite row based on jump state
    if st.jumping then
        sprite.srcY = FRAME_HEIGHT  -- Ligne 1: saut
    else
        sprite.srcY = 0  -- Ligne 0: marche
    end

    -- Destroy if off screen
    if pos.x < -100 then
        states[entity_id] = nil
        kill(entity_id)
    end
end

function input_manager(input, entity_id, delta)
end
