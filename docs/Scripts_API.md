# Scripts API

## How to complete the scripts' API ?

### How to add a new component's API ?

- Go to the `rtype::engine::system::Scripts::Scripts` object constructor (`./engine/systems/src/utl_scripts_sys.cpp`).
- Add the following code (respecting the case):

```cpp
// `your_component` user data.
this->_lua.new_usertype<rtype::engine::component::`your_component`>("`Your_component`",
    "`field_1`", &rtype::engine::component::`your_component`::`field_1`,
    "`field_2`", &rtype::engine::component::`your_component`::`field_2`
);
// `your_component` functions.
this->_lua.set_function("`function_name`", [&](size_t entityId) -> rtype::engine::component::`your_component` & {
    return this->_registry.getComponents<rtype::engine::component::`your_component`>()[entityId].value();
});
```

Example:

```cpp
// Velocity user data.
this->_lua.new_usertype<rtype::engine::component::velocity>("Velocity",
    "x", &rtype::engine::component::velocity::x,
    "y", &rtype::engine::component::velocity::y
);
// Velocity functions.
this->_lua.set_function("get_velocity", [&](size_t entityId) -> rtype::engine::component::velocity & {
    return this->_registry.getComponents<rtype::engine::component::velocity>()[entityId].value();
});
```

*Feel free to add all the functions you want as long as they can be implemented.*

- You will now be able to call the previously defined functions in a script file. Example:

```lua
-- sinus.lua
function on_update(entity_id, delta)
    local pos = get_position(entity_id)
    local vel = get_velocity(entity_id)

    vel.x = -100
    vel.y = math.sin(delta * 10) * 1000

    if pos.x < 0 then
        pos.x = 800
    end
end
```

### How to add a new library ?

- Go to the `rtype::engine::system::Scripts::Scripts` object constructor (`./engine/systems/src/utl_scripts_sys.cpp`).
- Complete this line `this->_lua.open_libraries(...);` by adding the required libraries. Example:

```cpp
this->_lua.open_libraries(sol::lib::base, sol::lib::math);
```

## How to create a script file ?

- Go to the `./engine/scripts` directory (create it if missing).
- Create a `.lua` file.
- Only use the functions from the defined libraries and the components' API.

## How to affect a script to an entity ?

- Go to the entity's config file.
- Add a new component called `script`.
- Affect it a key `file` and a value corresponding to the file path of the script excluding the part `../scripts/`. Example:

```json
// entity.json
{
    "entities": [
        {
            "name": "entity",
            "components": {
                "position": {"x": 200.0, "y": 400.0},
                "velocity": {"x": 100.0, "y": 0.0},
                "drawable": {"width": 40.0, "height": 40.0, "r": 255, "g": 255, "b": 0},
                "script": { "file": "sinus.lua" }
            }
        }
    ]
}
```
