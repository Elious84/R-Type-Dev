-- Turret Enemy Script
-- Static enemy that shoots at the player
-- Scrolls with the level but doesn't move on its own
-- Uses sprite animation based on firing direction

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

local SCROLL_SPEED = -156.25
local TURRET_SIZE = 34  -- 17 * 2 (scaled)

-- Sprite constants
local FRAME_WIDTH = 17
local FRAME_HEIGHT = 17

-- Turret settings
local FIRE_RATE = 1.5            -- Seconds between shots
local PROJECTILE_SPEED = 250     -- Projectile speed in pixels/sec
local DETECTION_RANGE = 600      -- Only fire if player within range

-- Sprite columns based on firing direction
-- Line 0: floor turrets, Line 1: ceiling turrets
-- Columns:
--   0: horizontal left
--   1: diagonal left
--   2: up-left
--   3: up-right
--   4: diagonal right
--   5: horizontal right

-- State per entity
local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            fire_timer = 0,
            initialized = false,
            is_ceiling = false,  -- true if turret is on ceiling
            current_column = 0   -- current sprite column
        }
    end
    return states[id]
end

-- Determine sprite column based on direction to player
local function get_sprite_column(dx, dy, is_ceiling)
    -- For ceiling turrets, flip the vertical direction
    local adj_dy = dy
    if is_ceiling then
        adj_dy = -dy
    end
    
    -- Calculate absolute values for comparison
    local abs_dx = math.abs(dx)
    local abs_dy = math.abs(adj_dy)
    
    -- Determine angle zone using ratios
    -- tan(30°) ≈ 0.577, tan(60°) ≈ 1.732
    -- Zone 1: Horizontal (angle < 30°) -> abs_dy < abs_dx * 0.577
    -- Zone 2: Diagonal (30° <= angle < 60°) -> between
    -- Zone 3: Vertical (angle >= 60°) -> abs_dy > abs_dx * 1.732
    
    local is_horizontal = abs_dy < abs_dx * 0.6
    local is_vertical = abs_dy > abs_dx * 1.7
    -- Diagonal is everything in between
    
    -- Left side (player is to the left of turret, dx < 0)
    if dx < 0 then
        if is_horizontal then
            return 0  -- horizontal left
        elseif is_vertical then
            return 2  -- up-left (vertical)
        else
            return 1  -- diagonal left
        end
    else
        -- Right side (player is to the right of turret, dx >= 0)
        if is_horizontal then
            return 5  -- horizontal right
        elseif is_vertical then
            return 3  -- up-right (vertical)
        else
            return 4  -- diagonal right
        end
    end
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

-- Spawn a projectile aimed at the player
local function spawn_projectile(turret_pos, player)
    -- Calculate direction to player
    local dx = player.x - turret_pos.x
    local dy = player.y - turret_pos.y
    local dist = math.sqrt(dx * dx + dy * dy)

    -- Normalize direction
    local dir_x = dx / dist
    local dir_y = dy / dist

    -- Apply speed to get velocity
    local vel_x = dir_x * PROJECTILE_SPEED
    local vel_y = dir_y * PROJECTILE_SPEED

    -- Spawn position: center of turret + offset in direction of player
    local spawn_offset = 20
    local spawn_x = turret_pos.x + TURRET_SIZE / 2 - 5 + (dir_x * spawn_offset)
    local spawn_y = turret_pos.y + TURRET_SIZE / 2 - 5 + (dir_y * spawn_offset)

    -- Spawn enemy projectile with animated missile sprite (5 frames, animation in script)
    spawn(
        '{'
        .. '"position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"proposed_position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
        .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": 1.5, "scaleY": 1.5 },'
        .. '"sprite": { "path": "engine/assets/sprites/misille.gif", "srcX": 0, "srcY": 0, "srcWidth": 15, "srcHeight": 12 },'
        .. '"collision": {},'
        .. '"rectangular_hitbox": { "width": 22.0, "height": 18.0 },'
        .. '"layer": { "ids": [' .. LAYERS.ENEMY_PROJECTILE .. '] },'
        .. '"mask": { "ids": [' .. LAYERS.PLAYER .. '] },'
        .. '"script": { "file": "enemies/turret_projectile.lua" }'
        .. '}'
    )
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

    -- Get sprite component
    local ok_spr, sprite = pcall(function()
        local s = get_sprite(entity_id)
        local _ = s.srcX
        return s
    end)

    -- Initialize state
    if not st.initialized then
        st.fire_timer = math.random() * FIRE_RATE
        -- Determine if ceiling or floor turret based on Y position
        -- Ceiling turrets are at Y < 300, floor turrets at Y >= 300
        st.is_ceiling = pos.y < 300
        st.initialized = true
    end

    -- Update fire timer
    st.fire_timer = st.fire_timer + delta

    -- Find nearest player
    local nearest_player = find_nearest_player(pos)

    -- Update sprite based on player direction
    if nearest_player and ok_spr then
        local column = get_sprite_column(nearest_player.dx, nearest_player.dy, st.is_ceiling)
        st.current_column = column
        
        -- Update sprite srcX based on column
        sprite.srcX = column * FRAME_WIDTH
        
        -- srcY is based on whether it's ceiling (line 1) or floor (line 0)
        sprite.srcY = st.is_ceiling and FRAME_HEIGHT or 0
    end

    -- Fire at player if in range and timer ready
    if nearest_player and nearest_player.dist < DETECTION_RANGE then
        if st.fire_timer >= FIRE_RATE then
            spawn_projectile(pos, nearest_player)
            st.fire_timer = 0
        end
    end

    -- Destroy if off screen
    if pos.x < -50 then
        states[entity_id] = nil
        kill(entity_id)
    end
end

function input_manager(input, entity_id, delta)
    -- Turret doesn't respond to input
end
