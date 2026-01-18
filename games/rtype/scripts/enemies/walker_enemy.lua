-- Walker Enemy Script - Physics-based AI
-- Sprite: 6 colonnes x 2 lignes (33x33 pixels par frame)
--   - Colonnes 0-2: direction gauche
--   - Colonnes 3-5: direction droite
--   - Ligne 0: animation marche
--   - Ligne 1: animation saut

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

local FRAME_WIDTH = 33
local FRAME_HEIGHT = 33
local SCROLL_SPEED = -156.25
local WALK_SPEED = 80
local ENEMY_HEIGHT = 66

-- Physics constants
local GRAVITY = 800              -- Gravity acceleration (pixels/s^2)
local JUMP_IMPULSE = -450        -- Initial upward velocity when jumping (negative = up)
local FLOOR_Y = 575              -- Floor position
local MAX_FALL_SPEED = 500       -- Terminal velocity

-- AI constants
local DETECTION_RANGE = 400      -- Range to detect and chase player
local JUMP_ATTACK_RANGE = 200    -- Range to trigger jump attack

-- State per entity
local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            dir = -1,              -- -1=left, 1=right
            anim_timer = 0,
            anim_frame = 0,
            vel_y = 0,             -- Vertical velocity (gravity-based)
            grounded = true,       -- Is on ground?
            chasing_player = false,
            jump_cooldown = 0      -- Cooldown before next jump
        }
    end
    return states[id]
end

-- Find the nearest player entity
local function find_nearest_player(my_pos)
    local players = get_entities_by_layer(LAYERS.PLAYER)
    local nearest = nil
    local min_dist = math.huge

    for _, player_id in ipairs(players) do
        local ok, player_pos = pcall(function()
            local p = get_position(player_id)
            local _ = p.x
            return p
        end)

        if ok and player_pos then
            local dx = player_pos.x - my_pos.x
            local dy = player_pos.y - my_pos.y
            local dist = math.sqrt(dx * dx + dy * dy)

            if dist < min_dist then
                min_dist = dist
                nearest = {
                    id = player_id,
                    x = player_pos.x,
                    y = player_pos.y,
                    dist = dist,
                    dx = dx,
                    dy = dy
                }
            end
        end
    end

    return nearest
end

-- Check if entity collided with a wall (horizontal collision)
local function is_horizontal_wall_collision(col)
    if not col or col.toi >= 1.0 then
        return false
    end
    -- Horizontal collision has x normal != 0
    return math.abs(col.x) > 0.5
end

-- Check if entity collided with ground (vertical collision from above)
local function is_ground_collision(col)
    if not col or col.toi >= 1.0 then
        return false
    end
    -- Ground collision has y normal pointing up (negative y in collision means we hit from above)
    return col.y < -0.5
end

