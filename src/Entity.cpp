/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Entity
*/

#include "Entity.hpp"

Entity::Entity(size_t value):
    _value(value)
{
}

Entity::operator size_t() const
{
    return this->_value;
}
