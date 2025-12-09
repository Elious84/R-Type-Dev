/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registry
*/

#ifndef REGISTRY_HPP_
#define REGISTRY_HPP_

#include "HybridArray.hpp"
#include "Entity.hpp"
#include "Exceptions.hpp"
#include <map>

/**
 * @file Registry.hpp
 * @brief Defines the Registry class, the central ECS container for components, systems, and entities.
 */

namespace rtype {
    namespace engine {

        /**
         * @class Registry
         * @brief ECS Registry responsible for storing components, entities, and executing systems.
         *
         * The Registry handles:
         * - Creation and destruction of entities
         * - Storage and access of component hybrid arrays
         * - Registration and execution of systems
         *
         * Each component type is stored in its own hybrid array, indexed by entity ID.
         */
        class Registry {
            public:
                /**
                 * @brief Function type used to erase a component associated with an entity.
                 */
                using reg = rtype::engine::Registry;
                using erase_function = std::function<void(rtype::engine::Registry &, const rtype::engine::Entity &)>;
                using system_function = std::function<void(const float &, Registry&)>;

                // ------------------ COMPONENT MANAGEMENT --------------

                /**
                 * @brief Registers a new component type if not already registered.
                 *
                 * Creates a new hybrid array for the component type and registers
                 * an erase function to remove components when an entity is destroyed.
                 *
                 * @tparam Component Component type to register.
                 * @return Reference to the created or existing hybrid array.
                 */
                template <class Component>
                containers::hybrid_array<Component> &registerComponent() {
                    std::type_index key(typeid(Component));

                    if (this->_componentsArrays.find(key) == this->_componentsArrays.end()) {
                        this->_componentsArrays[key] = containers::hybrid_array<Component>{};
                        this->_eraseFunctions[key] = [](rtype::engine::Registry &reg, const rtype::engine::Entity &e) {
                            reg.getComponents<Component>().erase(e._id);
                        };
                    }
                    return std::any_cast<containers::hybrid_array<Component> &>(this->_componentsArrays[key]);
                }

                /**
                 * @brief Fetches the hybrid array storing a given component type.
                 *
                 * @tparam Component Component type to fetch.
                 * @return Reference to the hybrid array containing the components.
                 * @throws IndexException If the component type has not been registered.
                 */
                template <class Component>
                containers::hybrid_array<Component> &getComponents() {
                    std::type_index key(typeid(Component));

                    if (this->_componentsArrays.find(key) != this->_componentsArrays.end()) {
                        return std::any_cast<containers::hybrid_array<Component> &>(this->_componentsArrays[key]);
                    }
                    throw rtype::engine::IndexException("invalid key");
                }

                /**
                 * @brief Const version of getComponents().
                 *
                 * @tparam Component Component type to fetch.
                 * @return Const reference to the hybrid array containing the components.
                 * @throws IndexException If the component type has not been registered.
                 */
                template <class Component>
                const containers::hybrid_array<Component> &getComponents() const {
                    std::type_index key(typeid(Component));

                    auto it = this->_componentsArrays.find(key);
                    if (it != this->_componentsArrays.end()) {
                        return std::any_cast<const containers::hybrid_array<Component> &>(it->second);
                    }
                    throw rtype::engine::IndexException("invalid key");
                }

                /**
                 * @brief Adds a component to a specific entity.
                 *
                 * @tparam Component Component type to add.
                 * @param to Entity receiving the component.
                 * @param c Component instance to insert.
                 * @return Reference to the inserted component inside the hybrid array.
                 */
                template <typename Component>
                typename containers::hybrid_array<Component>::reference_type addComponent(const rtype::engine::Entity &to, Component &&c) {
                    containers::hybrid_array<Component> &array = getComponents<Component>();
                    return array.insert_at(to._id, std::forward<Component>(c));
                }

                /**
                 * @brief Adds a component to a specific entity.
                 *
                 * @tparam Component Component type to add.
                 * @param to ID of the entity receiving the component.
                 * @param c Component instance to insert.
                 * @return Reference to the inserted component inside the hybrid array.
                 */
                template <typename Component>
                typename containers::hybrid_array<Component>::reference_type addComponent(const size_t &id, Component &&c) {
                    containers::hybrid_array<Component> &array = getComponents<Component>();
                    return array.insert_at(id, std::forward<Component>(c));
                }

