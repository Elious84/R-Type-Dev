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

namespace rtype {
    namespace engine {
        class Registry {
            public :
                using erase_function = std::function<void(rtype::engine::Registry &, const rtype::engine::Entity &)>;

                // ------------------ COMPONENT MANAGEMENT --------------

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

                template <class Component>
                rtype::engine::sparse_array<Component> &getComponents() {
                    std::type_index key(typeid(Component));

                    if (this->_componentsArrays.find(key) != this->_componentsArrays.end()) {
                        return std::any_cast<rtype::engine::sparse_array<Component> &>(this->_componentsArrays[key]);
                    } else {
                        throw rtype::engine::IndexException("invalid key");
                    }
                }

                template <class Component>
                const rtype::engine::sparse_array<Component> &getComponents() const {
                    std::type_index key(typeid(Component));

                    if (this->_componentsArrays.find(key) != this->_componentsArrays.end()) {
                        return std::any_cast<rtype::engine::sparse_array<Component> &>(this->_componentsArrays.find(key));
                    } else {
                        throw rtype::engine::IndexException("invalid key");
                    }
                }

                template <typename Component>
                typename rtype::engine::sparse_array<Component>::reference_type addComponent(const rtype::engine::Entity &to, Component &&c) {
                    rtype::engine::sparse_array<Component> &array = getComponents<Component>();

                    return array.insert_at(to._id, std::forward<Component>(c));
                }

                // template <typename Component, typename ... Params>
                // typename sparse_array<Component>::reference_type emplace_component(rtype::Entity const &to, Params &&... p)
                // {
                //     rtype::sparse_array<Component> &array = getComponents<Component>();
                //     return array.emplace_at(to.e._id, std::forward<Params>(p)...);
                // }

                template <typename Component>
                void removeComponent(const rtype::engine::Entity &from) {
                    rtype::engine::sparse_array<Component> &array = getComponents<Component>();

                    array.erase(from._id);
                }

                // ----------------- SYSTEM MANAGEMENT ------------------

                template <typename... Components, typename Function>
                void addSystem(Function &&f) {
                    this->_systems.push_back([f = std::forward<Function>(f)](rtype::engine::Registry &reg) mutable {
                        f(reg, reg.getComponents<Components>()...);
                    });
                }

                void runSystems() {
                    for (std::function<void (rtype::engine::Registry &)> &system : this->_systems) {
                        system(*this);
                    }
                }

                // ------------------ ENTITY MANAGEMENT -----------------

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

                rtype::engine::Entity entityFromIndex(size_t idx) {
                    return rtype::engine::Entity{idx};
                }

                void killEntity(const rtype::engine::Entity &e) {
                    for (std::pair<const std::type_index, rtype::engine::Registry::erase_function> &pair : this->_eraseFunctions) {
                        pair.second(*this, e);
                    }
                    this->_deadEntities.insert(e._id);
                }

            private :
                std::unordered_map<std::type_index, std::any> _componentsArrays;
                std::unordered_map<std::type_index, erase_function> _eraseFunctions;
                std::vector<std::function<void(Registry&)>> _systems;
                size_t _nextId = 0;
                std::unordered_set<size_t> _deadEntities;
        };
    }
}

#endif /* !REGISTRY_HPP_ */
