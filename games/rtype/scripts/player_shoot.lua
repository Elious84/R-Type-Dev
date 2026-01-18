-- Player Shooting Script
-- Features:
--   - Normal shot on quick space press (with cooldown)
--   - Charged laser beam when holding space (charge on hold, fire on release)
--   - GUI charge bar at bottom of screen
--   - Health/lives system with hearts display (LOCAL ONLY - no sync)
--   - Invincibility after being hit
--   - Death animation

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- ============================================================================
-- HEALTH/LIVES SYSTEM (LOCAL ONLY - each client manages its own)
-- ============================================================================

-- Heart sprite configuration (coeur.png: 234x90 total, 2 columns of 117x90)
local HEART_SPRITE = "engine/assets/sprites/coeur.png"
local HEART_WIDTH = 117
local HEART_HEIGHT = 90
local HEART_RED_SRCX = 0     -- Column 0: red heart (full life)
local HEART_GRAY_SRCX = 117  -- Column 1: gray heart (lost life)
local HEART_SCALE = 0.35

-- Health settings
local MAX_LIVES = 4
local INVINCIBILITY_DURATION = 1.5

-- Death animation sprite
local DEATH_SPRITE = "engine/assets/sprites/explosion-dead-player.gif"
local DEATH_FRAME_WIDTH = 32
local DEATH_FRAME_HEIGHT = 33

-- Hit explosion sprite
local HIT_EXPLOSION_SPRITE = "engine/assets/sprites/explosion-player.png"
local HIT_EXPLOSION_FRAME_WIDTH = 32
local HIT_EXPLOSION_FRAME_HEIGHT = 33

-- Heart UI position
local HEARTS_START_X = 10
local HEARTS_START_Y = 10
local HEARTS_SPACING = 45

-- ============================================================================
-- STATE MANAGEMENT PER ENTITY (indexed by entity_id)
-- This ensures each player has its own independent state
-- ============================================================================

-- Table to store state per entity_id
local entity_states = {}

-- Initialize or get state for an entity
local function get_entity_state(entity_id)
    if not entity_states[entity_id] then
        entity_states[entity_id] = {
            -- Health state (LOCAL - not synced)
            lives = MAX_LIVES,
            invincibility_timer = 0,
            is_invincible = false,
            is_dead = false,

            -- Local player detection
            is_local = false,
            hearts_spawned = false,

            -- Shooting state
            shoot_cooldown = 0,
            charge_time = 0,
            space_pressed_this_frame = false,
            space_was_pressed = false,
            cached_pos = nil,
            cached_drawable = nil,

            -- Input state
            input_state = {up = false, down = false, left = false, right = false},

            -- Charge bar state
            charge_bar_initialized = false
        }
    end
    return entity_states[entity_id]
end

-- Spawn heart entities for LOCAL player only
local function spawn_hearts(entity_id)
    local state = get_entity_state(entity_id)
    if state.hearts_spawned then return end
    if not state.is_local then return end

    -- Store this player as the local player for heart_ui.lua to read
    _G.local_player_entity_id = entity_id
    _G.local_player_lives = state.lives  -- Initialize lives for heart_ui.lua

    -- Store the owner for hearts being spawned NOW
    -- Hearts will read this at their initialization
    _G.heart_spawn_owner = entity_id

    for i = 1, MAX_LIVES do
        local heart_x = HEARTS_START_X + (i - 1) * HEARTS_SPACING
        local heart_y = HEARTS_START_Y

        spawn(
            '{'
            .. '"position": { "x": ' .. heart_x .. ', "y": ' .. heart_y .. ' },'
            .. '"proposed_position": { "x": ' .. heart_x .. ', "y": ' .. heart_y .. ' },'
            .. '"velocity": { "x": 0.0, "y": 0.0 },'
            .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": ' .. HEART_SCALE .. ', "scaleY": ' .. HEART_SCALE .. ' },'
            .. '"sprite": { "path": "' .. HEART_SPRITE .. '", "srcX": ' .. HEART_RED_SRCX .. ', "srcY": 0, "srcWidth": ' .. HEART_WIDTH .. ', "srcHeight": ' .. HEART_HEIGHT .. ' },'
            .. '"script": { "file": "heart_ui.lua" },'
            .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] }'
            .. '}'
        )
    end

    state.hearts_spawned = true
