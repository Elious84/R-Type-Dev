# Working with the Event System (LetterBox)

The engine uses a **double-buffered event bus** called the `LetterBox`. This allows systems to publish events during the current frame without interfering with the events being read by other systems.

## 1. Define the Event

Create your event structure in `Event.hpp`. Events should be simple POD (Plain Old Data) structs.

```cpp
namespace rtype::engine::event {
    struct Collision {
        size_t senderId;
    };

    struct MyEvent {
        size_t value;
    };
}

```

## 2. Register the Event Channel

Every event type must be registered in the `GameEngine` before use. This initializes the internal double-buffers.

**File:** `GameEngine.cpp`

```cpp
void rtype::engine::GameEngine::registerEvents() {
    auto &lb = this->_registry.getLetterBox();

    lb.registerChannel<rtype::engine::event::Collision>();
    lb.registerChannel<rtype::engine::event::MyEvent>();
}

```

## 3. Publish and Read (C++)

You can access the `LetterBox` through the `Registry`.

### Publishing an Event

```cpp
// Events are sent to the 'Write' buffer
letterBox.publish<rtype::engine::event::MyEvent>({ .value = 42 });

```

### Reading Events

```cpp
// Returns a const reference to the 'Read' buffer
const auto& events = letterBox.read<rtype::engine::event::MyEvent>();

for (const auto& e : events) {
    std::cout << e.value << std::endl;
}

```

---

## 4. Exposing Events to Lua Scripts

To make your new event visible in `.lua` files, follow these three steps:

### A. Update the Enum

Add your event to the `EventType` enum in the `Scripts` class.

```cpp
enum class EventType {
    Collision,
    MyEvent // Add this
};

```

### B. Register the Usertype

Lua needs to know what fields your struct has. Register it in your Scripting initialization:

```cpp
this->_lua.new_usertype<rtype::engine::event::MyEvent>("MyEvent",
    "value", &rtype::engine::event::MyEvent::value
);

```

### C. Update the Dispatcher

Add a case to the `read_events` lambda.

> **Important:** To ensure Lua receives a valid array, manually copy the events into a `sol::table`.

```cpp
case EVENT_T::MyEvent: {
    auto events = letterBox.read<rtype::engine::event::MyEvent>();
    sol::table lua_array = lua.create_table();
    
    for (size_t i = 0; i < events.size(); ++i) {
        lua_array[i + 1] = events[i]; // Lua is 1-indexed
    }
    return lua_array;
}

```

## 5. Usage in Lua

Now you can consume events directly within your script's `on_update` or `on_event` functions.

```lua
function on_update(entity_id, delta)
    local events = read_events(EventType.MyEvent)

    for _, e in ipairs(events) do
        print("Received event with value: " .. e.value)
    end
end

```
