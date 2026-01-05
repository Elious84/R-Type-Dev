-- Enemy Bullet Script
-- Enemy projectile that travels toward player

function on_update(entity_id, delta)
    -- Get position to check screen boundaries
    local pos = get_position(entity_id)

    -- Destroy if off-screen (left side or out of bounds)
    if pos.x < -50 or pos.x > 850 or pos.y < -50 or pos.y > 650 then
        -- Entity will be destroyed by life_time component
    end

    -- Check for collision with player
    local collision = get_collision(entity_id)
    if collision then
        local collision_entity_id = collision.entityId
        if collision_entity_id and collision_entity_id > 0 then
            -- Collision occurred with player - bullet should be destroyed
        end
    end
end
