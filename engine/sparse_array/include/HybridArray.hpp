#pragma once

#include <vector>
#include <optional>
#include <variant>
#include <algorithm>
#include <stdexcept>

namespace containers {

/**
 * @brief Hybrid storage that can use either sparse or packed representation
 *
 * - Sparse mode: std::vector<std::optional<Component>> (fast O(1) access by entity ID)
 * - Packed mode: two vectors - entity IDs + components (memory efficient for sparse data)
 *
 * The storage can dynamically switch between modes based on density threshold.
 */
template <typename Component>
class hybrid_array {
public:
    using value_type = Component;
    using reference_type = std::optional<Component>&;
    using const_reference_type = std::optional<Component> const&;
    using container_type = std::vector<std::optional<Component>>;
    using size_type = typename container_type::size_type;
    using iterator = typename container_type::iterator;
    using const_iterator = typename container_type::const_iterator;

private:
    // Sparse storage: direct indexing by entity ID
    struct SparseStorage {
        std::vector<std::optional<Component>> data;
    };

    // Packed storage: parallel arrays of entity IDs and components
    struct PackedStorage {
        std::vector<size_type> entities;  // Entity IDs
        std::vector<Component> components; // Corresponding components
    };

    // Type-safe union of storage modes
    std::variant<SparseStorage, PackedStorage> _storage;

    // Density threshold for switching between modes (0.0 to 1.0)
    static constexpr float DENSITY_THRESHOLD = 0.3f;

public:
    /**
     * @brief Default constructor - initializes with sparse storage mode
     */
    hybrid_array() : _storage(SparseStorage{}) {}

    /**
     * @brief Check if using sparse storage mode
     * @return true if in sparse mode, false otherwise
     */
    bool is_sparse() const {
        return std::holds_alternative<SparseStorage>(_storage);
    }

    /**
     * @brief Check if using packed storage mode
     * @return true if in packed mode, false otherwise
     */
    bool is_packed() const {
        return std::holds_alternative<PackedStorage>(_storage);
    }

    /**
     * @brief Get current density (ratio of filled slots to total capacity)
     * @return Density value between 0.0 and 1.0
     */
    float density() const {
        return std::visit([](auto&& storage) -> float {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                if (storage.data.empty()) return 0.0f;
                size_t count = 0;
                for (const auto& opt : storage.data) {
                    if (opt.has_value()) ++count;
                }
                return static_cast<float>(count) / storage.data.size();
            } else {
                return storage.entities.empty() ? 0.0f : 1.0f; // Packed is always "dense"
            }
        }, _storage);
    }