-- Check if entity collided with player
local function is_player_collision(collision_entity_id)
    if collision_entity_id == 0 then
        return false
    end
    
    -- Additional safety check: ensure entity still exists
    local entity_exists = pcall(function()
        get_collision(collision_entity_id)
        return true
    end)
    
    if not entity_exists then
        return false -- Entity no longer exists
    end
    
    local ok, layer = pcall(function()
        return get_layer(collision_entity_id)
    end)
    if ok and layer then
        return layer:has_layer(LAYERS.PLAYER)
    end
    return false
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

    -- Update cooldown
    if st.jump_cooldown > 0 then
        st.jump_cooldown = st.jump_cooldown - delta
    end

    -- Update animation timer
    st.anim_timer = st.anim_timer + delta
    if st.anim_timer > 0.1 then
        st.anim_frame = (st.anim_frame + 1) % 3
        st.anim_timer = 0
    end

    -- Check collision (ignore self-collision)
    local ok_col, col = pcall(function() return get_collision(entity_id) end)
    local has_collision = ok_col and col and col.toi < 1.0
    local collision_entity = 0
    if has_collision then
        collision_entity = col.entityId
        -- Ignore self-collision (shouldn't happen but just in case)
        if collision_entity == entity_id then
            has_collision = false
            collision_entity = 0
        end
    end

    -- Check ground status
    local ground_level = FLOOR_Y - ENEMY_HEIGHT

    -- Ground detection: either on floor or collided with ground from above
    if pos.y >= ground_level - 2 then  -- Small buffer to prevent jitter
        if pos.y > ground_level then
            pos.y = ground_level
        end
        st.grounded = true
        if st.vel_y > 0 then  -- Only reset if falling
            st.vel_y = 0
        end
    elseif has_collision and is_ground_collision(col) and st.vel_y >= 0 then
        -- Only ground if we were falling (not jumping up through platforms)
        st.grounded = true
        st.vel_y = 0
    else
        st.grounded = false
    end

    -- Find nearest player
    local nearest_player = find_nearest_player(pos)

    -- AI Decision Making (only when grounded)
    if st.grounded then
        -- Check for horizontal wall collision - jump to dodge
        if has_collision and is_horizontal_wall_collision(col) and st.jump_cooldown <= 0 then
            st.vel_y = JUMP_IMPULSE
            st.grounded = false
            st.jump_cooldown = 0.6
        -- Check if player is nearby and in attack range - jump attack!
        elseif nearest_player and nearest_player.dist < JUMP_ATTACK_RANGE and st.jump_cooldown <= 0 then
            st.vel_y = JUMP_IMPULSE * 1.2  -- Stronger jump for attack
            st.grounded = false
            st.chasing_player = true
            st.jump_cooldown = 0.8

            -- Face the player
            if nearest_player.dx > 0 then
                st.dir = 1
            else
                st.dir = -1
            end
        -- Check if player is in detection range - chase them
        elseif nearest_player and nearest_player.dist < DETECTION_RANGE then
            st.chasing_player = true
            -- Face the player
            if nearest_player.dx > 0 then
                st.dir = 1
            else
                st.dir = -1
            end
        else
            st.chasing_player = false
        end

        -- If collided with player while grounded, jump back and deal damage
        if has_collision and is_player_collision(collision_entity) and st.jump_cooldown <= 0 then
            -- Signal that this player was hit (for health system)
            if not _G.player_hit_by_enemy then
                _G.player_hit_by_enemy = {}
            end
            _G.player_hit_by_enemy[collision_entity] = true

            st.vel_y = JUMP_IMPULSE
            st.grounded = false
            st.dir = st.dir * -1  -- Reverse direction
            st.jump_cooldown = 0.5
        end
    end

    -- Apply gravity when not grounded
    if not st.grounded then
        st.vel_y = st.vel_y + GRAVITY * delta
        -- Clamp to terminal velocity
        if st.vel_y > MAX_FALL_SPEED then
            st.vel_y = MAX_FALL_SPEED
        end
    end

    -- Set horizontal velocity: scroll + walk direction
    -- Walking continues during jump (momentum preserved)
    local speed_mult = st.chasing_player and 1.5 or 1.0
    vel.x = SCROLL_SPEED + (WALK_SPEED * st.dir * speed_mult)

    -- Set vertical velocity (gravity-based)
    vel.y = st.vel_y

    -- Set sprite frame based on direction
    if st.dir < 0 then
        -- Left: columns 0, 1, 2
        sprite.srcX = st.anim_frame * FRAME_WIDTH
    else
        -- Right: columns 3, 4, 5
        sprite.srcX = (3 + st.anim_frame) * FRAME_WIDTH
    end

    -- Set sprite row based on grounded state
    if not st.grounded then
        sprite.srcY = FRAME_HEIGHT  -- Row 1: jump/air
    else
        sprite.srcY = 0  -- Row 0: walk
    end

    -- Destroy if off screen (left side)
    if pos.x < -100 then
        states[entity_id] = nil
        kill(entity_id)
    end
end

function input_manager(input, entity_id, delta)
end
