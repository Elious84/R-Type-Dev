-- Enemy Patroller Script
-- Moves in a sine wave pattern from right to left

local SPEED = 100.0
local AMPLITUDE = 80.0
local FREQUENCY = 2.0

function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)

    -- Move left at constant speed
    vel.x = -SPEED

    -- Sine wave vertical movement
    vel.y = math.cos(time.now * FREQUENCY) * AMPLITUDE

    -- Destroy if off-screen (left side)
    if pos.x < -50 then
        kill(entity_id)
        return  -- Exit early to avoid further processing
    end

    -- Check for collision with player bullet
    local collision = get_collision(entity_id)
    if collision then
        local collision_entity_id = collision.entityId
        if collision_entity_id and collision_entity_id > 0 then
            -- Hit by player bullet - damage handled by engine health system
            -- Enemy will be destroyed when health reaches 0
        end
    end
end
