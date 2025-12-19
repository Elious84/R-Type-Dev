# Create a component

Create component in the following namespace :
```cpp
namespace rtype::engine::component
```

All components must be structures :
```cpp
namespace rtype::engine::component {
    struct position {
        float x;
        float y;
    };
}
```

> Don't forget to add docstring ;)
```cpp
namespace rtype::engine::component {
    /**
     * @brief Position component
     *
     */
    struct position {
        /**
         * @brief x position
         *
         */
        float x;

        /**
         * @brief y position
         *
         */
        float y;
    };
}
```

To use this component you have to register it to the Registry :

```cpp
this->_registry.registerComponent<COMPONENT::position>();
```

Now add it to the factory to make it available in the json configuration: [add_component_to_factory.md](add_component_to_factory.md)
