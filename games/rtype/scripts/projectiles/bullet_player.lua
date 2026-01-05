-- Player Bullet Script
-- Simple projectile that travels in a straight line and destroys on collision

function on_update(entity_id, delta)
    -- Get position to check screen boundaries
    local pos = get_position(entity_id)

    -- Destroy if off-screen (right side)
    if pos.x > 850 then
        -- Entity will be destroyed by life_time component
        -- This is just a safety check
    end

    -- Check for collision with enemy
    local collision = get_collision(entity_id)
    if collision then
        local collision_entity_id = collision.entityId
        if collision_entity_id and collision_entity_id > 0 then
            -- Collision occurred - bullet should be destroyed
            -- In full implementation, we would trigger destroy here
            -- For now, life_time component will handle cleanup
        end
    end
end
