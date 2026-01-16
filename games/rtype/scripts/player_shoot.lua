-- Player Shooting Script
-- Features:
--   - Normal shot on quick space press (with cooldown)
--   - Charged laser beam when holding space (charge on hold, fire on release)
--   - GUI charge bar at bottom of screen

-- Load layer configuration
dofile("games/rtype/scripts/layers_config.lua")

-- Shooting state variables (persistent across function calls)
local shoot_cooldown = 0
local cooldown_duration = 0.3  -- 300ms between normal shots (base value)

local charge_time = 0
local charge_threshold = 0.5   -- Hold for 0.5s to count as charging
local max_charge = 2.0         -- Maximum charge time for full power

local space_pressed_this_frame = false
local space_was_pressed = false

-- Store position and drawable for use in on_update
local cached_pos = nil
local cached_drawable = nil

-- Charge bar state
local charge_bar_initialized = false

-- Input state for movement (persistent across function calls)
-- Since input_manager is called once per input, we accumulate them
local input_state = {up = false, down = false, left = false, right = false}
local inputs_processed_this_frame = false

-- Background scroll speed (map moves left at this speed)
local SCROLL_SPEED = -156.25

-- Charge bar dimensions and position (screen is 800x600)
local BAR_WIDTH = 200
local BAR_HEIGHT = 15
local BAR_X = 400 - BAR_WIDTH / 2  -- Centered horizontally (800 width)
local BAR_Y = 570                   -- Near bottom of screen (600 height)
local BAR_BORDER = 2

-- Key codes
local up = 265
local down = 264
local left = 262
local right = 263
local fire = 32

-- Helper function to spawn the charge bar background (only once)
local function init_charge_bar()
    if charge_bar_initialized then return end

    -- Spawn background bar (dark gray border)
    spawn(
        '{'
        .. '"position": { "x": ' .. (BAR_X - BAR_BORDER) .. ', "y": ' .. (BAR_Y - BAR_BORDER) .. ' },'
        .. '"proposed_position": { "x": ' .. (BAR_X - BAR_BORDER) .. ', "y": ' .. (BAR_Y - BAR_BORDER) .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. (BAR_WIDTH + BAR_BORDER * 2) .. ', "height": ' .. (BAR_HEIGHT + BAR_BORDER * 2) .. ', "r": 40, "g": 40, "b": 40 }'
        .. '}'
    )

    -- Spawn inner background (empty bar - dark)
    spawn(
        '{'
        .. '"position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. BAR_WIDTH .. ', "height": ' .. BAR_HEIGHT .. ', "r": 20, "g": 20, "b": 30 }'
        .. '}'
    )

    charge_bar_initialized = true
end

-- Helper function to spawn charge bar fill indicator
local function spawn_charge_fill(charge_level)
    if charge_level <= 0 then return end

    local fill_width = math.max(1, charge_level * BAR_WIDTH)

    -- Color gradient from cyan to bright blue based on charge
    local r = math.floor(50 * (1 - charge_level))
    local g = math.floor(150 + (105 * charge_level))
    local b = 255

    spawn(
        '{'
        .. '"position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. fill_width .. ', "height": ' .. BAR_HEIGHT .. ', "r": ' .. r .. ', "g": ' .. g .. ', "b": ' .. b .. ' },'
        .. '"script": { "file": "charge_bar_fill.lua" }'
        .. '}'
    )
end

-- Helper function to clear the charge bar (spawn dark cover)
local function clear_charge_bar()
    spawn(
        '{'
        .. '"position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"proposed_position": { "x": ' .. BAR_X .. ', "y": ' .. BAR_Y .. ' },'
        .. '"velocity": { "x": 0.0, "y": 0.0 },'
        .. '"drawable": { "width": ' .. BAR_WIDTH .. ', "height": ' .. BAR_HEIGHT .. ', "r": 20, "g": 20, "b": 30 },'
        .. '"script": { "file": "charge_bar_fill.lua" }'
        .. '}'
    )
end

-- Sprite info for projectiles
-- Normal shot: tir-player-normal.gif (16x4 pixels, single sprite)
-- Boost shot: tir-player-boost.gif (134x36 total, 4 frames of 33x36 each)
local NORMAL_SPRITE = "engine/assets/sprites/tir-player-normal.gif"
local NORMAL_WIDTH = 16
local NORMAL_HEIGHT = 4

