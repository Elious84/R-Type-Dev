/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityManagement
*/

#include "Registry.hpp"

rtype::engine::Entity rtype::engine::Registry::spawnEntity() {
    size_t id;
    std::unordered_set<size_t>::iterator it;

    if (!this->_deadEntities.empty()) {
        it = this->_deadEntities.begin();
        id = *it;
        this->_deadEntities.erase(it);
        this->_liveEntities.push_back(id);
        return rtype::engine::Entity{id};
    }
    this->_nextId++;
    this->_liveEntities.push_back(this->_nextId);
    return rtype::engine::Entity{this->_nextId};
}

rtype::engine::Entity rtype::engine::Registry::entityFromIndex(size_t idx) {
    return rtype::engine::Entity{idx};
}

void rtype::engine::Registry::clearEntities() {
    if (this->_nextId <= 0)
        return;
    for (size_t entity = 0 ; entity < this->_nextId - 1 ; entity++) {
        this->killEntity(entity);
    }
}

const rtype::utils::FastVector<size_t> &rtype::engine::Registry::getLiveEntities()
{
    return this->_liveEntities;
}

void rtype::engine::Registry::killEntity(const rtype::engine::Entity &e) {
    for (std::pair<const std::type_index, reg::erase_function> &pair : this->_eraseFunctions) {
        pair.second(*this, e);
    }
    this->_liveEntities.erase(e._id);
    this->_deadEntities.insert(e._id);
    this->_recentlyDestroyedEntities.push(e._id);
}

void rtype::engine::Registry::killEntity(const size_t e) {
    rtype::engine::Entity entity = entityFromIndex(e);
    for (std::pair<const std::type_index, reg::erase_function> &pair : this->_eraseFunctions) {
        pair.second(*this, entity);
    }
    this->_liveEntities.erase(e);
    this->_deadEntities.insert(e);
    this->_recentlyDestroyedEntities.push(e);
}

std::queue<size_t> rtype::engine::Registry::getAndClearDestroyedEntities() {
    std::queue<size_t> result = std::move(this->_recentlyDestroyedEntities);
    this->_recentlyDestroyedEntities = std::queue<size_t>();
    return result;
}
