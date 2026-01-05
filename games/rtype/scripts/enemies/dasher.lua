-- Enemy Dasher Script
-- Moves slowly, then dashes toward player position

local NORMAL_SPEED = 80.0
local DASH_SPEED = 400.0
local DASH_DELAY = 1.5  -- Time before dashing
local PLAYER_ASSUMED_Y = 300.0  -- Assumed player Y position

local state = {
    has_dashed = false,
    dash_triggered = false
}

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)
    local current_time = time.now

    if not state.dash_triggered and current_time >= DASH_DELAY then
        -- Trigger dash toward player
        state.dash_triggered = true

        -- Calculate direction to assumed player position
        local target_x = 100.0
        local target_y = PLAYER_ASSUMED_Y

        local dx = target_x - pos.x
        local dy = target_y - pos.y
        local distance = math.sqrt(dx * dx + dy * dy)

        if distance > 0 then
            -- Normalize and apply dash speed
            vel.x = (dx / distance) * DASH_SPEED
            vel.y = (dy / distance) * DASH_SPEED
        end
    elseif not state.dash_triggered then
        -- Before dash - move slowly
        vel.x = -NORMAL_SPEED
        vel.y = 0
    end

    -- Destroy if off-screen
    if pos.x < -50 or pos.y < -50 or pos.y > 650 then
        kill(entity_id)
        return  -- Exit early to avoid further processing
    end

    -- Check collision
    local collision = get_collision(entity_id)
    if collision then
        -- Collision occurred (with bullet or player)
    end
end
