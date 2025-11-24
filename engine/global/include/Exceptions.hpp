/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Exceptions
*/

#ifndef EXCEPTIONS_HPP_
#define EXCEPTIONS_HPP_

#include <exception>
#include <string>

namespace rtype {
    namespace engine {
        class Exception : public std::exception {
            public:
                Exception(const std::string &exception) noexcept;
                ~Exception() noexcept = default;

                const char *what() const noexcept final;

            private:
                std::string _exception;
        };

        class IndexException : public Exception {
            public:
                IndexException(const std::string &exception) noexcept;
                ~IndexException() noexcept = default;
        };

        class ParameterException : public Exception {
            public:
                ParameterException(const std::string &exception) noexcept;
                ~ParameterException() noexcept = default;
        };
    }
}

#endif /* !EXCEPTIONS_HPP_ */
