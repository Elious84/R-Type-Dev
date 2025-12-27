/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Zipper - Iterator adaptor for parallel iteration over multiple containers
*/

#pragma once

#include <tuple>
#include <utility>
#include <iterator>
#include <algorithm>

namespace rtype {

/**
 * @brief Forward declaration of zipper class
 */
template <class... Containers>
class Zipper;

/**
 * @brief Zipper iterator - iterates over multiple containers simultaneously
 *
 * This iterator only visits positions where all containers have valid values.
 * It skips positions where any container has std::nullopt.
 *
 * Works with sparse_array, hybrid_array, and any container whose iterators
 * dereference to std::optional<T>&.
 *
 * @tparam Containers Variadic template of container types to iterate over
 */
template <class... Containers>
class zipper_iterator {
    /**
     * @brief Type alias for container iterator type
     * @tparam Container The container type
     */
    template <class Container>
    using iterator_t = decltype(std::declval<Container&>().begin());

    /**
     * @brief Type alias for iterator reference type
     * @tparam Container The container type
     */
    template <class Container>
    using it_reference_t = typename iterator_t<Container>::reference;

public:
    // Iterator traits (required for LegacyInputIterator)
    using value_type = std::tuple<decltype(std::declval<it_reference_t<Containers>>().value())&...>;
    using reference = value_type;
    using pointer = void;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;
    using iterator_tuple = std::tuple<iterator_t<Containers>...>;

    /**
     * @brief Only zipper can construct this iterator
     */
    friend class rtype::Zipper<Containers...>;

private:
    /**
     * @brief Construct a zipper iterator at the beginning
     *
     * Automatically skips to the first valid position where all components are present.
     *
     * @param it_tuple Tuple of begin iterators for all containers
     * @param end_tuple Tuple of end iterators for all containers
     * @param max Maximum size across all containers
     */
    zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(0) {
        // If already at end or no valid position, set to end immediately
        if (any_at_end(_seq) || _max == 0) {
            _idx = _max;
            return;
        }
        // Skip to first valid position where all components are present
        if (!all_set(_seq)) {
            ++(*this);
        }
    }

    /**
     * @brief Constructor for end iterator - sets _idx to max without checking
     *
     * @param it_tuple Tuple of end iterators for all containers
     * @param end_tuple Tuple of end iterators for all containers
     * @param max Maximum size across all containers
     * @param is_end Unused parameter to distinguish this constructor
     */
    zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max, bool /*is_end*/)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(max) {}

public:
    /**
     * @brief Copy constructor
     * @param z Iterator to copy from
     */
    zipper_iterator(zipper_iterator const& z) = default;

    /**
     * @brief Pre-increment operator (++it)
     *
     * Advances the iterator to the next valid position where all components are present.
     *
     * @return Reference to this iterator after increment
     */
    zipper_iterator& operator++() {
        incr_all(_seq);
        return *this;
    }

    /**
     * @brief Post-increment operator (it++)
     *
     * @return Copy of iterator before increment
     */
    zipper_iterator operator++(int) {
        zipper_iterator tmp = *this;
        ++(*this);
        return tmp;
    }

    /**
     * @brief Dereference operator (*it)
     *
     * @return Tuple of references to component values at current position
     */
    value_type operator*() {
        // Safety check: don't dereference if at end
        if (_idx >= _max || any_at_end(_seq)) {
            throw std::runtime_error("Attempted to dereference end iterator");
        }
        return to_value(_seq);
    }

    /**
     * @brief Arrow operator (it->)
     *
     * @return Tuple of references to component values at current position
     */
    value_type operator->() {
        return to_value(_seq);
    }

    /**
     * @brief Equality comparison operator
     *
     * @param lhs Left-hand side iterator
     * @param rhs Right-hand side iterator
     * @return true if iterators point to the same position
     */
    friend bool operator==(zipper_iterator const& lhs, zipper_iterator const& rhs) {
        return lhs._idx == rhs._idx;
    }