end

-- Spawn hit explosion at player position
local function spawn_hit_explosion(entity_id)
    local ok_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)

    if ok_pos then
        spawn(
            '{'
            .. '"position": { "x": ' .. pos.x .. ', "y": ' .. pos.y .. ' },'
            .. '"proposed_position": { "x": ' .. pos.x .. ', "y": ' .. pos.y .. ' },'
            .. '"velocity": { "x": 0.0, "y": 0.0 },'
            .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": 2.0, "scaleY": 2.0 },'
            .. '"sprite": { "path": "' .. HIT_EXPLOSION_SPRITE .. '", "srcX": 0, "srcY": 0, "srcWidth": ' .. HIT_EXPLOSION_FRAME_WIDTH .. ', "srcHeight": ' .. HIT_EXPLOSION_FRAME_HEIGHT .. ' },'
            .. '"script": { "file": "player_hit_explosion.lua" },'
            .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] }'
            .. '}'
        )
    end
end

-- Handle player taking damage (LOCAL ONLY)
local function take_damage(entity_id)
    local state = get_entity_state(entity_id)

    -- Only process damage for LOCAL player
    if not state.is_local then return end
    if state.is_dead then return end
    if state.is_invincible then return end

    -- Reduce lives
    state.lives = state.lives - 1

    -- Update global variable for heart_ui.lua to read
    _G.local_player_lives = state.lives

    -- Start invincibility
    state.is_invincible = true
    state.invincibility_timer = INVINCIBILITY_DURATION

    -- Spawn hit explosion
    spawn_hit_explosion(entity_id)

    -- Check for death
    if state.lives <= 0 then
        state.is_dead = true

        local ok_pos, pos = pcall(function()
            local p = get_position(entity_id)
            local _ = p.x
            return p
        end)

        if ok_pos then
            spawn(
                '{'
                .. '"position": { "x": ' .. pos.x .. ', "y": ' .. pos.y .. ' },'
                .. '"proposed_position": { "x": ' .. pos.x .. ', "y": ' .. pos.y .. ' },'
                .. '"velocity": { "x": 0.0, "y": 0.0 },'
                .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": 2.0, "scaleY": 2.0 },'
                .. '"sprite": { "path": "' .. DEATH_SPRITE .. '", "srcX": 0, "srcY": 0, "srcWidth": ' .. DEATH_FRAME_WIDTH .. ', "srcHeight": ' .. DEATH_FRAME_HEIGHT .. ' },'
                .. '"script": { "file": "player_death_explosion.lua" },'
                .. '"layer": { "ids": [' .. LAYERS.EFFECT .. '] }'
                .. '}'
            )
        end

        kill(entity_id)
    end
end

-- Update invincibility timer
local function update_invincibility(entity_id, delta)
    local state = get_entity_state(entity_id)
    if not state.is_invincible then return end

    state.invincibility_timer = state.invincibility_timer - delta

    if state.invincibility_timer <= 0 then
        state.is_invincible = false
        state.invincibility_timer = 0
    end
end

-- Check for collision with enemies (LOCAL ONLY)
local function check_damage_collision(entity_id)
    local state = get_entity_state(entity_id)

    -- Only check damage for LOCAL player
    if not state.is_local then return end
    if state.is_dead or state.is_invincible then return end

    -- Check if shield is active - if so, ignore all damage
    local has_shield = _G.active_shields and _G.active_shields[entity_id] and _G.active_shields[entity_id].active
    if has_shield then
        -- Clear damage flags without taking damage
        if _G.player_hit_by_projectile then _G.player_hit_by_projectile[entity_id] = nil end
        if _G.player_hit_by_enemy then _G.player_hit_by_enemy[entity_id] = nil end
        return
    end

    -- Check global flags set by enemies/projectiles
    if _G.player_hit_by_projectile and _G.player_hit_by_projectile[entity_id] then
        _G.player_hit_by_projectile[entity_id] = nil
        take_damage(entity_id)
        return
    end

    if _G.player_hit_by_enemy and _G.player_hit_by_enemy[entity_id] then
        _G.player_hit_by_enemy[entity_id] = nil
        take_damage(entity_id)
        return
    end

    -- Check collision component directly
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
        -- Additional safety check: ensure entity still exists
        local entity_exists = pcall(function()
            -- Try to access any component to verify entity exists
            get_collision(col.entityId)
            return true
        end)

        if not entity_exists then
            return -- Entity no longer exists, skip processing
        end

        local ok_layer, layer = pcall(function()
            return get_layer(col.entityId)
        end)

        if ok_layer and layer then
            if layer:has_layer(LAYERS.ENEMY_PROJECTILE) then
                take_damage(entity_id)
                -- Check if entity still exists before killing it
                local can_kill = pcall(function()
                    get_collision(col.entityId)
                    return true
                end)
                if can_kill then
                    kill(col.entityId)
                end
                return
            end
            if layer:has_layer(LAYERS.ENEMY) then
                take_damage(entity_id)
                return
            end
        end
    end
