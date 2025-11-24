/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#include "Entity.hpp"

int main()
{
    size_t s = 5;
    Entity entity(s);

    size_t value = entity;
    std::cout << value << std::endl;
    return 0;
}
