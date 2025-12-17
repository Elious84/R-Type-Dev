# Scripting Documentation

This guide explains how to define logic for entities using Lua scripts. Scripts are attached to entities via the `script` component in the JSON configuration files and are executed by the engine at every frame during runtime.

## File Association

To link a script to an entity, provide its file path in the `script` component in the entity definition of the configuration file.

**Example JSON configuration:**

```json
"script": {"file": "player.lua"}
```

## Update Loop

The engine looks for a function named `on_update` in the specified Lua file. This function is called every frame.

**Parameters:**

* `entity_id`: The unique ID of the current entity.
* `delta`: The time elapsed since the last frame.

Use this function to modify entity properties, such as position or velocity, based on time or logic.

**Example (`sinus.lua`):**

```lua
function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)
    local time = get_elapsed_time(entity_id)

    -- Modify velocity based on a sine wave
    vel.y = math.sin(time.now * 10) * 1000

    -- Reset position if out of bounds
    if pos.x < 0 then
        pos.x = 800
    end
end
```

*Note: You can use functions from the base and math libraries.*

## Input Handling

To control an entity with keyboard commands, define a function named `input_manager`. This function maps specific input codes to entity actions.

**Parameters:**

* `input`: A numeric code representing the key pressed.
* `entity_id`: The unique ID of the current entity.
* `delta`: The time elapsed since the last frame.

**Example (`player.lua`):**

```lua
function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)
    local up = 265
    local down = 264
    local left = 262
    local right = 263

    vel.x = 0
    vel.y = 0

    if input == up then
        vel.y = -100
    end
    if input == left then
        vel.x = 100
    end
    if input == down then
        vel.y = 100
    end
    if input == right then
        vel.x = -100
    end
end
```

## Data Access (Getters)

The engine provides helper functions to retrieve and modify entity data. Assign the result of these getters to a local variable to manipulate the values.

* `get_position(entity_id)`: Returns the entity's coordinate object. Access or modify `x` and `y` properties.
* `get_velocity(entity_id)`: Returns the entity's velocity object. Access or modify `x` and `y` properties.
* `get_elapsed_time(entity_id)`: Returns a time object. Access the `now` property to get the total running time.

> ! If you are not going to modify the entity data, use the const getters, failing to do so may result in optimisation issues and lag.

## Data Access (const Getters)

Same as the normal getters but to use when you don't need to modify the entity's data.

* `get_position_const(entity_id)`: Returns the entity's coordinate object. Access `x` and `y` properties.
* `get_velocity_const(entity_id)`: Returns the entity's velocity object. Access `x` and `y` properties.
* `get_elapsed_time_const(entity_id)`: Returns a time object. Access the `now` property to get the total running time.

## Usage Guidelines

When writing scripts, be sure to respect the following rules to ensure engine stability:

* **Modify Component Values:** You are encouraged to change values such as coordinates (`pos.x`) or velocity (`vel.y`). These changes will be picked up and processed by the engine's systems during the next steps.
* **Maintain Data Integrity:** Do not alter data structures or values in a way that contradicts the engine's expected format. Modifying internal logic outside of standard component values may break system behaviors or cause crashes.
