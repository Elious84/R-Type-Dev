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
        return rtype::engine::Entity{id};
    }
    this->_nextId++;
    return rtype::engine::Entity{this->_nextId};
}

rtype::engine::Entity rtype::engine::Registry::entityFromIndex(size_t idx) {
    return rtype::engine::Entity{idx};
}

void rtype::engine::Registry::clearEntities() {
    if (this->_nextId <= 0)
        return;
    for (size_t entity = 0 ; entity < this->_nextId - 1 ; entity++)
        this->killEntity(entity);
}