                /**
                 * @brief Removes a component of a given type from an entity.
                 *
                 * @tparam Component Component type to remove.
                 * @param from Entity whose component is removed.
                 */
                template <typename Component>
                void removeComponent(const rtype::engine::Entity &from) {
                    containers::hybrid_array<Component> &array = getComponents<Component>();
                    array.erase(from._id);
                }

                // ----------------- SYSTEM MANAGEMENT ------------------

                /**
                 * @brief Registers a system that will be executed each frame for a given system type.
                 *
                 * A system is a callable function that receives the frame's delta time, the registry, 
                 * and references to the component arrays it operates on.
                 *
                 * @tparam Components List of component types the system operates on.
                 * @tparam Function Type of the callable (lambda, function pointer, functor, etc.).
                 * @param type An identifier specifying the category or type of system (e.g., simulation, rendering).
                 * @param f The system function to register. Its signature should be:
                 *          void f(float deltaTime, Registry& reg, ComponentArray<Components>&...).
                 *
                 * @note Multiple systems can be registered under the same type.
                 */
                template <typename... Components, typename Function>
                void addSystem(const unsigned int &type, Function &&f) {
                    this->_systems[type].push_back([f = std::forward<Function>(f)](const float &deltaTime, rtype::engine::Registry &reg) mutable {
                        f(deltaTime, reg, reg.getComponents<Components>()...);
                    });
                }

                /**
                 * @brief Executes all registered systems of a given type in the order they were added.
                 *
                 * @param type The system type/category whose systems should be executed.
                 * @param deltaTime The time elapsed since the last frame (in seconds), passed to each system.
                 *
                 * @note Systems registered under other types will not be executed.
                 */
                void runSystems(const unsigned int &type, const float &deltaTime) {
                    for (std::function<void (const float &, rtype::engine::Registry &)> &system : this->_systems[type]) {
                        system(deltaTime, *this);
                    }
                }

                // ------------------ ENTITY MANAGEMENT -----------------

                /**
                 * @brief Creates a new entity, reusing an ID from a dead entity if available.
                 *
                 * @return Newly spawned entity.
                 */
                rtype::engine::Entity spawnEntity() {
                    size_t id;
                    std::unordered_set<size_t>::iterator it;

                    if (!this->_deadEntities.empty()) {
                        it = this->_deadEntities.begin();
                        id = *it;
                        this->_deadEntities.erase(it);
                        return rtype::engine::Entity{id};
                    }
                    this->_nextId++;
                    return rtype::engine::Entity{this->_nextId};
                }

                /**
                 * @brief Creates an Entity object from a raw index (unsafe).
                 *
                 * @param idx Numeric ID for the entity.
                 * @return Entity wrapper containing the ID.
                 */
                rtype::engine::Entity entityFromIndex(size_t idx) {
                    return rtype::engine::Entity{idx};
                }

                /**
                 * @brief Marks an entity as dead and erases all its components.
                 *
                 * @param e Entity to remove.
                 */
                void killEntity(const rtype::engine::Entity &e) {
                    for (std::pair<const std::type_index, reg::erase_function> &pair : this->_eraseFunctions) {
                        pair.second(*this, e);
                    }
                    this->_deadEntities.insert(e._id);
                }

            private:
                /**
                 * @brief Stores component arrays, one per component type.
                 */
                std::unordered_map<std::type_index, std::any> _componentsArrays;

                /**
                 * @brief Stores erasure callbacks for each component type.
                 */
                std::unordered_map<std::type_index, erase_function> _eraseFunctions;

                /**
                 * @brief Map of lists of system functions stored by system type (executed every frame).
                 */
                std::map<unsigned int, std::vector<reg::system_function>> _systems;

                /**
                 * @brief ID counter for generating new entities.
                 */
                size_t _nextId = 0;

                /**
                 * @brief Set of IDs of destroyed entities available for reuse.
                 */
                std::unordered_set<size_t> _deadEntities;
        };
    }
}

#endif /* !REGISTRY_HPP_ */