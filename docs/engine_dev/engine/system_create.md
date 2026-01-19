# Create a system

Create your system in the following namespace :
```cpp
namespace rtype::engine::system
```

All systems must take a delta time (const float &deltaTime) and the registry (rtype::engine::Registry &registry) as arguments.

All the component arrays that will be used by this system must also be added as arguments as :
```cpp
containers::hybrid_array<COMPONENT::component1> &
```

### Example :
```cpp
void example_system(const float &deltaTime,
    rtype::engine::Registry &registry,
    containers::hybrid_array<COMPONENT::component1> &componentsArray1,
    containers::hybrid_array<COMPONENT::component2> &componentsArray2
);
```

### Another example with the movement system :
```cpp
/**
 * @brief Updates entity positions based on their velocities.
 *
 * This system iterates over all entities that have position,
 * proposed_position, and velocity components. It computes new proposed
 * positions by applying velocity scaled by the elapsed time. The actual
 * position change will be made by position_system.
 *
 * @param deltaTime  Time elapsed since the previous frame (in seconds).
 * @param registry   Reference to the ECS registry managing entities and components.
 * @param poss       Array of current position components.
 * @param pPoss      Array of proposed position components to be updated.
 * @param vels       Array of velocity components used to compute movement.
 */
void movement_system(const float &deltaTime,
    rtype::engine::Registry &registry,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::velocity> &vels
);
```

### Add system to the Registry
To use this system you have to add it to the Registry.

Use the addSystem method via the gameEngine object:

systemType : the system type
```cpp
this->_registry.addSystem<COMPONENT::component1, COMPONENT::component2>(SYS_TYPE::type, SYSTEM::example_system);
```
