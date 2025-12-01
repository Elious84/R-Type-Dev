/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registry
*/

#ifndef REGISTRY_HPP_
#define REGISTRY_HPP_

#include "SparseArray.hpp"
#include "Entity.hpp"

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
         * - Storage and access of component sparse arrays
         * - Registration and execution of systems
         *
         * Each component type is stored in its own sparse array, indexed by entity ID.
         */
        class Registry {
            public:
                /**
                 * @brief Function type used to erase a component associated with an entity.
                 */
                using erase_function = std::function<void(rtype::engine::Registry &, const rtype::engine::Entity &)>;

                // ------------------ COMPONENT MANAGEMENT --------------

                /**
                 * @brief Registers a new component type if not already registered.
                 *
                 * Creates a new sparse array for the component type and registers
                 * an erase function to remove components when an entity is destroyed.
                 *
                 * @tparam Component Component type to register.
                 * @return Reference to the created or existing sparse array.
                 */
                template <class Component>
                rtype::engine::sparse_array<Component> &registerComponent() {
                    std::type_index key(typeid(Component));

                    if (this->_componentsArrays.find(key) == this->_componentsArrays.end()) {
                        this->_componentsArrays[key] = rtype::engine::sparse_array<Component>{};
                    }
                    this->_eraseFunctions[key] = [](rtype::engine::Registry &reg, const rtype::engine::Entity &e) {
                        reg.getComponents<Component>().erase(e._id);
                    };
                    return std::any_cast<rtype::engine::sparse_array<Component> &>(this->_componentsArrays[key]);
                }

                /**
                 * @brief Fetches the sparse array storing a given component type.
                 *
                 * @tparam Component Component type to fetch.
                 * @return Reference to the sparse array containing the components.
                 * @throws IndexException If the component type has not been registered.
                 */
                template <class Component>
                rtype::engine::sparse_array<Component> &getComponents() {
                    std::type_index key(typeid(Component));

                    if (this->_componentsArrays.find(key) != this->_componentsArrays.end()) {
                        return std::any_cast<rtype::engine::sparse_array<Component> &>(this->_componentsArrays[key]);
                    } else {
                        throw rtype::engine::IndexException("invalid key");
                    }
                }

                /**
                 * @brief Const version of getComponents().
                 *
                 * @tparam Component Component type to fetch.
                 * @return Const reference to the sparse array containing the components.
                 * @throws IndexException If the component type has not been registered.
                 */
                template <class Component>
                const rtype::engine::sparse_array<Component> &getComponents() const {
                    std::type_index key(typeid(Component));

                    auto it = this->_componentsArrays.find(key);
                    if (it != this->_componentsArrays.end()) {
                        return std::any_cast<const rtype::engine::sparse_array<Component> &>(it->second);
                    } else {
                        throw rtype::engine::IndexException("invalid key");
                    }
                }

                /**
                 * @brief Adds a component to a specific entity.
                 *
                 * @tparam Component Component type to add.
                 * @param to Entity receiving the component.
                 * @param c Component instance to insert.
                 * @return Reference to the inserted component inside the sparse array.
                 */
                template <typename Component>
                typename rtype::engine::sparse_array<Component>::reference_type addComponent(const rtype::engine::Entity &to, Component &&c) {
                    rtype::engine::sparse_array<Component> &array = getComponents<Component>();
                    return array.insert_at(to._id, std::forward<Component>(c));
                }

                /**
                 * @brief Removes a component of a given type from an entity.
                 *
                 * @tparam Component Component type to remove.
                 * @param from Entity whose component is removed.
                 */
                template <typename Component>
                void removeComponent(const rtype::engine::Entity &from) {
                    rtype::engine::sparse_array<Component> &array = getComponents<Component>();
                    array.erase(from._id);
                }

                // ----------------- SYSTEM MANAGEMENT ------------------

                /**
                 * @brief Registers a system that will be executed each frame.
                 *
                 * A system is a function taking the registry + references to component arrays.
                 *
                 * @tparam Components List of component types the system operates on.
                 * @tparam Function Callable type.
                 * @param f The system function to register.
                 */
                template <typename... Components, typename Function>
                void addSystem(Function &&f) {
                    this->_systems.push_back([f = std::forward<Function>(f)](const float &deltaTime, rtype::engine::Registry &reg) mutable {
                        f(deltaTime, reg, reg.getComponents<Components>()...);
                    });
                }

                /**
                 * @brief Executes all registered systems in order.
                 */
                void runSystems(const float &deltaTime) {
                    for (std::function<void (const float &, rtype::engine::Registry &)> &system : this->_systems) {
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
                    for (std::pair<const std::type_index, rtype::engine::Registry::erase_function> &pair : this->_eraseFunctions) {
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
                 * @brief List of system functions executed every frame.
                 */
                std::vector<std::function<void(const float &, Registry&)>> _systems;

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
