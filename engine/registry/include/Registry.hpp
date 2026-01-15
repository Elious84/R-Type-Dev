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
#include "LetterBox.hpp"
#include <map>
#include <concepts>
#include <memory>
#include <any>
#include <queue>

namespace rtype::engine {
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
            using reg = rtype::engine::Registry;
            using erase_function = std::function<void(rtype::engine::Registry &, const rtype::engine::Entity &)>;
            using system_function = std::function<void(const float &, Registry&)>;

            // ------------------ COMPONENT MANAGEMENT --------------

            Registry():
                _componentsArrays(),
                _eraseFunctions(),
                _systems(),
                _nextId(0),
                _deadEntities(),
                _globalCompVersion(1),
                _letterBox()
            {}

            ~Registry() = default;

            /**
             * @brief Stores components along with per-entity version information.
             *
             * Holds a hybrid array of components and a parallel hybrid array of version
             * counters used to track modifications.
             *
             * @tparam Component Component type stored.
             */
            template <typename Component>
            struct VersionedStorage {
                containers::hybrid_array<Component> components;
                containers::hybrid_array<uint32_t> versions;
            };

            /**
             * @brief Registers a new component type if not already registered.
             *
             * Creates a new hybrid array for the component type and registers
             * an erase function to remove components when an entity is destroyed.
             *
             * @tparam Component Component type to register.
             * @return Reference to the created or existing hybrid array.
             */
            template <typename Component>
            containers::hybrid_array<Component> &registerComponent() {
                std::type_index key(typeid(Component));

                if (this->_componentsArrays.find(key) == this->_componentsArrays.end()) {
                    // Store as shared_ptr to handle non-copyable types like sprite
                    // shared_ptr is copyable (unlike unique_ptr), which is required by std::any
                    this->_componentsArrays[key] = std::make_any<std::shared_ptr<VersionedStorage<Component>>>(
                        std::make_shared<VersionedStorage<Component>>()
                    );
                    this->_eraseFunctions[key] =
                        [](rtype::engine::Registry &reg, const rtype::engine::Entity &e) {
                            VersionedStorage<Component> &storage = reg.getStorage<Component>();

                            storage.components.erase(e._id);
                            storage.versions.erase(e._id);
                        };
                }
                return std::any_cast<std::shared_ptr<VersionedStorage<Component>> &>(this->_componentsArrays[key])->components;
            }

            /**
             * @brief Returns the versioned storage for a component type.
             *
             * Provides access to the internal VersionedStorage containing both the
             * component array and its associated version data.
             * Automatically creates the storage if it doesn't exist (for non-copyable components).
             *
             * @tparam Component Component type to retrieve.
             * @return Reference to the component's VersionedStorage.
             */
            template <typename Component>
            VersionedStorage<Component> &getStorage() {
                std::type_index key(typeid(Component));
                auto it = this->_componentsArrays.find(key);

                if (it == this->_componentsArrays.end()) {
                    // Store as shared_ptr to handle non-copyable types like sprite
                    // shared_ptr is copyable (unlike unique_ptr), which is required by std::any
                    this->_componentsArrays[key] = std::make_any<std::shared_ptr<VersionedStorage<Component>>>(
                        std::make_shared<VersionedStorage<Component>>()
                    );
                    this->_eraseFunctions[key] =
                        [](rtype::engine::Registry &reg, const rtype::engine::Entity &e) {
                            VersionedStorage<Component> &storage = reg.getStorage<Component>();
                            storage.components.erase(e._id);
                            storage.versions.erase(e._id);
                        };
                    return *std::any_cast<std::shared_ptr<VersionedStorage<Component>> &>(this->_componentsArrays[key]);
                }
                return *std::any_cast<std::shared_ptr<VersionedStorage<Component>> &>(it->second);
            }

            /**
             * @brief Returns the versioned storage for a component type as const.
             *
             * Provides access to the internal VersionedStorage containing both the
             * component array and its associated version data.
             *
             * @tparam Component Component type to retrieve.
             * @return Constant reference to the component's VersionedStorage.
             *
             * @throws rtype::engine::IndexException If the component type is not registered.
             */
            template <typename Component>
            const VersionedStorage<Component> &getStorage() const {
                std::type_index key(typeid(Component));
                std::unordered_map<std::type_index, std::any>::const_iterator it = this->_componentsArrays.find(key);

                if (it == this->_componentsArrays.end())
                    throw rtype::engine::IndexException("invalid key");
                // std::any stores non-const types, so we need to const_cast for the cast
                // This is safe because we're only returning a const reference and not modifying the object
                auto& ptr = std::any_cast<std::shared_ptr<VersionedStorage<Component>> &>(const_cast<std::any&>(it->second));
                return *ptr;
            }