local BOOST_SPRITE = "engine/assets/sprites/tir-player-boost.gif"
local BOOST_FRAME_WIDTH = 33
local BOOST_FRAME_HEIGHT = 36
local BOOST_FRAME_COUNT = 4

-- Helper function to spawn normal bullet (simple sprite, no animation)
-- Sprite: 16x4 at 2x scale = 32x8 pixels
local function spawn_normal_bullet(pos, drawable)
    local bulletX = pos.x
    local bulletY = pos.y
    if drawable then
        bulletX = pos.x + drawable.width
        bulletY = pos.y + drawable.height / 2 - 4  -- Center vertically (sprite height 4 at scale 2 = 8, half = 4)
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

-- Helper function to spawn charged boost shot (4 frame animation)
-- Sprite: 33x36 at variable scale (2.0 to 3.5)
local function spawn_laser_beam(pos, drawable, charge_level)
    local bulletX = pos.x
    local bulletY = pos.y

    -- Scale based on charge level
    local scale = 2.0 + (charge_level * 1.5)  -- 2.0 to 3.5 scale
    local scaledHeight = 36 * scale

    if drawable then
        bulletX = pos.x + drawable.width
        bulletY = pos.y + drawable.height / 2 - scaledHeight / 2  -- Center vertically based on scaled height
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
    -- Safely get components and test property access
    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x  -- Test property access
        return v
    end)
    if not success_vel then return end

    local success_pos, pos = pcall(function()
        local p = get_position(entity_id)
        local _ = p.x  -- Test property access
        return p
    end)
    if not success_pos then return end

    -- Cache position for on_update
    cached_pos = pos

    -- Try to get drawable (optional - some entities use sprites instead)
    local drawable = nil
    local success_draw, draw_result = pcall(function()
        local d = get_drawable(entity_id)
        local _ = d.width  -- Test property access
        return d
    end)
    if success_draw then
        drawable = draw_result
        cached_drawable = drawable
    end

    -- Handle fire input - mark as pressed, don't shoot directly
    if input == fire then
        space_pressed_this_frame = true
    end

    -- Update input state for movement (accumulate all inputs this frame)
    if input == up then
        input_state.up = true
    elseif input == down then
        input_state.down = true
    elseif input == left then
        input_state.left = true
    elseif input == right then
        input_state.right = true
    end

    -- Mark that we've started processing inputs this frame
    inputs_processed_this_frame = true
end

