/*
** EPITECH PROJECT, 2025
** R-Type ECS
** File description:
** Entity
*/

#ifndef ENTITY_HPP_
#define ENTITY_HPP_
#include "External.hpp"

class Entity {
    public:
        Entity(size_t value);
        ~Entity();

        operator size_t();

    protected:
    private:
        size_t _value;
};

#endif /* !ENTITY_HPP_ */