end

-- ============================================================================
-- SHOOTING AND MOVEMENT
-- ============================================================================

local cooldown_duration = 0.3
local charge_threshold = 0.5
local max_charge = 2.0

-- Charge bar dimensions
local BAR_WIDTH = 200
local BAR_HEIGHT = 15
local BAR_X = 400 - BAR_WIDTH / 2
local BAR_Y = 570
local BAR_BORDER = 2

-- Key codes
local up = 265      -- UP ARROW
local down = 264    -- DOWN ARROW
local left = 263    -- LEFT ARROW
local right = 262   -- RIGHT ARROW
local fire = 32     -- SPACE

-- Get key bindings (fallback to hardcoded if binding system not available)
local function get_keys()
    -- Try to get from binding system first, fallback to hardcoded
    local keys = {}

    if get_key_binding then
        keys.up = get_key_binding("up") or up
        keys.down = get_key_binding("down") or down
        keys.left = get_key_binding("left") or left
        keys.right = get_key_binding("right") or right
        keys.fire = get_key_binding("fire") or fire
    else
        -- Fallback to hardcoded values
        keys.up = up
        keys.down = down
        keys.left = left
        keys.right = right
        keys.fire = fire
    end

    return keys
end

-- Sprite info for projectiles
local NORMAL_SPRITE = "engine/assets/sprites/tir-player-normal.gif"
local NORMAL_WIDTH = 16
local NORMAL_HEIGHT = 4

local BOOST_SPRITE = "engine/assets/sprites/tir-player-boost.gif"
local BOOST_FRAME_WIDTH = 33
local BOOST_FRAME_HEIGHT = 36

local function init_charge_bar(entity_id)
    local state = get_entity_state(entity_id)
    if state.charge_bar_initialized then return end
    if not state.is_local then return end

    spawn(
        '{'
        .. '"position": { "x": ' .. (BAR_X - BAR_BORDER) .. ', "y": ' .. (BAR_Y - BAR_BORDER) .. ' },'
        .. '"proposed_position": { "x": ' .. (BAR_X - BAR_BORDER) .. ', "y": ' .. (BAR_Y - BAR_BORDER) .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. (BAR_WIDTH + BAR_BORDER * 2) .. ', "height": ' .. (BAR_HEIGHT + BAR_BORDER * 2) .. ', "r": 40, "g": 40, "b": 40 }'
        .. '}'
    )

    spawn(
        '{'
        .. '"position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. BAR_WIDTH .. ', "height": ' .. BAR_HEIGHT .. ', "r": 20, "g": 20, "b": 30 }'
        .. '}'
    )

    state.charge_bar_initialized = true
end

local function spawn_charge_fill(charge_level)
    if charge_level <= 0 then return end

    local fill_width = math.max(1, charge_level * BAR_WIDTH)
    local r = math.floor(50 * (1 - charge_level))
    local g = math.floor(150 + (105 * charge_level))
    local b = 255

    spawn(
        '{'
        .. '"position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. fill_width .. ', "height": ' .. BAR_HEIGHT .. ', "r": ' .. r .. ', "g": ' .. g .. ', "b": ' .. b .. ' },'
        .. '"life_time": { "time": 0.05 }'
        .. '}'
    )
end

local function clear_charge_bar()
    spawn(
        '{'
        .. '"position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. BAR_WIDTH .. ', "height": ' .. BAR_HEIGHT .. ', "r": 20, "g": 20, "b": 30 },'
        .. '"life_time": { "time": 0.1 }'
        .. '}'
    )