    /**
     * @brief Inequality comparison operator
     *
     * @param lhs Left-hand side iterator
     * @param rhs Right-hand side iterator
     * @return true if iterators point to different positions
     */
    friend bool operator!=(zipper_iterator const& lhs, zipper_iterator const& rhs) {
        return !(lhs == rhs);
    }

private:
    /**
     * @brief Increment all iterators and skip to next valid position
     *
     * Advances all iterators simultaneously and skips positions where any component is missing.
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     */
    template <size_t... Is>
    void incr_all(std::index_sequence<Is...>) {
        // Increment index
        ++_idx;

        // Increment all iterators, but stop if any reaches its end
        (++std::get<Is>(_current), ...);
        if (any_at_end(_seq)) {
            _idx = _max;  // Signal we're done
            return;
        }

        // Skip positions where any component is missing
        while (_idx < _max && !all_set(_seq)) {
            ++_idx;
            (++std::get<Is>(_current), ...);
            if (any_at_end(_seq)) {
                _idx = _max;  // Signal we're done
                return;
            }
        }
    }

    /**
     * @brief Check if any iterator has reached its end
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     * @return true if any iterator is at its end
     */
    template <size_t... Is>
    bool any_at_end(std::index_sequence<Is...>) {
        return ((std::get<Is>(_current) == std::get<Is>(_end)) || ...);
    }

    /**
     * @brief Check if all optionals are set at current position
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     * @return true if all components have values at current position
     */
    template <size_t... Is>
    bool all_set(std::index_sequence<Is...>) {
        // First check that no iterator is at its end, then check has_value()
        return ((std::get<Is>(_current) != std::get<Is>(_end) && std::get<Is>(_current)->has_value()) && ...);
    }

    /**
     * @brief Create tuple of references to component values
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     * @return Tuple of references to component values at current position
     */
    template <size_t... Is>
    value_type to_value(std::index_sequence<Is...>) {
        return std::tie(std::get<Is>(_current)->value()...);
    }

private:
    iterator_tuple _current;
    iterator_tuple _end;
    size_t _max;
    size_t _idx;
    static constexpr std::index_sequence_for<Containers...> _seq{};
};

/**
 * @brief Zipper container adaptor - provides begin/end for range-based for
 *
 * Allows parallel iteration over multiple containers using range-based for loops.
 * Only visits positions where all containers have valid values.
 *
 * Example usage:
 * @code
 * for (auto&& [comp1, comp2] : zipper(container1, container2)) {
 *     // Process comp1 and comp2
 * }
 * @endcode
 *
 * @tparam Containers Variadic template of container types
 */
template <class... Containers>
class Zipper {
public:
    using iterator = zipper_iterator<Containers...>;
    using iterator_tuple = typename iterator::iterator_tuple;

    /**
     * @brief Construct a zipper from multiple containers
     *
     * @param cs References to containers to iterate over in parallel
     */
    Zipper(Containers&... cs)
        : _begin(std::make_tuple(cs.begin()...)),
          _end(_compute_end(cs...)),
          _size(_compute_size(cs...)) {}

    /**
     * @brief Get iterator to the beginning
     *
     * @return Iterator to first valid position where all components are present
     */
    iterator begin() {
        return iterator(_begin, _end, _size);
    }

    /**
     * @brief Get iterator to the end
     *
     * @return Iterator to position past the last valid element
     */
    iterator end() {
        return iterator(_end, _end, _size, true); // true = is_end
    }

private:
    /**
     * @brief Compute maximum size across all containers
     *
     * @param containers References to all containers
     * @return Maximum size among all containers
     */
    static size_t _compute_size(Containers&... containers) {
        return std::max({containers.size()...});
    }

    /**
     * @brief Compute end iterator tuple
     *
     * @param containers References to all containers
     * @return Tuple of end iterators for all containers
     */
    static iterator_tuple _compute_end(Containers&... containers) {
        return std::make_tuple(containers.end()...);
    }

private:
    iterator_tuple _begin;
    iterator_tuple _end;
    size_t _size;
};

