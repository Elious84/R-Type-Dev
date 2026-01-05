-- R-Type Player Script
-- Handles player movement, shooting, weapon management, and power-up collection

-- Player state (persists across function calls)
local player_state = {
    weapon_type = "normal",        -- "normal", "laser", "missile", "spread"
    weapon_level = 1,               -- 1-5 power levels
    fire_rate = 0.15,               -- Time between shots (seconds)
    last_fire_time = 0,             -- Last time weapon fired
    lives = 3,                      -- Remaining lives
    invulnerable = false,           -- Invulnerability state
    invuln_timer = 0,               -- Invulnerability timer
    speed = 250.0,                  -- Movement speed
    score = 0,                      -- Player score
    respawn_timer = 0,              -- Time until respawn
    is_dead = false                 -- Death state
}

-- Input key codes
local KEYS = {
    UP = 265,
    DOWN = 264,
    LEFT = 262,
    RIGHT = 263,
    FIRE = 32,          -- Space bar
    WEAPON_SWITCH = 87  -- W key
}

-- Game constants
local SCREEN_WIDTH = 800
local SCREEN_HEIGHT = 600
local RESPAWN_TIME = 2.0
local INVULN_TIME = 3.0

-- Weapon configurations
local WEAPON_CONFIGS = {
    normal = {
        fire_rate = 0.15,
        bullet_speed = 400.0,
        bullet_width = 15.0,
        bullet_height = 5.0,
        damage_multiplier = 1.0
    },
    laser = {
        fire_rate = 0.08,
        bullet_speed = 500.0,
        bullet_width = 25.0,
        bullet_height = 3.0,
        damage_multiplier = 1.5
    },
    missile = {
        fire_rate = 0.3,
        bullet_speed = 300.0,
        bullet_width = 10.0,
        bullet_height = 10.0,
        damage_multiplier = 2.0
    },
    spread = {
        fire_rate = 0.2,
        bullet_speed = 350.0,
        bullet_width = 12.0,
        bullet_height = 4.0,
        damage_multiplier = 0.8
    }
}

-- Helper: Check if collision occurred with specific entity
local function check_collision_with_enemy(entity_id)
    local collision = get_collision(entity_id)
    if collision then
        local collision_entity_id = collision.entityId
        if collision_entity_id and collision_entity_id > 0 then
            return true, collision_entity_id
        end
    end
    return false, nil
end

-- Helper: Spawn a bullet
local function spawn_bullet(pos, drawable, weapon_type, level, angle_offset)
    angle_offset = angle_offset or 0
    local config = WEAPON_CONFIGS[weapon_type]

    -- Calculate bullet spawn position (front of ship)
    local bullet_x = pos.x + drawable.width
    local bullet_y = pos.y + (drawable.height / 2) - (config.bullet_height / 2)

    -- Calculate velocity based on angle offset (for spread shot)
    local vel_x = config.bullet_speed
    local vel_y = 0
    if angle_offset ~= 0 then
        local angle_rad = math.rad(angle_offset)
        vel_x = math.cos(angle_rad) * config.bullet_speed
        vel_y = math.sin(angle_rad) * config.bullet_speed
    end

    -- Color based on weapon type
    local r, g, b = 255, 255, 255  -- Default white
    if weapon_type == "laser" then
        r, g, b = 0, 255, 255  -- Cyan
    elseif weapon_type == "missile" then
        r, g, b = 255, 100, 0  -- Orange
    elseif weapon_type == "spread" then
        r, g, b = 255, 255, 0  -- Yellow
    end

    -- Spawn the bullet entity
    spawn(
        '{'
        .. '"position": { "x": ' .. bullet_x .. ', "y": ' .. bullet_y .. ' },'
        .. '"proposed_position": { "x": ' .. bullet_x .. ', "y": ' .. bullet_y .. ' },'
        .. '"velocity": { "x": ' .. vel_x .. ', "y": ' .. vel_y .. ' },'
        .. '"drawable": { "width": ' .. config.bullet_width .. ', "height": ' .. config.bullet_height .. ', "r": ' .. r .. ', "g": ' .. g .. ', "b": ' .. b .. ' },'
        .. '"layer": { "ids": [1] },'
        .. '"mask": { "ids": [2] },'
        .. '"rectangular_hitbox": { "width": ' .. config.bullet_width .. ', "height": ' .. config.bullet_height .. ' },'
        .. '"life_time": { "time": 3.0 },'
        .. '"script": { "file": "projectiles/bullet_player.lua" }'
        .. '}'
    )
end