end

local function spawn_normal_bullet(pos, drawable)
    local bulletX = pos.x
    local bulletY = pos.y
    if drawable then
        bulletX = pos.x + drawable.width
        bulletY = pos.y + drawable.height / 2 - 4
    else
        bulletX = pos.x + 66
        bulletY = pos.y + 17 - 4
    end

    spawn(
        '{'
        .. '"position": { "x": ' .. bulletX .. ', "y": ' .. bulletY .. ' },'
        .. '"proposed_position": { "x": ' .. bulletX .. ', "y": ' .. bulletY .. ' },'
        .. '"velocity": { "x": 500.0, "y": 0.0 },'
        .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": 2.0, "scaleY": 2.0 },'
        .. '"sprite": { "path": "' .. NORMAL_SPRITE .. '", "srcX": 0, "srcY": 0, "srcWidth": ' .. NORMAL_WIDTH .. ', "srcHeight": ' .. NORMAL_HEIGHT .. ' },'
        .. '"collision": {},'
        .. '"rectangular_hitbox": { "width": ' .. (NORMAL_WIDTH * 2) .. ', "height": ' .. (NORMAL_HEIGHT * 2) .. ' },'
        .. '"layer": { "ids": [' .. LAYERS.PROJECTILE .. '] },'
        .. '"mask": { "ids": [' .. LAYERS.ENEMY .. ', ' .. LAYERS.WALL .. '] },'
        .. '"script": { "file": "bullet.lua"}'
        .. '}'
    )
end

local function spawn_laser_beam(pos, drawable, charge_level)
    local bulletX = pos.x
    local bulletY = pos.y

    local scale = 2.0 + (charge_level * 1.5)
    local scaledHeight = 36 * scale

    if drawable then
        bulletX = pos.x + drawable.width
        bulletY = pos.y + drawable.height / 2 - scaledHeight / 2
    else
        bulletX = pos.x + 66
        bulletY = pos.y + 17 - scaledHeight / 2
    end

    spawn(
        '{'
        .. '"position": { "x": ' .. bulletX .. ', "y": ' .. bulletY .. ' },'
        .. '"proposed_position": { "x": ' .. bulletX .. ', "y": ' .. bulletY .. ' },'
        .. '"velocity": { "x": 700.0, "y": 0.0 },'
        .. '"transform2d": { "x": 0.0, "y": 0.0, "rotation": 0.0, "scaleX": ' .. scale .. ', "scaleY": ' .. scale .. ' },'
        .. '"sprite": { "path": "' .. BOOST_SPRITE .. '", "srcX": 0, "srcY": 0, "srcWidth": ' .. BOOST_FRAME_WIDTH .. ', "srcHeight": ' .. BOOST_FRAME_HEIGHT .. ' },'
        .. '"collision": {},'
        .. '"rectangular_hitbox": { "width": ' .. (BOOST_FRAME_WIDTH * scale) .. ', "height": ' .. (BOOST_FRAME_HEIGHT * scale) .. ' },'
        .. '"layer": { "ids": [' .. LAYERS.PROJECTILE .. '] },'
        .. '"mask": { "ids": [' .. LAYERS.ENEMY .. ', ' .. LAYERS.WALL .. '] },'
        .. '"damage": { "value": ' .. math.floor(5 + (charge_level * 15)) .. ' },'
        .. '"script": { "file": "laser_beam.lua"}'
        .. '}'
    )
end

function input_manager(input, entity_id, delta)
    local state = get_entity_state(entity_id)

    -- Detect LOCAL player: only the player receiving non-zero inputs on THIS client
    if input ~= 0 then
        if not state.is_local then
            state.is_local = true
            _G.local_player_entity_id = entity_id

            -- Spawn hearts only for local player
            spawn_hearts(entity_id)
        end
    end

    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x
        return v
    end)
    if not success_vel then return end

    local success_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x
        return p
    end)
    if not success_pos then return end

    state.cached_pos = pos

    local drawable = nil
    local success_draw, draw_result = pcall(function()
        local d = get_drawable(entity_id)
        local _ = d.width
        return d
    end)
    if success_draw then
        drawable = draw_result
        state.cached_drawable = drawable
    end

    -- Get current key bindings (may have been rebound in pause menu)
    local keys = get_keys()

    if input == keys.fire then
        state.space_pressed_this_frame = true
    end

    if input == keys.up then
        state.input_state.up = true
    elseif input == keys.down then
        state.input_state.down = true
    elseif input == keys.left then
        state.input_state.left = true
    elseif input == keys.right then
        state.input_state.right = true
    end
