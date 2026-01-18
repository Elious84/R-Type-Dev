local MAX_BOUNCE_ANGLE = math.pi / 4 -- 45 degrees.
local SPEED_INCREMENT = 1.05 -- 5% acceleration for each contact.
local DEFAULT_BALL_VELOCITY = 100.0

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
    local drawable = get_drawable(ball)

    -- Center ball.
    pos.x = 800 / 2 - drawable.width / 2
    pos.y = 600 / 2 - drawable.height / 2
end

function handle_bounce(ball, player)
    local vel = get_velocity(ball)
    local ball_pos = get_position(ball)
    local ball_drawable = get_drawable(ball)
    local player_pos = get_position(player)
    local player_size = get_drawable(player)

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
    local current_speed = math.sqrt(vel.x ^ 2 + vel.y ^ 2)
    local new_speed = current_speed * SPEED_INCREMENT

    -- Compute x direction.
    local direction_x = (vel.x > 0) and -1 or 1

    -- Apply velocity.
    vel.x = new_speed * math.cos(bounce_angle) * direction_x
    vel.y = new_speed * -math.sin(bounce_angle)
end

function handle_goal(wall_name, player1_id, player2_id)
    local score_int = ScoreIntEvent.new()

    score_int.score = 1
    if wall_name == "Left wall" then
        -- Ball hit left wall, Player 2 scores
        score_int.entity_id = player2_id
        print("Player 2 scored !")
    else
        -- Ball hit right wall, Player 1 scores
        score_int.entity_id = player1_id
        print("Player 1 scored !")
    end

    publish_event(score_int)
end

function handle_collision(ball, wall, player, player1_id, player2_id)
    -- A collision occured but not with the ball.
    if not ball then
        return
    end

    print("Ball collision detected!")

    -- The ball collided a wall.
    if wall then
        local wall_name = get_name(wall).name
        print("Ball hit wall:", wall_name)

        -- The ball collided with the left or right wall: it's a goal.
        if wall_name == "Left wall" or wall_name == "Right wall" then
            handle_goal(wall_name, player1_id, player2_id)
            reset_ball_position(ball)
            return
        end

        local vel = get_velocity(ball)
        print("Bouncing off wall, old vel.y:", vel.y)
        vel.y = -vel.y
        print("New vel.y:", vel.y)
        return
    end

    -- The ball collided a player.
    if player then
        print("Ball hit player!")
        handle_bounce(ball, player)
        return
    end
end

-- Cache player entity IDs
local player1_id = nil
local player2_id = nil

function find_players()
    -- This function will be called to find and cache player IDs
    -- We'll iterate through entities to find players
    for i = 0, 100 do  -- Assuming max 100 entities
        local name_comp = get_name(i)
        if name_comp and name_comp.name then
            if name_comp.name == "Player 1" then
                player1_id = i
            elseif name_comp.name == "Player 2" then
                player2_id = i
            end
        end
        if player1_id and player2_id then
            break
        end
    end
end

function on_update(entity_id, delta)
    -- Find players if not cached
    if not player1_id or not player2_id then
        find_players()
    end

    local events = read_events(EventType.Collision)

    if #events > 0 then
        print("Ball script received", #events, "collision events")
    end

    for _, e in ipairs(events) do
        local entity_1 = e.senderId
        local entity_2 = e.colliderId

        print("Collision event: entity", entity_1, "and entity", entity_2)

        local ball = get_ball(entity_1) or get_ball(entity_2)
        local wall = get_wall(entity_1) or get_wall(entity_2)
        local player = get_player(entity_1) or get_player(entity_2)

        handle_collision(ball, wall, player, player1_id, player2_id)
    end
end