/**
 * @brief Indexed zipper iterator - includes entity index in the tuple
 *
 * Similar to zipper_iterator but includes the current index as the first element
 * of the returned tuple.
 *
 * @tparam Containers Variadic template of container types to iterate over
 */
template <class... Containers>
class IndexedZipperIterator {
    /**
     * @brief Type alias for container iterator type
     * @tparam Container The container type
     */
    template <class Container>
    using iterator_t = decltype(std::declval<Container&>().begin());

    /**
     * @brief Type alias for iterator reference type
     * @tparam Container The container type
     */
    template <class Container>
    using it_reference_t = typename iterator_t<Container>::reference;

public:
    using value_type = std::tuple<size_t, decltype(std::declval<it_reference_t<Containers>>().value())&...>;
    using reference = value_type;
    using pointer = void;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;
    using iterator_tuple = std::tuple<iterator_t<Containers>...>;

    /**
     * @brief Only IndexedZipper can construct this iterator
     */
    template <class...>
    friend class IndexedZipper;

private:
    /**
     * @brief Construct an indexed zipper iterator at the beginning
     *
     * @param it_tuple Tuple of begin iterators for all containers
     * @param end_tuple Tuple of end iterators for all containers
     * @param max Maximum size across all containers
     */
    IndexedZipperIterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(0) {
        // If already at end or no valid position, set to end immediately
        if (any_at_end(_seq) || _max == 0) {
            _idx = _max;
            return;
        }
        if (!all_set(_seq)) {
            ++(*this);
        }
    }

    /**
     * @brief Constructor for end iterator
     *
     * @param it_tuple Tuple of end iterators for all containers
     * @param end_tuple Tuple of end iterators for all containers
     * @param max Maximum size across all containers
     * @param is_end Unused parameter to distinguish this constructor
     */
    IndexedZipperIterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max, bool /*is_end*/)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(max) {}

public:
    /**
     * @brief Copy constructor
     * @param z Iterator to copy from
     */
    IndexedZipperIterator(IndexedZipperIterator const& z) = default;

    /**
     * @brief Pre-increment operator (++it)
     *
     * @return Reference to this iterator after increment
     */
    IndexedZipperIterator& operator++() {
        incr_all(_seq);
        return *this;
    }

    /**
     * @brief Post-increment operator (it++)
     *
     * @return Copy of iterator before increment
     */
    IndexedZipperIterator operator++(int) {
        IndexedZipperIterator tmp = *this;
        ++(*this);
        return tmp;
    }

    /**
     * @brief Dereference operator (*it)
     *
     * @return Tuple with index as first element, followed by component references
     */
    value_type operator*() {
        return to_value(_seq);
    }

    /**
     * @brief Arrow operator (it->)
     *
     * @return Tuple with index as first element, followed by component references
     */
    value_type operator->() {
        return to_value(_seq);
    }

    /**
     * @brief Equality comparison operator
     *
     * @param lhs Left-hand side iterator
     * @param rhs Right-hand side iterator
     * @return true if iterators point to the same position
     */
    friend bool operator==(IndexedZipperIterator const& lhs, IndexedZipperIterator const& rhs) {
        return lhs._idx == rhs._idx;
    }

    /**
     * @brief Inequality comparison operator
     *
     * @param lhs Left-hand side iterator
     * @param rhs Right-hand side iterator
     * @return true if iterators point to different positions
     */
    friend bool operator!=(IndexedZipperIterator const& lhs, IndexedZipperIterator const& rhs) {
        return !(lhs == rhs);
    }