    /**
     * @brief Access element at position (non-const)
     * @param pos Position/entity ID to access
     * @return Reference to optional component at position
     */
    reference_type operator[](size_type pos) {
        return std::visit([pos](auto&& storage) -> reference_type {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                if (pos >= storage.data.size()) {
                    storage.data.resize(pos + 1);
                }
                return storage.data[pos];
            } else {
                // Packed storage: need to search for entity ID
                auto it = std::lower_bound(storage.entities.begin(),
                                          storage.entities.end(), pos);
                if (it != storage.entities.end() && *it == pos) {
                    size_t idx = std::distance(storage.entities.begin(), it);
                    static thread_local std::optional<Component> temp;
                    temp = storage.components[idx];
                    return temp;
                }
                static thread_local std::optional<Component> empty;
                empty.reset();
                return empty;
            }
        }, _storage);
    }

    /**
     * @brief Access element at position (const)
     * @param pos Position/entity ID to access
     * @return Const reference to optional component at position
     */
    const_reference_type operator[](size_type pos) const {
        return const_cast<hybrid_array*>(this)->operator[](pos);
    }

    /**
     * @brief Get iterator to beginning (sparse mode only)
     * @return Iterator to the first element
     * @throws std::runtime_error if in packed mode
     */
    iterator begin() {
        if (auto* sparse = std::get_if<SparseStorage>(&_storage)) {
            return sparse->data.begin();
        }
        throw std::runtime_error("Iterators not supported in packed mode - use get_at()");
    }

    /**
     * @brief Get iterator to end (sparse mode only)
     * @return Iterator to one past the last element
     * @throws std::runtime_error if in packed mode
     */
    iterator end() {
        if (auto* sparse = std::get_if<SparseStorage>(&_storage)) {
            return sparse->data.end();
        }
        throw std::runtime_error("Iterators not supported in packed mode - use get_at()");
    }

    /**
     * @brief Get const iterator to beginning (sparse mode only)
     * @return Const iterator to the first element
     * @throws std::runtime_error if in packed mode
     */
    const_iterator begin() const {
        if (auto* sparse = std::get_if<SparseStorage>(&_storage)) {
            return sparse->data.begin();
        }
        throw std::runtime_error("Iterators not supported in packed mode");
    }

    /**
     * @brief Get const iterator to end (sparse mode only)
     * @return Const iterator to one past the last element
     * @throws std::runtime_error if in packed mode
     */
    const_iterator end() const {
        if (auto* sparse = std::get_if<SparseStorage>(&_storage)) {
            return sparse->data.end();
        }
        throw std::runtime_error("Iterators not supported in packed mode");
    }

    /**
     * @brief Get const iterator to beginning
     * @return Const iterator to the first element
     */
    const_iterator cbegin() const { return begin(); }

    /**
     * @brief Get const iterator to end
     * @return Const iterator to one past the last element
     */
    const_iterator cend() const { return end(); }

    /**
     * @brief Get size (capacity in sparse mode, max entity ID + 1 in packed mode)
     * @return Size of the container
     */
    size_type size() const {
        return std::visit([](auto&& storage) -> size_type {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                return storage.data.size();
            } else {
                return storage.entities.empty() ? 0 : storage.entities.back() + 1;
            }
        }, _storage);
    }

    /**
     * @brief Get count of actual components stored (non-null entries)
     * @return Number of components currently stored
     */
    size_type count() const {
        return std::visit([](auto&& storage) -> size_type {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                size_type cnt = 0;
                for (const auto& opt : storage.data) {
                    if (opt.has_value()) ++cnt;
                }
                return cnt;
            } else {
                return storage.components.size();
            }
        }, _storage);
    }

    /**
     * @brief Insert or update component at position (copy version)
     * @param pos Position/entity ID where to insert
     * @param component Component to insert (copied)
     * @return Reference to the inserted/updated component
     */
    reference_type insert_at(size_type pos, Component const& component) {
        // Check if we should convert to packed mode
        if (is_sparse()) {
            auto& sparse = std::get<SparseStorage>(_storage);
            if (pos >= sparse.data.size()) {
                sparse.data.resize(pos + 1);
            }
            sparse.data[pos] = component;

            // Consider converting to packed if density is low
            if (sparse.data.size() > 10 && density() < DENSITY_THRESHOLD) {
                convert_to_packed();
            }

            return sparse.data[pos];
        } else {
            auto& packed = std::get<PackedStorage>(_storage);
            auto it = std::lower_bound(packed.entities.begin(),
                                      packed.entities.end(), pos);

            if (it != packed.entities.end() && *it == pos) {
                // Update existing
                size_t idx = std::distance(packed.entities.begin(), it);
                packed.components[idx] = component;
            } else {
                // Insert new
                size_t idx = std::distance(packed.entities.begin(), it);
                packed.entities.insert(it, pos);
                packed.components.insert(packed.components.begin() + idx, component);
            }

            static thread_local std::optional<Component> temp;
            temp = component;
            return temp;
        }
    }

    /**
     * @brief Insert or update component at position (move version)
     * @param pos Position/entity ID where to insert
     * @param component Component to insert (moved)
     * @return Reference to the inserted/updated component
     */
    reference_type insert_at(size_type pos, Component&& component) {
        if (is_sparse()) {
            auto& sparse = std::get<SparseStorage>(_storage);
            if (pos >= sparse.data.size()) {
                sparse.data.resize(pos + 1);
            }
            sparse.data[pos] = std::move(component);

            if (sparse.data.size() > 10 && density() < DENSITY_THRESHOLD) {
                convert_to_packed();
            }

            return sparse.data[pos];
        } else {
            auto& packed = std::get<PackedStorage>(_storage);
            auto it = std::lower_bound(packed.entities.begin(),
                                      packed.entities.end(), pos);

            if (it != packed.entities.end() && *it == pos) {
                size_t idx = std::distance(packed.entities.begin(), it);
                packed.components[idx] = std::move(component);
            } else {
                size_t idx = std::distance(packed.entities.begin(), it);
                packed.entities.insert(it, pos);
                packed.components.insert(packed.components.begin() + idx, std::move(component));
            }

            static thread_local std::optional<Component> temp;
            temp = std::move(component);
            return temp;
        }
    }

    /**
     * @brief Construct component in-place at position
     * @tparam Params Parameter types for component construction
     * @param pos Position/entity ID where to emplace
     * @param params Parameters forwarded to component constructor
     * @return Reference to the emplaced component
     */
    template <class... Params>
    reference_type emplace_at(size_type pos, Params&&... params) {
        return insert_at(pos, Component(std::forward<Params>(params)...));
    }

    /**
     * @brief Erase component at position
     * @param pos Position/entity ID to erase
     */
    void erase(size_type pos) {
        std::visit([pos](auto&& storage) {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                if (pos < storage.data.size()) {
                    storage.data[pos].reset();
                }
            } else {
                auto it = std::lower_bound(storage.entities.begin(),
                                          storage.entities.end(), pos);
                if (it != storage.entities.end() && *it == pos) {
                    size_t idx = std::distance(storage.entities.begin(), it);
                    storage.entities.erase(it);
                    storage.components.erase(storage.components.begin() + idx);
                }
            }
        }, _storage);
    }

    /**
     * @brief Get component at position (safe access)
     * @param pos Position/entity ID to access
     * @return Optional containing the component if present, nullopt otherwise
     */
    std::optional<Component> get_at(size_type pos) const {
        return std::visit([pos](auto&& storage) -> std::optional<Component> {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                if (pos < storage.data.size()) {
                    return storage.data[pos];
                }
                return std::nullopt;
            } else {
                auto it = std::lower_bound(storage.entities.begin(),
                                          storage.entities.end(), pos);
                if (it != storage.entities.end() && *it == pos) {
                    size_t idx = std::distance(storage.entities.begin(), it);
                    return storage.components[idx];
                }
                return std::nullopt;
            }
        }, _storage);
    }

    /**
     * @brief Manually convert storage to sparse mode
     * Does nothing if already in sparse mode
     */
    void convert_to_sparse() {
        if (is_sparse()) return;

        auto& packed = std::get<PackedStorage>(_storage);
        SparseStorage sparse;

        if (!packed.entities.empty()) {
            size_type max_entity = packed.entities.back();
            sparse.data.resize(max_entity + 1);

            for (size_t i = 0; i < packed.entities.size(); ++i) {
                sparse.data[packed.entities[i]] = std::move(packed.components[i]);
            }
        }

        _storage = std::move(sparse);
    }

    /**
     * @brief Manually convert storage to packed mode
     * Does nothing if already in packed mode
     */
    void convert_to_packed() {
        if (is_packed()) return;

        auto& sparse = std::get<SparseStorage>(_storage);
        PackedStorage packed;

        for (size_t i = 0; i < sparse.data.size(); ++i) {
            if (sparse.data[i].has_value()) {
                packed.entities.push_back(i);
                packed.components.push_back(std::move(*sparse.data[i]));
            }
        }

        _storage = std::move(packed);
    }

    /**
     * @brief Iterate over all (entity_id, component) pairs
     * @tparam Func Functor type taking (size_type entity_id, Component& component)
     * @param func Callback function called for each component
     */
    template <typename Func>
    void for_each(Func&& func) {
        std::visit([&func](auto&& storage) {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                for (size_t i = 0; i < storage.data.size(); ++i) {
                    if (storage.data[i].has_value()) {
                        func(i, *storage.data[i]);
                    }
                }
            } else {
                for (size_t i = 0; i < storage.entities.size(); ++i) {
                    func(storage.entities[i], storage.components[i]);
                }
            }
        }, _storage);
    }

    /**
     * @brief Iterate over all (entity_id, component) pairs (const version)
     * @tparam Func Functor type taking (size_type entity_id, const Component& component)
     * @param func Callback function called for each component
     */
    template <typename Func>
    void for_each(Func&& func) const {
        std::visit([&func](auto&& storage) {
            using T = std::decay_t<decltype(storage)>;
            if constexpr (std::is_same_v<T, SparseStorage>) {
                for (size_t i = 0; i < storage.data.size(); ++i) {
                    if (storage.data[i].has_value()) {
                        func(i, *storage.data[i]);
                    }
                }
            } else {
                for (size_t i = 0; i < storage.entities.size(); ++i) {
                    func(storage.entities[i], storage.components[i]);
                }
            }
        }, _storage);
    }
};

} // namespace containers
