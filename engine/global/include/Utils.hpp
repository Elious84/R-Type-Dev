/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Utils
*/

#ifndef UTILS_HPP_
#define UTILS_HPP_

#include <vector>

template <typename T>
std::vector<T> operator+(const std::vector<T> &v1, const std::vector<T> &v2) {
    std::vector<T> result;

    result.reserve(v1.size() + v2.size());
    result.insert(result.end(), v1.begin(), v1.end());
    result.insert(result.end(), v2.begin(), v2.end());
    return result;
}

template <typename T>
std::vector<T> &operator+=(std::vector<T> &v1, const std::vector<T> &v2) {
    v1.insert(v1.end(), v2.begin(), v2.end());
    return v1;
}

namespace rtype {
    struct vec2f {
        float x;
        float y;
    };
}

#endif /* !UTILS_HPP_ */
