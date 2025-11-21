/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registry
*/

#include "SparseArray.hpp"
#include "Entity.hpp"

namespace rtype {
    class Registry {
        public :
            using erase_function = std::function<void(rtype::Registry&, const rtype::Entity &)>;

            template <class Component>
            rtype::sparse_array<Component> &register_component() {
                std::type_index key(typeid(Component));

                if (this->_components_arrays.find(key) == this->_components_arrays.end())
                    this->_components_arrays[key] = sparse_array<Component>{};
                this->_erase_functions[key] = [](rtype::Registry &reg, const rtype::Entity &e) {
                    reg.get_components<Component>().erase(e._id);
                };
                return std::any_cast<sparse_array<Component>&>(this->_components_arrays[key]);
            }

            template <class Component>
            rtype::sparse_array<Component> &get_components()
            {
                std::type_index key(typeid(Component));

                if (this->_components_arrays.find(key) != this->_components_arrays.end())
                    return std::any_cast<sparse_array<Component>&>(this->_components_arrays[key]);
                else
                    throw IndexException("invalid key");
            }

            template <class Component>
            const rtype::sparse_array<Component> &get_components() const
            {
                std::type_index key(typeid(Component));

                if (this->_components_arrays.find(key) != this->_components_arrays.end())
                    return std::any_cast<sparse_array<Component>&>(this->_components_arrays.find(key));
                else
                    throw IndexException("invalid key");
            }

            // ------------------ ENTITY MANAGEMENT -----------------

            rtype::Entity spawn_entity()
            {
                std::size_t id;
                std::unordered_set<std::size_t>::iterator it;

                if (!this->_dead_entities.empty()) {
                    it = this->_dead_entities.begin();
                    id = *it;
                    this->_dead_entities.erase(it);
                    return rtype::Entity{id};
                }
                return rtype::Entity{this->_next_id++};
            }

            rtype::Entity entity_from_index(std::size_t idx)
            {
                return rtype::Entity{idx};
            }

            void kill_entity(const rtype::Entity &e)
            {
                for (std::pair<const std::type_index, rtype::Registry::erase_function> &pair : this->_erase_functions)
                    pair.second(*this, e);
                this->_dead_entities.insert(e._id);
            }

            // ----------------- COMPONENT MANAGEMENT ---------------

            template <typename Component>
            typename sparse_array<Component>::reference_type add_component(const rtype::Entity &to, Component &&c)
            {
                rtype::sparse_array<Component> &array = get_components<Component>();
                return array.insert_at(to._id, std::forward<Component>(c));
            }

            // template <typename Component, typename ... Params>
            // typename sparse_array<Component>::reference_type emplace_component(rtype::Entity const &to, Params &&... p)
            // {
            //     rtype::sparse_array<Component> &array = get_components<Component>();
            //     return array.emplace_at(to.e._id, std::forward<Params>(p)...);
            // }

            template <typename Component>
            void remove_component(const rtype::Entity &from)
            {
                rtype::sparse_array<Component> &array = get_components<Component>();
                array.erase(from._id);
            };

            // ----------------- SYSTEM MANAGEMENT ------------------

            template <typename... Components, typename Function>
            void add_system(Function &&f)
            {
                this->_systems.push_back([f = std::forward<Function>(f)](Registry &reg) mutable {
                    f(reg, reg.get_components<Components>()...);
                });
            }

            void run_systems()
            {
                for (std::function<void (rtype::Registry &)> &system : this->_systems) {
                    system(*this);
                }
            }

        private :
            std::unordered_map<std::type_index, std::any> _components_arrays;
            std::unordered_map<std::type_index, erase_function> _erase_functions;
            std::vector<std::function<void(Registry&)>> _systems;

            std::size_t _next_id = 0;
            std::unordered_set<std::size_t> _dead_entities;
    };
};
