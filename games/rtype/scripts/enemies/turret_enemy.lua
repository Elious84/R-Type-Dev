-- Turret Enemy Script
-- Static enemy that shoots at the player
-- Scrolls with the level but doesn't move on its own

local SCROLL_SPEED = -156.25
local TURRET_SIZE = 26

-- Turret settings
local FIRE_RATE = 1.5            -- Seconds between shots
local PROJECTILE_SPEED = 250     -- Projectile speed in pixels/sec
local DETECTION_RANGE = 600      -- Only fire if player within range

-- Layer IDs
local LAYER_PLAYER = 1

-- State per entity
local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            fire_timer = 0,
            initialized = false
        }
    end
    return states[id]
end

-- Find the nearest player entity
local function find_nearest_player(my_pos)
    local players = get_entities_by_layer(LAYER_PLAYER)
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
    -- Offset by 20px to spawn outside the turret body
    local spawn_offset = 20
    local spawn_x = turret_pos.x + TURRET_SIZE / 2 - 5 + (dir_x * spawn_offset)
    local spawn_y = turret_pos.y + TURRET_SIZE / 2 - 5 + (dir_y * spawn_offset)

    -- Spawn enemy projectile (red/orange square)
    spawn(
        '{'
        .. '"position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"proposed_position": { "x": ' .. spawn_x .. ', "y": ' .. spawn_y .. ' },'
        .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
        .. '"drawable": { "width": 10.0, "height": 10.0, "r": 255, "g": 100, "b": 0 },'
        .. '"collision": {},'
        .. '"rectangular_hitbox": { "width": 10.0, "height": 10.0 },'
        .. '"layer": { "ids": [4] },'
        .. '"mask": { "ids": [1] },'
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

    -- Randomize initial fire timer so turrets don't all fire at once
    if not st.initialized then
        st.fire_timer = math.random() * FIRE_RATE
        st.initialized = true
    end

    -- Update fire timer
    st.fire_timer = st.fire_timer + delta

    -- Find nearest player
    local nearest_player = find_nearest_player(pos)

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
