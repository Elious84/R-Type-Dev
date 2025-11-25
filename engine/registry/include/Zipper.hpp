#pragma once

#include <tuple>
#include <utility>
#include <iterator>
#include <algorithm>

namespace containers {

// Forward declaration
template <class... Containers>
class zipper;

// Zipper iterator - iterates over multiple sparse_arrays simultaneously
template <class... Containers>
class zipper_iterator {
    // Type aliases for container iterators
    template <class Container>
    using iterator_t = decltype(std::declval<Container&>().begin());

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

    // Only zipper can construct this iterator
    friend class zipper<Containers...>;

private:
    zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(0) {
        // Skip to first valid position where all components are present
        if (!all_set(_seq)) {
            ++(*this);
        }
    }

    // Constructor for end iterator - sets _idx to max without checking
    zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max, bool /*is_end*/)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(max) {}

public:
    zipper_iterator(zipper_iterator const& z) = default;

    // Pre-increment: ++it
    zipper_iterator& operator++() {
        incr_all(_seq);
        return *this;
    }

    // Post-increment: it++
    zipper_iterator operator++(int) {
        zipper_iterator tmp = *this;
        ++(*this);
        return tmp;
    }

    // Dereference: *it
    value_type operator*() {
        return to_value(_seq);
    }

    // Arrow: it->
    value_type operator->() {
        return to_value(_seq);
    }

    // Equality comparison
    friend bool operator==(zipper_iterator const& lhs, zipper_iterator const& rhs) {
        return lhs._idx == rhs._idx;
    }

    // Inequality comparison
    friend bool operator!=(zipper_iterator const& lhs, zipper_iterator const& rhs) {
        return !(lhs == rhs);
    }

private:
    // Increment all iterators and skip to next valid position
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

    // Check if any iterator has reached its end
    template <size_t... Is>
    bool any_at_end(std::index_sequence<Is...>) {
        return ((std::get<Is>(_current) == std::get<Is>(_end)) || ...);
    }

    // Check if all optionals are set at current position
    template <size_t... Is>
    bool all_set(std::index_sequence<Is...>) {
        // First check that no iterator is at its end, then check has_value()
        return ((std::get<Is>(_current) != std::get<Is>(_end) && std::get<Is>(_current)->has_value()) && ...);
    }

    // Create tuple of references to component values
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

// Zipper container adaptor - provides begin/end for range-based for
template <class... Containers>
class zipper {
public:
    using iterator = zipper_iterator<Containers...>;
    using iterator_tuple = typename iterator::iterator_tuple;

    zipper(Containers&... cs)
        : _begin(std::make_tuple(cs.begin()...)),
          _end(_compute_end(cs...)),
          _size(_compute_size(cs...)) {}

    iterator begin() {
        return iterator(_begin, _end, _size);
    }

    iterator end() {
        return iterator(_end, _end, _size, true); // true = is_end
    }

private:
    // Compute maximum size across all containers
    static size_t _compute_size(Containers&... containers) {
        return std::max({containers.size()...});
    }

    // Compute end iterator tuple
    static iterator_tuple _compute_end(Containers&... containers) {
        return std::make_tuple(containers.end()...);
    }

private:
    iterator_tuple _begin;
    iterator_tuple _end;
    size_t _size;
};

// Indexed zipper iterator - includes entity index in the tuple
template <class... Containers>
class indexed_zipper_iterator {
    template <class Container>
    using iterator_t = decltype(std::declval<Container&>().begin());

    template <class Container>
    using it_reference_t = typename iterator_t<Container>::reference;

public:
    using value_type = std::tuple<size_t, decltype(std::declval<it_reference_t<Containers>>().value())&...>;
    using reference = value_type;
    using pointer = void;
    using difference_type = std::ptrdiff_t;
    using iterator_category = std::input_iterator_tag;
    using iterator_tuple = std::tuple<iterator_t<Containers>...>;

    template <class...>
    friend class indexed_zipper;

private:
    indexed_zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(0) {
        if (!all_set(_seq)) {
            ++(*this);
        }
    }

    // Constructor for end iterator
    indexed_zipper_iterator(iterator_tuple const& it_tuple, iterator_tuple const& end_tuple, size_t max, bool /*is_end*/)
        : _current(it_tuple), _end(end_tuple), _max(max), _idx(max) {}

public:
    indexed_zipper_iterator(indexed_zipper_iterator const& z) = default;

    indexed_zipper_iterator& operator++() {
        incr_all(_seq);
        return *this;
    }

    indexed_zipper_iterator operator++(int) {
        indexed_zipper_iterator tmp = *this;
        ++(*this);
        return tmp;
    }

    value_type operator*() {
        return to_value(_seq);
    }

    value_type operator->() {
        return to_value(_seq);
    }

    friend bool operator==(indexed_zipper_iterator const& lhs, indexed_zipper_iterator const& rhs) {
        return lhs._idx == rhs._idx;
    }

    friend bool operator!=(indexed_zipper_iterator const& lhs, indexed_zipper_iterator const& rhs) {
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

        while (_idx < _max && !all_set(_seq)) {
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
    bool all_set(std::index_sequence<Is...>) {
        // Check that no iterator is at end before dereferencing
        return ((std::get<Is>(_current) != std::get<Is>(_end) && std::get<Is>(_current)->has_value()) && ...);
    }

    // Include index in the returned tuple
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

// Indexed zipper container adaptor
template <class... Containers>
class indexed_zipper {
public:
    using iterator = indexed_zipper_iterator<Containers...>;
    using iterator_tuple = typename iterator::iterator_tuple;

    indexed_zipper(Containers&... cs)
        : _begin(std::make_tuple(cs.begin()...)),
          _end(_compute_end(cs...)),
          _size(_compute_size(cs...)) {}

    iterator begin() {
        return iterator(_begin, _end, _size);
    }

    iterator end() {
        return iterator(_end, _end, _size, true); // true = is_end
    }

private:
    static size_t _compute_size(Containers&... containers) {
        return std::max({containers.size()...});
    }

    static iterator_tuple _compute_end(Containers&... containers) {
        return std::make_tuple(containers.end()...);
    }

private:
    iterator_tuple _begin;
    iterator_tuple _end;
    size_t _size;
};

} // namespace containers
