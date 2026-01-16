# Game Scripting Documentation (Lua)

This document defines how gameplay logic is authored in Lua. Scripts operate on entities through controlled APIs. There is no direct access to engine internals, ECS storage, or system state.

---

## 1. Script Attachment

Scripts are attached to entities through the `script` component in JSON configuration files.

```json
"script": { "file": "player.lua" }
```

Each entity instance executes its own copy of the script logic.

---

## 2. Execution Model

Scripts are executed every frame.

### Update Function

If present, the engine calls:

```lua
function on_update(entity_id, delta)
end
```

**Parameters**

* `entity_id`: Unique identifier of the entity
* `delta`: Time elapsed since last frame

This is the primary location for gameplay logic.

---

## 3. Input Handling

Entities can react to input by defining:

```lua
function input_manager(input, entity_id, delta)
end
```

**Parameters**

* `input`: Numeric key or action code
* `entity_id`: Entity receiving input
* `delta`: Frame delta time

Input is polled externally and dispatched to scripts.

**Example**

```lua
function input_manager(input, entity_id, delta)
    local vel = get_velocity(entity_id)

    vel.x = 0
    vel.y = 0

    if input == 265 then vel.y = -200 end
    if input == 264 then vel.y = 200 end
    if input == 262 then vel.x = -200 end
    if input == 263 then vel.x = 200 end
end
```

---

## 4. Component Access (Proxy-Based)

All component interaction is done through **proxies**.

Scripts never receive raw ECS components.
There are no const getters.
Every read and write is mediated.

### Getting a Component

For each exposed component:

```lua
local pos = get_position(entity_id)
local vel = get_velocity(entity_id)
```

The returned value is a proxy bound to the entity.

---

### Reading Component Data

Accessing a field pulls the current value from the ECS.

```lua
local x = pos.x
local y = pos.y
```

Reads never modify state.

---

### Modifying Component Data

Assigning to a field updates the ECS immediately.

```lua
pos.x = pos.x + 10
vel.y = -300
```

Setter behavior:

* Entity and component are validated
* Value is compared against the current one
* No-op writes are discarded internally

Scripts do not manage synchronization or dirty flags.

---

### Example: Movement

```lua
function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)

    pos.x = pos.x + vel.x * delta
    pos.y = pos.y + vel.y * delta
end
```

---

### Rules

* Only exposed fields exist
* You cannot add fields
* You cannot bypass setters
* Proxies must not be stored across frames
* Accessing a component the entity does not own is invalid

---

## 5. Event System

The engine exposes a pull-based event system.

There are no callbacks.
Scripts explicitly read and publish events.

---

### Event Types

Available through the `EventType` enum:

```lua
EventType.Collision
EventType.ChangeScene
```

---

### Reading Events

```lua
local events = read_events(EventType.Collision)
```

Returns a table of event objects.
Returns an empty table if no events occurred.

Events exist for one frame only.

---

#### Collision Events

**Type:** `CollisionEvent`

**Fields**

* `sender_id`: Entity ID of the other collider

**Example**

```lua
function on_update(entity_id, delta)
    local events = read_events(EventType.Collision)

    for _, e in ipairs(events) do
        if e.sender_id ~= entity_id then
            -- collision response
        end
    end
end
```

---

### Publishing Events

Scripts may request engine actions by publishing events.

```lua
publish_event(event_object)
```

Only predefined event structures are accepted.

---

#### Change Scene Event

**Type:** `ChangeSceneEvent`

**Fields**

* `scene_id`: Target scene identifier

**Example**

```lua
function on_update(entity_id, delta)
    local evt = ChangeSceneEvent.new()
    evt.scene_id = 1
    publish_event(evt)
end
```

Publishing unknown events triggers a runtime error.

---

### Event Rules

* Events are pull-based. Scripts must explicitly call `read_events`.
* Events are transient. Unread events are discarded after the frame.
* Only engine-registered event types can be published.
* Event objects must match the exact exposed structure.
* Events are not entity-bound unless explicitly encoded in the event data.

---

## 6. Available Libraries

Lua scripts may use:

* Base Lua library
* `math` library

No filesystem, OS, or debug access.

---

## 8. Mental Model

* Entities hold data
* Scripts express intent
* Proxies enforce correctness
* Systems consume the results

Scripts describe **what changes**, not **how the engine works**.

---
