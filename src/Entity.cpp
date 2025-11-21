/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Entity
*/

#include "Entity.hpp"

rtype::Entity::Entity(size_t id):
    _id(id)
{
}

rtype::Entity::operator size_t() const
{
    return this->_id;
}
