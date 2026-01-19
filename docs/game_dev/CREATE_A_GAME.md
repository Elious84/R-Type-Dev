# Create your own game

## Setup

To create your game, you need to create a new directory anywhere on your computer.
We recommend you to create the following directories in your game directory, but you can still organize you code base as you want to:

- `assets`: stores your game assets
- `scenes`: stores your game scenes
- `entities`: stores your game entities
- `scripts`: stores your Lua scripts

**Note**: A game is composed of different entities, equipped with components that give them proprieties and capacities.
These entities are part of scenes, which can be changed during the game to integrate different environments to your game.
Moreover, you can add scripts to entities to overload their default behavior.

## Game creation

In this topic, we will create a small video game using a single scene.

To start, you must add a `.json` file (named as you want) at the top of you game directory. This file must contain your game's name, the directory's path where all of your scripts are located and a list of scenes (`.json` files).

Example (`pong/config.json`):

```json
{
    "name": "pong",
    "scripts": "scripts",
    "scenes": [
        "scenes/main.json"
    ]
}
```

Then, you will have to create your `scenes/main.json` file that contains all of the entities present in your scene. This file must also contain a name and a list of entities.

Example (`pong/scenes/main.json`):

```json
{
    "name": "main",
    "entity_config": [
        "entities/ball.json",
        "entities/players.json",
        "entities/walls.json"
    ]
}
```

The next step will be to create your different entities and their components. To maintain a clear code, we will split the game into several files. An entity file is composed of a list of entities and for each of them, a list of components. All other fields are ignored and can be used for a better visibility.

Example (`pong/entities/ball.json`):

```json
{
    "entities": [
        {
            "name": "Ball",
            "components": {
                "position": {"x": 385.0, "y": 285.0},
                "velocity": {"x": -100.0, "y": 0.0},
                "drawable": {"width": 30.0, "height": 30.0, "r": 255, "g": 255, "b": 255},
                "collision": {},
                "rectangular_hitbox": {"width": 30, "height": 30},
                "layer": {"ids": [3]},
                "mask": {"ids": [1, 2]},
                "script": {"file": "ball.lua"},
                "name": {"name": "Ball"}
            }
        }
    ]
}
```

This file sets up an entity (which will be our ball) with a specific position, velocity etc. Note that it contains a script component that will be used later.

Here are the other files of our Pong:

`pong/entities/players.json`:

```json
{
    "entities": [
        {
            "name": "Player 1",
            "components": {
                "position": {"x": 100.0, "y": 300.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 10.0, "height": 100.0, "r": 255, "g": 255, "b": 255},
                "controllable": {},
                "collision": {},
                "rectangular_hitbox": {"width": 10, "height": 100},
                "layer": {"ids": [2]},
                "mask": {"ids": [1]},
                "script": {"file": "player.lua"},
                "group": {"group": "Player"},
                "name": {"name": "Player 1"},
                "score_int": {"score": 0}
            }
        },
        {
            "name": "Player 2",
            "components": {
                "position": {"x": 700.0, "y": 400.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 10.0, "height": 100.0, "r": 255, "g": 255, "b": 255},
                "controllable": {},
                "collision": {},
                "rectangular_hitbox": {"width": 10, "height": 100},
                "layer": {"ids": [2]},
                "mask": {"ids": [1]},
                "script": {"file": "player.lua"},
                "group": {"group": "Player"},
                "name": {"name": "Player 2"},
                "score_int": {"score": 0}
            }
        }
    ]
}
```

`pong/entities/walls.json`:

```json
{
    "entities": [
        {
            "name": "Left wall",
            "components": {
                "position": {"x": -5.0, "y": 0.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 5.0, "height": 600.0, "r": 255, "g": 255, "b": 255},
                "collision": {},
                "rectangular_hitbox": {"width": 5, "height": 600},
                "layer": {"ids": [1]},
                "group": {"group": "Wall"},
                "name": {"name": "Left wall"}
            }
        },
        {
            "name": "Right wall",
            "components": {
                "position": {"x": 800.0, "y": 0.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 5.0, "height": 600.0, "r": 255, "g": 255, "b": 255},
                "collision": {},
                "rectangular_hitbox": {"width": 5, "height": 600},
                "layer": {"ids": [1]},
                "group": {"group": "Wall"},
                "name": {"name": "Right wall"}
            }
        },
        {
            "name": "Up wall",
            "components": {
                "position": {"x": 0.0, "y": -5.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 800.0, "height": 5.0, "r": 255, "g": 255, "b": 255},
                "collision": {},
                "rectangular_hitbox": {"width": 800, "height": 5},
                "layer": {"ids": [1]},
                "group": {"group": "Wall"},
                "name": {"name": "Up wall"}
            }
        },
        {
            "name": "Down wall",
            "components": {
                "position": {"x": 0.0, "y": 600.0},
                "velocity": {"x": 0.0, "y": 0.0},
                "drawable": {"width": 800.0, "height": 5.0, "r": 255, "g": 255, "b": 255},
                "collision": {},
                "rectangular_hitbox": {"width": 800, "height": 5},
                "layer": {"ids": [1]},
                "group": {"group": "Wall"},
                "name": {"name": "Down wall"}
            }
        }
    ]
}
```

To finish, our job will be to create scripts that will override our entities behaviors. To do so, you must create `.lua` files containing specific functions. The handled functions are the followings:

- `on_update`: overrides an entity's behavior
- `input_manager`: indicates the handled inputs and the behaviors associated when an input is pressed

When loading your game, the engine will read your scripts and cache these previous functions. The will next be called every game tick.

**Note:** Your scipts can contain all of the functions but also certain of them.

To access data or edit it, some getters and setters are available in the scripts. Moreover, some functions and actions can be called:

- `spawn`: spawns an entity by defining its components list (formated as in the `.json` config file)
- `kill`: takes as parameter an entity ID and removes it from the engine
- `read_event`: reads the letterbox's events of the given type (see [documentation](../engine_dev/engine/letterbox.md))
- `publish_event`: adds an event in the letterbox (see [documentation](../engine_dev/engine/letterbox.md))

For example, here are the scripts that must be present in a Pong game:

`pong/scripts/ball.lua`:

```lua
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
```

`pong/scripts/player.lua`:

```lua
local SPEED = 200 -- Player speed.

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
    local events = read_events(EventType.ScoreInt)
    local name = get_name(entity_id).name
    local player_nb = name:match("Player (%d+)")

    for _, e in ipairs(events) do
        local player = e.entity_id
        local score_proxy = get_score_int(entity_id)
        -- Add +1 to the player's score if its name contains the ID of the player who scored.
        if player_nb and tonumber(player_nb) == player then
            local current = score_proxy:get_score()
            score_proxy:set_score(current + 1)
        end
        print(name .. ":\t", score_proxy:get_score())
    end
end
```

## Launching your game

After creating this game architecture, you can launch your game by using the following commands:

- Network mode:
  - Server: `./build/docker-output/linux/bin/engine -t server -c [your_game_directory] -p [your_port]`
  - Client: `./build/docker-output/linux/bin/engine -t client -h [your_server_ip] -p [your_server_port]`
- Local mode:
  - `./build/docker-output/linux/bin/engine -c [your_game_directory]`
