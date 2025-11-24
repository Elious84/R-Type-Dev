/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sparse_array
*/

#ifndef SPARSEARRAY_HPP_
#define SPARSEARRAY_HPP_

#include "Exceptions.hpp"
#include "External.hpp"

namespace rtype {
    namespace engine {
        /**
        * @brief Sparse array container for ECS components.
        *
        * The `sparse_array` template class is a simple container used
        * in an Entity-Component-System (ECS) to store components
        * efficiently while allowing "holes" (missing components).
        * Each element is stored as a `std::optional<Component>`, so
        * unassigned slots are represented as `std::nullopt`.
        *
        * @tparam Component The type of component to store.
        *
        * @note Accessing an out-of-bounds index throws an `IndexException`.
        * @note The class provides methods to insert, erase, and iterate
        *       over components, while keeping track of their indices.
        *
        * Usage example:
        * @code
        * sparse_array<Velocity> velocities;
        * velocities.insert_at(0, Velocity{1.0f, 0.0f});
        * auto &v = velocities[0];
        * velocities.erase(0);
        * @endcode
        */
        template <typename Component>
        class sparse_array {
            public:
                using value_type = std::optional<Component>;
                using reference_type = value_type &;
                using const_reference_type = const value_type &;
                using container_t = std::vector<value_type>;
                using size_type = typename container_t::size_type;
                using iterator = typename container_t::iterator;
                using const_iterator = typename container_t::const_iterator;

            public:
                /**
                 * @brief Construct a new sparse array object
                 *
                 */
                sparse_array() = default;
                /**
                 * @brief Construct a new sparse array object
                 *
                 * @param obj The sparse array to copy from.
                 */
                sparse_array(const sparse_array &obj) = default;
                /**
                 * @brief Construct a new sparse array object
                 *
                 * @param obj The sparse array to move from.
                 */
                sparse_array(sparse_array &&obj) noexcept:
                    _data(std::move(obj._data)) {
                };
                /**
                 * @brief Destroy the sparse array object
                 *
                 */
                ~sparse_array() = default;

                sparse_array &operator=(const sparse_array &obj) {
                    this->_data = obj._data;
                    return *this;
                };

                /**
                * @brief Move assignment operator.
                */
                sparse_array &operator=(sparse_array &&obj) noexcept {
                    this->_data = std::move(obj._data);
                    return *this;
                };

                /**
                * @brief Access element at given index.
                *
                * @param idx Index of the element.
                * @return reference_type Reference to the element.
                * @throws IndexException if idx is out of range.
                */
                reference_type operator[](size_t idx) {
                    if (idx >= this->_data.size()) {
                        throw IndexException("idx out of range");
                    }
                    return this->_data[idx];
                };

                /**
                * @brief Const access to element at given index.
                *
                * @param idx Index of the element.
                * @return const_reference_type Const reference to the element.
                * @throws IndexException if idx is out of range.
                */
                const_reference_type operator[](size_t idx) const {
                    if (idx >= this->_data.size()) {
                        throw IndexException("idx out of range");
                    }
                    return this->_data[idx];
                };

                /**
                * @brief Returns iterator to beginning.
                */
                iterator begin() { return this->_data.begin(); }

                /**
                * @brief Returns const iterator to beginning.
                */
                const_iterator begin() const { return this->_data.begin(); }

                /**
                * @brief Returns const iterator to beginning.
                */
                const_iterator cbegin() const { return this->_data.cbegin(); }

                /**
                * @brief Returns iterator to end.
                */
                iterator end() { return this->_data.end(); }

                /**
                * @brief Returns const iterator to end.
                */
                const_iterator end() const { return this->_data.end(); }

                /**
                * @brief Returns const iterator to end.
                */
                const_iterator cend() const { return this->_data.cend(); }

                /**
                * @brief Returns the number of elements in the array.
                */
                size_type size() const { return this->_data.size(); }

                /**
                * @brief Inserts a component at the given position (copy version).
                *
                * @param pos Position where the component is inserted.
                * @param obj Component to insert.
                * @return reference_type Reference to the inserted component.
                */
                reference_type insert_at(size_type pos, const Component &obj) {
                    if (pos >= this->_data.size()) {
                        this->_data.resize(pos + 1, std::nullopt);
                    }
                    this->_data[pos].reset();
                    this->_data[pos] = obj;
                    return this->_data[pos];
                };

                /**
                * @brief Inserts a component at the given position (move version).
                *
                * @param pos Position where the component is inserted.
                * @param obj Component to insert (rvalue).
                * @return reference_type Reference to the inserted component.
                */
                reference_type insert_at(size_type pos, Component &&obj) {
                    if (pos >= this->_data.size()) {
                        this->_data.resize(pos + 1, std::nullopt);
                    }
                    this->_data[pos].reset();
                    this->_data[pos] = std::move(obj);
                    return this->_data[pos];
                };

                /**
                * @brief Erases the component at the given position.
                *
                * @param pos Position of the component to erase.
                * @throws IndexException if pos is out of range.
                */
                void erase(size_type pos) {
                    if (pos >= this->_data.size()) {
                        throw IndexException("pos out of range");
                    }
                    this->_data[pos].reset();
                    this->_data[pos] = std::nullopt;
                };

                /**
                * @brief Returns the index of a given value_type reference.
                *
                * @param obj Reference to the element.
                * @return size_type Index of the element.
                * @throws ParameterException if obj is not found.
                */
                size_type get_index(const value_type &obj) const {
                    for (size_type i = 0; i < this->_data.size(); i++) {
                        if (std::addressof(this->_data[i]) == std::addressof(obj)) {
                            return i;
                        }
                    }
                    throw ParameterException("obj not found");
                };


            private:
                container_t _data;
        };
    };
}

#endif /* !SPARSEARRAY_HPP_ */
