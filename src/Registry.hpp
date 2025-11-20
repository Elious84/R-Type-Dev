/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registry
*/

#include "SparseArray.hpp"

namespace rtype {
    class registry {
        public :
            template <class Component >
            rtype::sparse_array<Component> &register_component() {
                std::type_index key(typeid(Component));

                if (this->_components_arrays.find(key) == this->_components_arrays.end()) {
                    this->_components_arrays[key] = sparse_array<Component>{};
                }
                return std::any_cast<sparse_array<Component>&>(this->_components_arrays[key]);
            }

            template <class Component>
            rtype::sparse_array<Component> &get_components()
            {
                std::type_index key(typeid(Component));

                if (this->_components_arrays.find(key) != this->_components_arrays.end())
                    return std::any_cast<sparse_array<Component>&>(this->_components_arrays[key]);
                else
                    throw IndexException("idx out of range");
            }

            template <class Component>
            rtype::sparse_array<Component> const &get_components() const
            {
                std::type_index key(typeid(Component));

                if (this->_components_arrays.find(key) != this->_components_arrays.end())
                    return std::any_cast<sparse_array<Component>&>(this->_components_arrays[key]);
                else
                    throw IndexException("idx out of range");
            }

        private :
            std::unordered_map<std::type_index, std::any> _components_arrays ;
    };
};
