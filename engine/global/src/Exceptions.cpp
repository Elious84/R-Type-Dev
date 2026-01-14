/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Exceptions
*/

#include "Exceptions.hpp"

rtype::engine::Exception::Exception(const std::string &exception) noexcept :
    _exception(exception)
{
}

const char *rtype::engine::Exception::what() const noexcept
{
    return this->_exception.c_str();
}

rtype::engine::IndexException::IndexException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::ParameterException::ParameterException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::TypeException::TypeException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::ComponentException::ComponentException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::KeyException::KeyException(const std::string &exception) noexcept :
    Exception(exception)
{
}