-- Helper: Fire weapon
local function fire_weapon(entity_id, current_time)
    local weapon_type = player_state.weapon_type
    local config = WEAPON_CONFIGS[weapon_type]

    -- Check fire rate
    if current_time - player_state.last_fire_time < config.fire_rate then
        return
    end

    player_state.last_fire_time = current_time

    local pos = get_position(entity_id)
    local drawable = get_drawable(entity_id)

    if weapon_type == "spread" then
        -- Fire 3 bullets in spread pattern
        spawn_bullet(pos, drawable, weapon_type, player_state.weapon_level, -15)
        spawn_bullet(pos, drawable, weapon_type, player_state.weapon_level, 0)
        spawn_bullet(pos, drawable, weapon_type, player_state.weapon_level, 15)
    else
        -- Fire single bullet
        spawn_bullet(pos, drawable, weapon_type, player_state.weapon_level, 0)
    end
end

-- Helper: Handle death and respawn
local function handle_death(entity_id, delta)
    if not player_state.is_dead then
        player_state.lives = player_state.lives - 1
        player_state.is_dead = true
        player_state.respawn_timer = RESPAWN_TIME

        -- Move player off-screen
        local pos = get_position(entity_id)
        pos.x = -1000
        pos.y = -1000

        -- Stop movement
        local vel = get_velocity(entity_id)
        vel.x = 0
        vel.y = 0
    end

    player_state.respawn_timer = player_state.respawn_timer - delta

    if player_state.respawn_timer <= 0 then
        if player_state.lives > 0 then
            -- Respawn player
            local pos = get_position(entity_id)
            pos.x = 100
            pos.y = 300

            player_state.is_dead = false
            player_state.invulnerable = true
            player_state.invuln_timer = INVULN_TIME

            -- Reset health
            -- Note: Health component not accessible via Lua in current engine
            -- In a full implementation, we would reset health here
        else
            -- Game over - player stays off-screen
            -- In full implementation, trigger game over screen
        end
    end
end

-- Helper: Handle invulnerability frames
local function update_invulnerability(delta)
    if player_state.invulnerable then
        player_state.invuln_timer = player_state.invuln_timer - delta
        if player_state.invuln_timer <= 0 then
            player_state.invulnerable = false
        end
    end
end

-- Main update function
function on_update(entity_id, delta)
    local time = get_elapsed_time(entity_id)
    local current_time = time.now

    -- Update invulnerability
    update_invulnerability(delta)

    -- Handle death/respawn
    if player_state.is_dead then
        handle_death(entity_id, delta)
        return
    end

    -- Check for collision with enemies (if not invulnerable)
    if not player_state.invulnerable then
        local hit, collision_id = check_collision_with_enemy(entity_id)
        if hit then
            -- Take damage and trigger death
            handle_death(entity_id, delta)
            return
        end
    end

    -- Clamp position to screen boundaries
    local pos = get_position(entity_id)
    local drawable = get_drawable(entity_id)

    if pos.x < 0 then
        pos.x = 0
    elseif pos.x > SCREEN_WIDTH - drawable.width then
        pos.x = SCREEN_WIDTH - drawable.width
    end

    if pos.y < 0 then
        pos.y = 0
    elseif pos.y > SCREEN_HEIGHT - drawable.height then
        pos.y = SCREEN_HEIGHT - drawable.height
    end

    -- Visual feedback for invulnerability (blink effect)
    if player_state.invulnerable then
        local blink_interval = 0.1
        local blink_state = math.floor(current_time / blink_interval) % 2
        local draw = get_drawable(entity_id)
        if blink_state == 0 then
            draw.r = 255
            draw.g = 255
            draw.b = 255
        else
            draw.r = 0
            draw.g = 200
            draw.b = 255
        end
    end
end

-- Input handler
function input_manager(input, entity_id, delta)
    -- Skip input if dead
    if player_state.is_dead then
        return
    end

    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)
    local current_time = time.now

    -- Reset velocity
    vel.x = 0
    vel.y = 0

    -- Movement
    if input == KEYS.UP then
        vel.y = -player_state.speed
    end
    if input == KEYS.DOWN then
        vel.y = player_state.speed
    end
    if input == KEYS.LEFT then
        vel.x = -player_state.speed
    end
    if input == KEYS.RIGHT then
        vel.x = player_state.speed
    end

    -- Shooting
    if input == KEYS.FIRE then
        fire_weapon(entity_id, current_time)
    end

    -- Weapon switching
    if input == KEYS.WEAPON_SWITCH then
        -- Cycle through weapons
        if player_state.weapon_type == "normal" then
            player_state.weapon_type = "laser"
        elseif player_state.weapon_type == "laser" then
            player_state.weapon_type = "missile"
        elseif player_state.weapon_type == "missile" then
            player_state.weapon_type = "spread"
        else
            player_state.weapon_type = "normal"
        end
    end
end