private:
    /**
     * @brief Increment all iterators and skip to next valid position
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     */
    template <size_t... Is>
    void incr_all(std::index_sequence<Is...>) {
        ++_idx;
        (++std::get<Is>(_current), ...);
        if (any_at_end(_seq)) {
            _idx = _max;
            return;
        }

        while (_idx < _max && !all_set(_seq)) {
            ++_idx;
            (++std::get<Is>(_current), ...);
            if (any_at_end(_seq)) {
                _idx = _max;
                return;
            }
        }
    }

    /**
     * @brief Check if any iterator has reached its end
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     * @return true if any iterator is at its end
     */
    template <size_t... Is>
    bool any_at_end(std::index_sequence<Is...>) {
        return ((std::get<Is>(_current) == std::get<Is>(_end)) || ...);
    }

    /**
     * @brief Check if all optionals are set at current position
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     * @return true if all components have values at current position
     */
    template <size_t... Is>
    bool all_set(std::index_sequence<Is...>) {
        // Check that no iterator is at end before dereferencing
        return ((std::get<Is>(_current) != std::get<Is>(_end) && std::get<Is>(_current)->has_value()) && ...);
    }

    /**
     * @brief Create tuple with index and component references
     *
     * @tparam Is Index sequence for parameter pack expansion
     * @param Index sequence
     * @return Tuple with index as first element, followed by component references
     */
    template <size_t... Is>
    value_type to_value(std::index_sequence<Is...>) {
        return std::make_tuple(_idx, std::ref(std::get<Is>(_current)->value())...);
    }

private:
    iterator_tuple _current;
    iterator_tuple _end;
    size_t _max;
    size_t _idx;
    static constexpr std::index_sequence_for<Containers...> _seq{};
};

/**
 * @brief Indexed zipper container adaptor
 *
 * Similar to zipper but includes the entity index in the iteration.
 * Useful when you need to know which entity you're processing.
 *
 * Example usage:
 * @code
 * for (auto&& [idx, comp1, comp2] : IndexedZipper(container1, container2)) {
 *     // Process entity at index idx with comp1 and comp2
 * }
 * @endcode
 *
 * @tparam Containers Variadic template of container types
 */
template <class... Containers>
class IndexedZipper {
public:
    using iterator = IndexedZipperIterator<Containers...>;
    using iterator_tuple = typename iterator::iterator_tuple;

    /**
     * @brief Construct an indexed zipper from multiple containers
     *
     * @param cs References to containers to iterate over in parallel
     */
    IndexedZipper(Containers&... cs)
        : _begin(std::make_tuple(cs.begin()...)),
          _end(_compute_end(cs...)),
          _size(_compute_size(cs...)) {}

    /**
     * @brief Get iterator to the beginning
     *
     * @return Iterator to first valid position with index
     */
    iterator begin() {
        return iterator(_begin, _end, _size);
    }

    /**
     * @brief Get iterator to the end
     *
     * @return Iterator to position past the last valid element
     */
    iterator end() {
        return iterator(_end, _end, _size, true); // true = is_end
    }

private:
    /**
     * @brief Compute maximum size across all containers
     *
     * @param containers References to all containers
     * @return Maximum size among all containers
     */
    static size_t _compute_size(Containers&... containers) {
        return std::max({containers.size()...});
    }

