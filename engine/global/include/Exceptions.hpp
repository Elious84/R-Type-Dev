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
        /**
         * @brief Exception class
         *
         */
        class Exception : public std::exception {
            public:
                /**
                 * @brief Construct a new Exception object
                 *
                 * @param exception The description of the exception
                 */
                Exception(const std::string &exception) noexcept;

                /**
                 * @brief Destroy the Exception object
                 *
                 */
                ~Exception() noexcept = default;

                /**
                 * @brief Get the exception's description
                 *
                 * @return const char* The description of the exception
                 */
                const char *what() const noexcept final;

            private:
                /**
                 * @brief The description of the exception
                 *
                 */
                std::string _exception;
        };

        /**
         * @brief An exception object related to index exceptions
         *
         */
        class IndexException : public Exception {
            public:
                /**
                 * @brief Construct a new Index Exception object
                 *
                 * @param exception The description of the exception
                 */
                IndexException(const std::string &exception) noexcept;

                /**
                 * @brief Destroy the Index Exception object
                 *
                 */
                ~IndexException() noexcept = default;
        };

        /**
         * @brief An exception object related to key exceptions
         *
         */
        class KeyException : public Exception {
            public:
                /**
                 * @brief Construct a new key Exception object
                 *
                 * @param exception The description of the exception
                 */
                KeyException(const std::string &exception) noexcept;

                /**
                 * @brief Destroy the key Exception object
                 *
                 */
                ~KeyException() noexcept = default;
        };

        /**
         * @brief An exception object related to parameters exceptions
         *
         */
        class ParameterException : public Exception {
            public:
                /**
                 * @brief Construct a new Parameter Exception object
                 *
                 * @param exception The description of the exception
                 */
                ParameterException(const std::string &exception) noexcept;

                /**
                 * @brief Destroy the Parameter Exception object
                 *
                 */
                ~ParameterException() noexcept = default;
        };

         /**
         * @brief An exception object related to type exceptions
         * 
         */
        class TypeException : public Exception {
            public:
                /**
                 * @brief Construct a new Type Exception object
                 * 
                 * @param exception The description of the exception
                 */
                TypeException(const std::string &exception) noexcept;

                /**
                 * @brief Destroy the Type Exception object
                 * 
                 */
                ~TypeException() noexcept = default;
        };
        class ComponentException : public Exception {
            public:
                /**
                 * @brief Construct a new Component Exception object
                 *
                 * @param exception The description of the exception
                 */
                ComponentException(const std::string &exception) noexcept;

                /**
                 * @brief Destroy the Type Component object
                 *
                 */
                ~ComponentException() noexcept = default;
        };
    }
}

#endif /* !EXCEPTIONS_HPP_ */
