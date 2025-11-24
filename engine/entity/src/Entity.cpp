/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Entity
*/

#include "Entity.hpp"

rtype::engine::Entity::Entity(size_t id):
    _id(id)
{
}

rtype::engine::Entity::operator size_t() const
{
    return this->_id;
}