    /**
     * @brief Compute end iterator tuple
     *
     * @param containers References to all containers
     * @return Tuple of end iterators for all containers
     */
    static iterator_tuple _compute_end(Containers&... containers) {
        return std::make_tuple(containers.end()...);
    }

private:
    iterator_tuple _begin;
    iterator_tuple _end;
    size_t _size;
};

    template <class... Containers>
    class OrZipper;

    /**
     * @brief OrZipper iterator - iterates if AT LEAST ONE container has a value
     */
    template <class... Containers>
    class or_zipper_iterator {
        template <class Container>
        using iterator_t = decltype(std::declval<Container&>().begin());

        template <class Container>
        using it_reference_t = typename iterator_t<Container>::reference;

    public:
        using value_type = std::tuple<it_reference_t<Containers>...>;
        using reference = value_type;
        using pointer = void;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;
        using iterator_tuple = std::tuple<iterator_t<Containers>...>;

        friend class rtype::OrZipper<Containers...>;

    private:
        or_zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max)
            : _current(it_tuple), _end(end_tuple), _max(max), _idx(0) {
            if (any_at_end(_seq) || _max == 0) {
                _idx = _max;
                return;
            }
            // Skip positions where ALL components are missing.
            if (!any_set(_seq)) {
                ++(*this);
            }
        }

        or_zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max, bool)
            : _current(it_tuple), _end(end_tuple), _max(max), _idx(max) {}

    public:
        or_zipper_iterator(or_zipper_iterator const& z) = default;

        or_zipper_iterator& operator++() {
            incr_all(_seq);
            return *this;
        }

        or_zipper_iterator operator++(int) {
            or_zipper_iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        // Return optionals tuple.
        value_type operator*() {
            if (_idx >= _max || any_at_end(_seq)) {
                throw std::runtime_error("Attempted to dereference end iterator");
            }
            return to_value(_seq);
        }

        value_type operator->() {
            return to_value(_seq);
        }

        friend bool operator==(or_zipper_iterator const& lhs, or_zipper_iterator const& rhs) {
            return lhs._idx == rhs._idx;
        }

        friend bool operator!=(or_zipper_iterator const& lhs, or_zipper_iterator const& rhs) {
            return !(lhs == rhs);
        }

    private:
        template <size_t... Is>
        void incr_all(std::index_sequence<Is...>) {
            ++_idx;
            (++std::get<Is>(_current), ...);

            if (any_at_end(_seq)) {
                _idx = _max;
                return;
            }

            // Skip while no component is present.
            while (_idx < _max && !any_set(_seq)) {
                ++_idx;
                (++std::get<Is>(_current), ...);
                if (any_at_end(_seq)) {
                    _idx = _max;
                    return;
                }
            }
        }

        template <size_t... Is>
        bool any_at_end(std::index_sequence<Is...>) {
            return ((std::get<Is>(_current) == std::get<Is>(_end)) || ...);
        }

        /**
         * @brief Check if at least one component is present
         */
        template <size_t... Is>
        bool any_set(std::index_sequence<Is...>) {
            return ((std::get<Is>(_current) != std::get<Is>(_end) && std::get<Is>(_current)->has_value()) || ...);
        }

        template <size_t... Is>
        value_type to_value(std::index_sequence<Is...>) {
            return std::forward_as_tuple(*std::get<Is>(_current)...);
        }

    private:
        iterator_tuple _current;
        iterator_tuple _end;
        size_t _max;
        size_t _idx;
        static constexpr std::index_sequence_for<Containers...> _seq{};
    };

    /**
     * @brief OrZipper - Iteration with OR logic
     */
    template <class... Containers>
    class OrZipper {
    public:
        using iterator = or_zipper_iterator<Containers...>;
        using iterator_tuple = typename iterator::iterator_tuple;

        OrZipper(Containers&... cs)
            : _begin(std::make_tuple(cs.begin()...)),
            _end(_compute_end(cs...)),
            _size(_compute_size(cs...)) {}

        iterator begin() { return iterator(_begin, _end, _size); }
        iterator end() { return iterator(_end, _end, _size, true); }

    private:
        static size_t _compute_size(Containers&... containers) {
            return std::max({containers.size()...});
        }

        static iterator_tuple _compute_end(Containers&... containers) {
            return std::make_tuple(containers.end()...);
        }

        iterator_tuple _begin;
        iterator_tuple _end;
        size_t _size;
    };

    template <class... Containers>
    class IndexedOrZipper;

    /**
     * @brief Indexed OrZipper iterator - iterates with index if AT LEAST ONE container has a value
     */
    template <class... Containers>
    class indexed_or_zipper_iterator {
        template <class Container>
        using iterator_t = decltype(std::declval<Container&>().begin());

        template <class Container>
        using it_reference_t = typename iterator_t<Container>::reference;

    public:
        // Tuple : [Index, RefContainer1, RefContainer2...]
        using value_type = std::tuple<size_t, it_reference_t<Containers>...>;
        using reference = value_type;
        using pointer = void;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::input_iterator_tag;
        using iterator_tuple = std::tuple<iterator_t<Containers>...>;

        friend class rtype::IndexedOrZipper<Containers...>;

    private:
        indexed_or_zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max)
            : _current(it_tuple), _end(end_tuple), _max(max), _idx(0) {
            if (any_at_end(_seq) || _max == 0) {
                _idx = _max;
                return;
            }
            if (!any_set(_seq)) {
                ++(*this);
            }
        }

        indexed_or_zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max, bool)
            : _current(it_tuple), _end(end_tuple), _max(max), _idx(max) {}

    public:
        indexed_or_zipper_iterator(indexed_or_zipper_iterator const& z) = default;

        indexed_or_zipper_iterator& operator++() {
            incr_all(_seq);
            return *this;
        }

        indexed_or_zipper_iterator operator++(int) {
            indexed_or_zipper_iterator tmp = *this;
            ++(*this);
            return tmp;
        }

        value_type operator*() {
            if (_idx >= _max || any_at_end(_seq)) {
                throw std::runtime_error("Attempted to dereference end iterator");
            }
            return to_value(_seq);
        }

        value_type operator->() {
            return to_value(_seq);
        }

        friend bool operator==(indexed_or_zipper_iterator const& lhs, indexed_or_zipper_iterator const& rhs) {
            return lhs._idx == rhs._idx;
        }

        friend bool operator!=(indexed_or_zipper_iterator const& lhs, indexed_or_zipper_iterator const& rhs) {
            return !(lhs == rhs);
        }

    private:
        template <size_t... Is>
        void incr_all(std::index_sequence<Is...>) {
            ++_idx;
            (++std::get<Is>(_current), ...);

            if (any_at_end(_seq)) {
                _idx = _max;
                return;
            }

            while (_idx < _max && !any_set(_seq)) {
                ++_idx;
                (++std::get<Is>(_current), ...);
                if (any_at_end(_seq)) {
                    _idx = _max;
                    return;
                }
            }
        }

        template <size_t... Is>
        bool any_at_end(std::index_sequence<Is...>) {
            return ((std::get<Is>(_current) == std::get<Is>(_end)) || ...);
        }

        template <size_t... Is>
        bool any_set(std::index_sequence<Is...>) {
            return ((std::get<Is>(_current) != std::get<Is>(_end) && std::get<Is>(_current)->has_value()) || ...);
        }

        template <size_t... Is>
        value_type to_value(std::index_sequence<Is...>) {
            // Tuple construction -> index + optionnals
            return std::forward_as_tuple(_idx, *std::get<Is>(_current)...);
        }

    private:
        iterator_tuple _current;
        iterator_tuple _end;
        size_t _max;
        size_t _idx;
        static constexpr std::index_sequence_for<Containers...> _seq{};
    };

    /**
     * @brief IndexedOrZipper container adaptor
     */
    template <class... Containers>
    class IndexedOrZipper {
    public:
        using iterator = indexed_or_zipper_iterator<Containers...>;
        using iterator_tuple = typename iterator::iterator_tuple;

        IndexedOrZipper(Containers&... cs)
            : _begin(std::make_tuple(cs.begin()...)),
            _end(_compute_end(cs...)),
            _size(_compute_size(cs...)) {}

        iterator begin() { return iterator(_begin, _end, _size); }
        iterator end() { return iterator(_end, _end, _size, true); }

    private:
        static size_t _compute_size(Containers&... containers) {
            return std::max({containers.size()...});
        }

        static iterator_tuple _compute_end(Containers&... containers) {
            return std::make_tuple(containers.end()...);
        }

        iterator_tuple _begin;
        iterator_tuple _end;
        size_t _size;
    };
} // namespace containers
