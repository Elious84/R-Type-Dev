/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Entity
*/

#include "Entity.hpp"

rtype::Entity::Entity(size_t value):
    _id(value)
{
}

rtype::Entity::operator size_t() const
{
    return this->_id;
}
