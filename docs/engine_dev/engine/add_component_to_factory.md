# Components registering

## How to register a new component ?

From here, we will assume you have correctly created the component's data structure (and methods if needed) and you have affected this component to an entity in a config file.
You now need to help the config files parser to recognize this new component and affect it to the entity in the engine.

- Go to the file `./engine/global/src/ConfigLoader.cpp`.
- Go to the static variable `rtype::engine::ConfigLoader::_factory` (probably located at the top of the file).
- Add it the following code (respecting the case):

```cpp
// `Your_component` component.
{
    "`your_component`",
    [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
        if (!object.contains("`field_1`") || !object.contains("`field_2`")) {
            throw rtype::engine::ParameterException("the `your_component` componant must have `field_1 and `field_2` fields");
        }

        try {
            `type_1` `field_1` = object["`field_1`"].get<`type_1`>();
            `type_2` `field_2` = object["`field_2`"].get<`type_2`>();

            registry.addComponent(entity, rtype::engine::component::`your_component`{`field_1`, `field_2`});

        } catch (const nlohmann::json::exception &) {
            throw TypeException("one or many fields are not of the required type for `your_component`");
        }
    }
},
```

Example:

```cpp
// Velocity component.
{
    "velocity",
    [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
        if (!object.contains("x") || !object.contains("y")) {
            throw rtype::engine::ParameterException("the velocity componant must have x and y fields");
        }

        try {
            float x = object["x"].get<float>();
            float y = object["y"].get<float>();

            registry.addComponent(entity, rtype::engine::component::velocity{x, y});

        } catch (const nlohmann::json::exception &) {
            throw TypeException("one or many fields are not of the required type for velocity");
        }
    }
},
```

Your component is now recognized by the parser. Its different fields can be extracted and used to create your component affected to the current entity.
