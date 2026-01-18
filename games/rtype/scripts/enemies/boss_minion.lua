-- Boss Minion Script
-- Small enemy that follows players and crashes into them
-- Spawned by boss during Phase 2
-- No complex physics, just direct velocity toward nearest player

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Configuration
local SPEED = 180             -- Movement speed
local TURN_SPEED = 4.0        -- How quickly it turns toward player (higher = faster turn)
local DETECTION_RANGE = 1000  -- Always chase if within range

-- Sprite (from bottom right of boss sprite sheet)
local SPRITE_WIDTH = 32
local SPRITE_HEIGHT = 32

-- State per entity
local states = {}

local function get_state(id)
    if not states[id] then
        states[id] = {
            target_vel_x = -100,
            target_vel_y = 0
        }
    end
    return states[id]
end

-- Find nearest player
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

-- Decrement global minion count
local function on_minion_destroyed()
    if _G.boss_minion_count and _G.boss_minion_count > 0 then
        _G.boss_minion_count = _G.boss_minion_count - 1
    end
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

    -- Get velocity
    local ok_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x
        return v
    end)
    if not ok_vel then return end

    -- Destroy if off screen
    if pos.x < -100 or pos.x > 900 or pos.y < -100 or pos.y > 700 then
        on_minion_destroyed()
        states[entity_id] = nil
        kill(entity_id)
        return
    end

    -- Find and follow nearest player
    local nearest_player = find_nearest_player(pos)

    if nearest_player and nearest_player.dist < DETECTION_RANGE then
        -- Calculate direction to player
        local dist = nearest_player.dist
        if dist > 10 then  -- Avoid division issues when very close
            local dir_x = nearest_player.dx / dist
            local dir_y = nearest_player.dy / dist

            -- Set target velocity toward player
            st.target_vel_x = dir_x * SPEED
            st.target_vel_y = dir_y * SPEED
        end
    end

    -- Smoothly interpolate velocity (creates smooth turning)
    vel.x = vel.x + (st.target_vel_x - vel.x) * delta * TURN_SPEED
    vel.y = vel.y + (st.target_vel_y - vel.y) * delta * TURN_SPEED

    -- Check collision
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
        local ok_layer, layer = pcall(function()
            return get_layer(col.entityId)
        end)

        if ok_layer and layer then
            if layer:has_layer(LAYERS.PLAYER) then
                -- Signal that player was hit
                if not _G.player_hit_by_enemy then
                    _G.player_hit_by_enemy = {}
                end
                _G.player_hit_by_enemy[col.entityId] = true

                -- Destroy minion on impact
                on_minion_destroyed()
                states[entity_id] = nil
                kill(entity_id)
                return
            end

            -- Note: Projectile collision is handled by bullet.lua/laser_beam.lua
            -- which will kill this entity since it's on ENEMY layer
        end
    end
end

function input_manager(input, entity_id, delta)
    -- Minion doesn't respond to input
end
