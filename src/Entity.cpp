/*
** EPITECH PROJECT, 2025
** R-Type ECS
** File description:
** Entity
*/

#include "Entity.hpp"

Entity::Entity(size_t value):
    _value(value)
{
}

Entity::~Entity()
{
}

Entity::operator size_t() {
    return this->_value;
}
