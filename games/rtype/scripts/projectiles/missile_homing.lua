-- Homing Missile Script
-- Tracks and follows the nearest enemy

local TURN_SPEED = 180.0  -- Degrees per second
local ACCELERATION = 100.0
local MAX_SPEED = 400.0

-- Helper: Find nearest enemy (simplified - assumes player at x < 400)
local function find_nearest_enemy_position()
    -- In a full implementation, we would query all enemy entities
    -- For now, we'll assume enemies are generally to the right
    -- This is a placeholder that makes missiles fly forward-right
    return { x = 800, y = 300 }
end

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)

    -- Find target
    local target = find_nearest_enemy_position()

    -- Calculate direction to target
    local dx = target.x - pos.x
    local dy = target.y - pos.y
    local distance = math.sqrt(dx * dx + dy * dy)

    if distance > 0 then
        -- Normalize direction
        dx = dx / distance
        dy = dy / distance

        -- Current velocity magnitude
        local current_speed = math.sqrt(vel.x * vel.x + vel.y * vel.y)

        -- Accelerate toward max speed
        current_speed = math.min(current_speed + ACCELERATION * delta, MAX_SPEED)

        -- Apply velocity in target direction (simplified homing)
        vel.x = dx * current_speed
        vel.y = dy * current_speed
    end

    -- Check screen boundaries
    if pos.x > 850 or pos.x < -50 or pos.y < -50 or pos.y > 650 then
        -- Off screen - will be destroyed by life_time
    end

    -- Check collision
    local collision = get_collision(entity_id)
    if collision then
        local collision_entity_id = collision.entityId
        if collision_entity_id and collision_entity_id > 0 then
            -- Hit target
        end
    end
end
