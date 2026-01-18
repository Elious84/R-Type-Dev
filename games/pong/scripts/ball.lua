local MAX_BOUNCE_ANGLE = math.pi / 4 -- 45 degrees.
local SPEED_INCREMENT = 1.05 -- 5% acceleration for each contact.
local DEFAULT_BALL_VELOCITY = 100.0

function get_ball(entity_id)
    if get_name(entity_id).name == "Ball" then
        return entity_id
    end
end

function get_wall(entity_id)
    if get_group(entity_id).group == "Wall" then
        return entity_id
    end
end

function get_player(entity_id)
    if get_group(entity_id).group == "Player" then
        return entity_id
    end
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

function handle_collision(ball, wall, player)
    -- A collision occured but not with the ball.
    if not ball then
        return
    end

    -- The ball collided a wall.
    if wall then
        local wall_name = get_name(wall).name

        -- The ball collided with the left or right wall: it's a goal.
        if wall_name == "Left wall" or wall_name == "Right wall" then
            handle_goal(wall_name)
            reset_ball_position(ball)
            return
        end

        local vel = get_velocity(ball)

        vel.y = -vel.y
        return
    end

    -- The ball collided a player.
    if player then
        handle_bounce(ball, player)
        return
    end
end

function on_update(entity_id, delta)
    local events = read_events(EventType.Collision)

    for _, e in ipairs(events) do
        local entity_1 = e.first
        local entity_2 = e.second

        local ball = get_ball(entity_1) or get_ball(entity_2)
        local wall = get_wall(entity_1) or get_wall(entity_2)
        local player = get_player(entity_1) or get_player(entity_2)

        handle_collision(ball, wall, player)
    end
end