end

function on_update(entity_id, delta)
    local state = get_entity_state(entity_id)

    if state.is_dead then
        return
    end

    -- Only process damage for local player
    if state.is_local then
        update_invincibility(entity_id, delta)
        check_damage_collision(entity_id)
        if state.is_dead then return end
        init_charge_bar(entity_id)
    end

    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x
        return v
    end)

    if success_vel then
        local moveY = 0

        local speed_left = -200    -- Move left (was -200, trying positive)
        local speed_right = 200  -- Move right (was 200, trying negative)
        local speed_vertical = 200

        if state.input_state.up then moveY = moveY - 1 end
        if state.input_state.down then moveY = moveY + 1 end

        local horizontal_movement = 0
        if state.input_state.left then
            horizontal_movement = speed_left
        elseif state.input_state.right then
            horizontal_movement = speed_right
        end

        if horizontal_movement ~= 0 and moveY ~= 0 then
            local diagonal_factor = 0.7071
            horizontal_movement = horizontal_movement * diagonal_factor
            moveY = moveY * diagonal_factor
        end

        local speed_mult = 1.0
        if _G.active_powerups and _G.active_powerups[entity_id] and _G.active_powerups[entity_id].active then
            speed_mult = _G.active_powerups[entity_id].speed_multiplier or 1.0
        end

        vel.x = horizontal_movement * speed_mult
        vel.y = moveY * speed_vertical * speed_mult
    end

    -- Reset input state
    state.input_state.up = false
    state.input_state.down = false
    state.input_state.left = false
    state.input_state.right = false

    local fire_rate_mult = 1.0
    local charge_mult = 1.0
    if _G.active_powerups and _G.active_powerups[entity_id] and _G.active_powerups[entity_id].active then
        fire_rate_mult = _G.active_powerups[entity_id].fire_rate_multiplier or 1.0
        charge_mult = _G.active_powerups[entity_id].charge_multiplier or 1.0
    end

    state.shoot_cooldown = math.max(0, state.shoot_cooldown - delta)

    -- Handle shooting logic
    if state.space_pressed_this_frame then
        state.charge_time = state.charge_time + (delta * charge_mult)
        state.space_was_pressed = true
    else
        if state.space_was_pressed then
            if state.cached_pos then
                if state.charge_time >= charge_threshold then
                    local charge_level = math.min(state.charge_time / max_charge, 1.0)
                    spawn_laser_beam(state.cached_pos, state.cached_drawable, charge_level)
                    if state.is_local then
                        clear_charge_bar()
                    end
                else
                    if state.shoot_cooldown <= 0 then
                        spawn_normal_bullet(state.cached_pos, state.cached_drawable)
                        state.shoot_cooldown = cooldown_duration * fire_rate_mult
                    end
                end
            end
            state.charge_time = 0
            state.space_was_pressed = false
        end
    end

    -- Update charge bar visual (only for local player)
    if state.is_local and state.space_was_pressed and state.charge_time >= charge_threshold then
        local charge_level = math.min((state.charge_time - charge_threshold) / (max_charge - charge_threshold), 1.0)
        spawn_charge_fill(charge_level)
    end

    state.space_pressed_this_frame = false

    -- Sprite animation based on velocity
    local success_vel2, vel2 = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.y
        return v
    end)
    if not success_vel2 then return end

    local success_sprite, sprite = pcall(function()
        local s = get_sprite(entity_id)
        local _ = s.srcX
        return s
    end)
    if not success_sprite then return end

    local COL_DOWN = 0
    local COL_NEUTRAL = 66
    local COL_UP = 99

    pcall(function()
        local vel_y = vel2.y
        if vel_y < -10 then
            sprite.srcX = COL_UP
        elseif vel_y > 10 then
            sprite.srcX = COL_DOWN
        else
            sprite.srcX = COL_NEUTRAL
        end
    end)
end