            /**
             * @brief Fetches the hybrid array storing a given component type.
             *
             * @tparam Component Component type to fetch.
             * @return Reference to the hybrid array containing the components.
             */
            template <typename Component>
            containers::hybrid_array<Component> &getComponents() {
                return getStorage<Component>().components;
            }

            /**
             * @brief Const version of getComponents().
             *
             * @tparam Component Component type to fetch.
             * @return Const reference to the hybrid array containing the components.
             */
            template <typename Component>
            const containers::hybrid_array<Component> &getComponents() const {
                return getStorage<Component>().components;
            }

            template <typename Component>
            const std::optional<Component> getComponent(const size_t id) const {
                return getStorage<Component>().components[id];
            }

            template <typename Component>
            std::optional<Component> getComponent(const size_t id) {
                getStorage<Component>().versions[id] = this->_globalCompVersion++;

                return getStorage<Component>().components[id];
            }

            template <typename Component>
            std::optional<Component> &getUpdateComponent(const size_t entityId) {
                VersionedStorage<Component> &storage = getStorage<Component>();
                std::optional<Component> &optComp = storage.components[entityId];

                if (optComp.has_value())
                    storage.versions[entityId] = this->_globalCompVersion++;
                return optComp;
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
            typename containers::hybrid_array<Component>::reference_type
            addComponent(const rtype::engine::Entity &to, Component &&c) {
                // getStorage will create the storage automatically if it doesn't exist
                VersionedStorage<Component> &storage = getStorage<Component>();

                storage.versions.insert_at(to._id, this->_globalCompVersion++);
                return storage.components.insert_at(to._id, std::forward<Component>(c));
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
            typename containers::hybrid_array<Component>::reference_type
            addComponent(const size_t &id, Component &&c) {
                VersionedStorage<Component> &storage = getStorage<Component>();

                storage.versions.insert_at(id, _globalCompVersion++);
                return storage.components.insert_at(id, std::forward<Component>(c));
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

            /**
             * @brief Updates a component and tracks modifications.
             *
             * Invokes a user-provided function on the entity’s component, if present.
             * The function must return `true` if it modified the component.
             * When `true` is returned, the component’s version is incremented.
             *
             * @tparam Component Component type to update.
             * @tparam Fn Callable type with signature: bool(Component&).
             * @param entityId Entity owning the component.
             * @param function Function applied to the component.
             *
             * @return `true` if the component was modified; otherwise `false`.
             *
             * @note Does nothing and returns `false` if the entity has no such component.
             */
            template <typename Component, typename Fn>
            bool updateComponent(const size_t &entityId, Fn &&function) {
                VersionedStorage<Component> &storage = getStorage<Component>();
                std::optional<Component> &optComp = storage.components[entityId];
                bool modified = false;

                static_assert(std::is_invocable_r_v<bool, Fn, Component&>, "Fn must be callable as bool(Component&)");
                if (optComp.has_value()) {
                    modified = function(*optComp);
                    if (modified) {
                        storage.versions[entityId] = this->_globalCompVersion++;
                    }
                }
                return modified;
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
                this->_recentlyDestroyedEntities.push(e._id);
            }

            /**
             * @brief Marks an entity as dead and erases all its components.
             *
             * @param e Entity ID to remove.
             */
            void killEntity(const size_t e) {
                rtype::engine::Entity entity = entityFromIndex(e);
                for (std::pair<const std::type_index, reg::erase_function> &pair : this->_eraseFunctions) {
                    pair.second(*this, entity);
                }
                this->_deadEntities.insert(e);
                this->_recentlyDestroyedEntities.push(e);
            }

            /**
             * @brief Get and clear recently destroyed entities queue.
             *
             * @return std::queue<size_t> Queue of recently destroyed entity IDs.
             */
            std::queue<size_t> getAndClearDestroyedEntities() {
                std::queue<size_t> result = std::move(this->_recentlyDestroyedEntities);
                this->_recentlyDestroyedEntities = std::queue<size_t>();
                return result;
            }

            // ------------------ OTHER -----------------

            uint32_t getGlobalVersion() const {
                return this->_globalCompVersion;
            }

            rtype::engine::LetterBox &getLetterBox() {
                return this->_letterBox;
            }

        private:
            /**
             * @brief Stores component storages, one per component type.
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
            size_t _nextId;

            /**
             * @brief Set of IDs of destroyed entities available for reuse.
             */
            std::unordered_set<size_t> _deadEntities;

            /**
             * @brief Global component version.
             */
            uint32_t _globalCompVersion;

            rtype::engine::LetterBox _letterBox;

            /**
             * @brief Queue of recently destroyed entity IDs for network notification.
             */
            std::queue<size_t> _recentlyDestroyedEntities;
    };
}

#endif /* !REGISTRY_HPP_ */