function on_update(entity_id, delta)
    -- Initialize charge bar on first update
    init_charge_bar()

    -- Always process movement (even with no input to maintain background scroll)
    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x
        return v
    end)

    if success_vel then
        -- Calculate movement direction from accumulated inputs
        local moveX = 0
        local moveY = 0

        -- Movement speeds compensating for background scroll (-156.25)
        -- Background scrolls left, so to stay still we need to match it
        -- Left arrow (moving left on screen) = going against scroll = needs more speed
        -- Right arrow (moving right on screen) = going with scroll = needs less speed
        local speed_left = 200    -- Left arrow - moving left on screen
        local speed_right = -200  -- Right arrow - moving right on screen  
        local speed_vertical = 200  -- Up/Down

        if input_state.up then moveY = moveY - 1 end
        if input_state.down then moveY = moveY + 1 end

        -- Calculate horizontal movement
        local horizontal_movement = 0
        if input_state.left then
            horizontal_movement = speed_left  -- Move left on screen
        elseif input_state.right then
            horizontal_movement = speed_right  -- Move right on screen
        end

        -- Normalize diagonal movement to maintain consistent speed
        if horizontal_movement ~= 0 and moveY ~= 0 then
            local diagonal_factor = 0.7071  -- 1/sqrt(2)
            horizontal_movement = horizontal_movement * diagonal_factor
            moveY = moveY * diagonal_factor
        end

        -- Check for active power-up and apply speed multiplier
        local speed_mult = 1.0
        if _G.active_powerups and _G.active_powerups[entity_id] and _G.active_powerups[entity_id].active then
            speed_mult = _G.active_powerups[entity_id].speed_multiplier or 1.0
        end

        -- Apply velocity:
        -- Player stays still on screen when no input (vel.x = 0)
        -- Movement is added directly without background compensation
        vel.x = horizontal_movement * speed_mult
        vel.y = moveY * speed_vertical * speed_mult
    end

    -- Reset input state for next frame
    input_state.up = false
    input_state.down = false
    input_state.left = false
    input_state.right = false
    inputs_processed_this_frame = false

    -- Check for active power-up and apply multipliers
    local fire_rate_mult = 1.0
    local charge_mult = 1.0
    if _G.active_powerups and _G.active_powerups[entity_id] and _G.active_powerups[entity_id].active then
        fire_rate_mult = _G.active_powerups[entity_id].fire_rate_multiplier or 1.0
        charge_mult = _G.active_powerups[entity_id].charge_multiplier or 1.0
    end

    -- Update cooldowns (with fire rate multiplier)
    shoot_cooldown = math.max(0, shoot_cooldown - delta)

    -- Check for bonus collision from player side
    local ok_col, col = pcall(function()
        local c = get_collision(entity_id)
        local _ = c.toi
        return c
    end)

    if ok_col and col and col.toi < 1.0 and col.entityId ~= 0 then
        -- Check if we collided with a bonus (layer 6)
        local ok_layer, layer = pcall(function()
            return get_layer(col.entityId)
        end)

        if ok_layer and layer and layer:has_layer(LAYERS.BONUS) then
            -- Don't kill the bonus here, let the bonus script handle it
            -- The bonus will detect the collision and apply its effect
        end
    end

    -- Handle shooting logic
    if space_pressed_this_frame then
        -- Space is being held - accumulate charge (faster with power-up)
        charge_time = charge_time + (delta * charge_mult)
        space_was_pressed = true
    else
        -- Space is not pressed this frame
        if space_was_pressed then
            -- Space was just released - fire based on charge
            if cached_pos then
                if charge_time >= charge_threshold then
                    -- Fire charged laser beam
                    local charge_level = math.min(charge_time / max_charge, 1.0)
                    spawn_laser_beam(cached_pos, cached_drawable, charge_level)
                    -- Clear the charge bar
                    clear_charge_bar()
                else
                    -- Quick tap - fire normal bullet (with cooldown affected by power-up)
                    if shoot_cooldown <= 0 then
                        spawn_normal_bullet(cached_pos, cached_drawable)
                        shoot_cooldown = cooldown_duration * fire_rate_mult
                    end
                end
            end
            -- Reset charge state
            charge_time = 0
            space_was_pressed = false
        end
    end

    -- Update charge bar visual - spawn fill indicator when charging
    if space_was_pressed and charge_time >= charge_threshold then
        local charge_level = math.min((charge_time - charge_threshold) / (max_charge - charge_threshold), 1.0)
        spawn_charge_fill(charge_level)
    end

    -- Reset for next frame
    space_pressed_this_frame = false

    -- Safely get velocity component for sprite animation
    local success_vel, vel = pcall(function()
        local v = get_velocity(entity_id)
        local _ = v.x  -- Test property access
        local _ = v.y  -- Test property access
        return v
    end)
    if not success_vel then
        return
    end

    -- Safely try to get sprite component and test property access
    local success_sprite, sprite = pcall(function()
        local s = get_sprite(entity_id)
        local _ = s.srcX  -- Test property access
        return s
    end)
    if not success_sprite then
        return  -- Entity doesn't have a sprite component
    end

    -- Sprite animation columns (5 columns total, 33 pixels each)
    -- Columns 0-1: Animation vers le bas (use column 0)
    -- Column 2: Position neutre (milieu)
    -- Columns 3-4: Animation vers le haut (use column 3)
    local COL_DOWN = 0      -- Column 0: down animation (first of columns 1-2)
    local COL_NEUTRAL = 66  -- Column 2: neutral position (2 * 33)
    local COL_UP = 99       -- Column 3: up animation (first of columns 4-5, 3 * 33)

    -- Update sprite based on vertical velocity (protect property access)
    local success_update = pcall(function()
        local vel_y = vel.y  -- Access property inside pcall
        if vel_y < -10 then
            sprite.srcX = COL_UP
        elseif vel_y > 10 then
            sprite.srcX = COL_DOWN
        else
            sprite.srcX = COL_NEUTRAL
        end
    end)
end
