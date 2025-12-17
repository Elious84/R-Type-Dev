# Add component support for scripts

This document explains how to expose ECS components to Lua using proxy objects.

Lua interacts only with proxies, while the registry remains responsible for
validation, lifetime, and component versioning.

---

## 1. Create a component proxy

A proxy forwards all reads and writes to the ECS registry.  
All mutations go through `updateComponent`, ensuring proper version tracking.

```cpp
struct PositionProxy {
    size_t entityId;
    rtype::engine::Registry& registry;

    void set_x(float v) {
        registry.updateComponent<COMPONENT::position>(entityId,
            [v](COMPONENT::position& comp) { comp.x = v; }
        );
    }

    void set_y(float v) {
        registry.updateComponent<COMPONENT::position>(entityId,
            [v](COMPONENT::position& comp) { comp.y = v; }
        );
    }

    float get_x() const {
        return registry.getComponents<COMPONENT::position>()[entityId].value().x;
    }

    float get_y() const {
        return registry.getComponents<COMPONENT::position>()[entityId].value().y;
    }
};
```

## 2. Register the proxy as a Lua usertype
Register the proxy with sol2 and expose component fields using sol::property.

```cpp
this->_lua.new_usertype<SYS::Scripts::ExampleProxy>("ExampleComponent",
    "variable1", sol::property(
        &SYS::Scripts::PositionProxy::get_variable1,
        &SYS::Scripts::PositionProxy::set_variable1
    ),
    "variable2", sol::property(
        &SYS::Scripts::PositionProxy::get_variable2,
        &SYS::Scripts::PositionProxy::set_variable2
    )
);
```

Example:
```cpp
this->_lua.new_usertype<SYS::Scripts::PositionProxy>("Position",
    "x", sol::property(
        &SYS::Scripts::PositionProxy::get_x,
        &SYS::Scripts::PositionProxy::set_x
    ),
    "y", sol::property(
        &SYS::Scripts::PositionProxy::get_y,
        &SYS::Scripts::PositionProxy::set_y
    )
);
```

### 3. Bind component getters / setters
Bind a Lua getter that returns a proxy instance for a given entity ID.

Go to method : void SYS::Scripts::setComponentGetters

Call the bind method for your component :
```cpp
    this->bindComponentGetters<COMPONENT::component_name, SYS::Scripts::ExampleProxy>(registry, "component_name");
```

Example :
```cpp
    this->bindComponentGetters<COMPONENT::elapsed_time, SYS::Scripts::ElapsedTimeProxy>(registry, "elapsed_time");
```

## Lua usage
You can now access and modify components through the proxy using lua scripts.
```lua
    local pos = get_position(entity_id)

    pos.x = pos.x + 10
    pos.y = pos.y - 5
```