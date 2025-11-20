/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Exceptions
*/

#include "Exceptions.hpp"

Exception::Exception(const std::string &exception) noexcept :
    _exception(exception)
{
}

const char *Exception::what() const noexcept
{
    return this->_exception.c_str();
}

IndexException::IndexException(const std::string &exception) noexcept :
    Exception(exception)
{
}

ParameterException::ParameterException(const std::string &exception) noexcept :
    Exception(exception)
{
}
