-- Power-up Script
-- Floats across screen with bobbing motion, collected by player on collision

local FLOAT_SPEED = 50.0
local BOB_AMPLITUDE = 30.0
local BOB_FREQUENCY = 3.0

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)

    -- Float left
    vel.x = -FLOAT_SPEED

    -- Bobbing vertical movement
    vel.y = math.sin(time.now * BOB_FREQUENCY) * BOB_AMPLITUDE

    -- Check for collision with player (layer 1)
    local collision = get_collision(entity_id)
    if collision then
        local collision_entity_id = collision.entityId
        if collision_entity_id and collision_entity_id > 0 then
            -- Power-up collected by player
            -- In full implementation, we would:
            -- 1. Apply power-up effect to player
            -- 2. Destroy this power-up entity
            -- 3. Play collection sound

            -- For now, the power-up will be destroyed by collision system
        end
    end

    -- Destroy if off-screen
    if pos.x < -50 then
        -- Will be cleaned up by life_time component
    end
end
