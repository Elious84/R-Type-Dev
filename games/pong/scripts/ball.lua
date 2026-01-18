local MAX_BOUNCE_ANGLE = math.pi / 4 -- 45 degrees.
local SPEED_INCREMENT = 1.05 -- 5% acceleration for each contact.
local DEFAULT_BALL_VELOCITY = 100.0
local SPEED = 200 -- Player speed.

function get_ball(entity_id)
    local name_comp = get_name(entity_id)
    if name_comp and name_comp.name == "Ball" then
        return entity_id
    end
    return nil
end

function get_wall(entity_id)
    local group_comp = get_group(entity_id)
    if group_comp and group_comp.group == "Wall" then
        return entity_id
    end
    return nil
end

function get_player(entity_id)
    local group_comp = get_group(entity_id)
    if group_comp and group_comp.group == "Player" then
        return entity_id
    end
    return nil
end

function reset_ball_position(ball)
    local vel = get_velocity(ball)
    -- Reset ball velocity.
    if vel.x < 0 then
        vel.x = -DEFAULT_BALL_VELOCITY
    else
        vel.x = DEFAULT_BALL_VELOCITY
    end
    vel.y = 0.0

    local pos = get_position(ball)
    -- Center ball.
    pos.x = 800 / 2 - 15 -- 15 = ball width / 2
    pos.y = 600 / 2 - 15 -- 15 = ball height / 2
end

function handle_bounce(ball, player)
    local vel = get_velocity(ball)
    local ball_pos = get_position(ball)
    local ball_drawable = get_drawable(ball)
    local player_pos = get_position(player)
    local player_size = get_drawable(player)

    -- Determine which side of the screen the player is on
    local player_is_left = player_pos.x < 400
    
    -- Only bounce if the ball is moving TOWARDS the player
    -- If ball is going left (vel.x < 0) and player is on the left, bounce
    -- If ball is going right (vel.x > 0) and player is on the right, bounce
    if player_is_left and vel.x > 0 then
        return -- Ball is moving away from left player, ignore
    end
    if not player_is_left and vel.x < 0 then
        return -- Ball is moving away from right player, ignore
    end

    -- Get centers.
    local ball_center_y = ball_pos.y + (ball_drawable.height / 2)
    local player_center_y = player_pos.y + (player_size.height / 2)

    -- Get normalized relative intersect.
    local relative_intersect_y = player_center_y - ball_center_y
    local normalized_intersect = relative_intersect_y / (player_size.height / 2)

    -- Clamping.
    if normalized_intersect > 1 then
        normalized_intersect = 1
    end
    if normalized_intersect < -1 then
        normalized_intersect = -1
    end

    -- Get bounce angle.
    local bounce_angle = normalized_intersect * MAX_BOUNCE_ANGLE

    -- Increment speed.
    local current_speed = math.sqrt(vel.x * vel.x + vel.y * vel.y)
    local new_speed = current_speed * SPEED_INCREMENT

    -- Compute x direction (reverse from current direction).
    local direction_x = 1
    if vel.x < 0 then
        direction_x = 1  -- Was going left, now go right
    else
        direction_x = -1 -- Was going right, now go left
    end

    -- Apply velocity.
    local new_vel_x = new_speed * math.cos(bounce_angle) * direction_x
    local new_vel_y = new_speed * (-math.sin(bounce_angle))
    
    vel.x = new_vel_x
    vel.y = new_vel_y
end

function handle_goal(wall_name)
    local score_int = ScoreIntEvent.new()
    score_int.score = 0
    score_int.entity_id = 0
    if wall_name == "Left wall" then
        score_int.entity_id = 2
        print("Player 2 scored !")
    else
        score_int.entity_id = 1
        print("Player 1 scored !")
    end
    publish_event(score_int)
end

function handle_wall_bounce(ball, wall)
    local wall_name = get_name(wall).name
    
    -- The ball collided with the left or right wall: it's a goal.
    if wall_name == "Left wall" or wall_name == "Right wall" then
        handle_goal(wall_name)
        reset_ball_position(ball)
        return
    end
    
    -- Up or Down wall: bounce vertically
    if wall_name == "Up wall" or wall_name == "Down wall" then
        local vel = get_velocity(ball)
        -- Only bounce if moving towards the wall
        if wall_name == "Up wall" and vel.y >= 0 then
            return -- Ball moving down, ignore collision with up wall
        end
        if wall_name == "Down wall" and vel.y <= 0 then
            return -- Ball moving up, ignore collision with down wall
        end
        vel.y = -vel.y
    end
end

function handle_collision(ball, wall, player)
    -- A collision occured but not with the ball.
    if not ball then
        return
    end

    -- The ball collided a wall.
    if wall then
        handle_wall_bounce(ball, wall)
        return
    end

    -- The ball collided a player.
    if player then
        handle_bounce(ball, player)
        return
    end
end

function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)
    local pos = get_position(entity_id)
    local up = 265
    local down = 264

    vel.x = 0
    vel.y = 0

    if input == up then
        vel.y = -SPEED
    end
    if input == down then
        vel.y = SPEED
    end
end

function on_update(entity_id, delta)
    local events = read_events(EventType.Collision)
    
    for _, e in ipairs(events) do
        local entity_1 = e.senderId
        local entity_2 = e.colliderId
        
        local ball = get_ball(entity_1) or get_ball(entity_2)
        local wall = get_wall(entity_1) or get_wall(entity_2)
        local player = get_player(entity_1) or get_player(entity_2)
        
        handle_collision(ball, wall, player)
    end

    local events = read_events(EventType.ScoreInt)
    
    for _, e in ipairs(events) do
        -- Check if this player is the one who scored (compare entity IDs directly)
        if e.entity_id == entity_id then
            local score = get_score_int(entity_id)
            local name = get_name(entity_id).name
            local current_score = score:get_score()
            local new_score = current_score + e.score
            
            score:set_score(new_score)
            print(name .. " scored! New score:", new_score)
        end
    end
end
