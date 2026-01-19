/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** FastVector
*/

#ifndef FASTVECTOR_HPP_
#define FASTVECTOR_HPP_

#include <vector>
#include <unordered_map>
#include <stdexcept>

namespace rtype::utils {
    template <typename T>
    class FastVector {
        public:
            FastVector() = default;
            ~FastVector() = default;

            void push_back(const T& value) {
                if (this->_index.contains(value))
                    return;

                this->_index[value] = this->_data.size();
                this->_data.push_back(value);
            }

            bool erase(const T& value) {
                typename std::unordered_map<T, std::size_t>::iterator it = this->_index.find(value);
                size_t i;
                size_t last;

                if (it == this->_index.end())
                    return false;
                i = it->second;
                last = this->_data.size() - 1;
                if (i != last) {
                    this->_data[i] = std::move(this->_data[last]);
                    this->_index[this->_data[i]] = i;
                }
                this->_data.pop_back();
                this->_index.erase(it);
                return true;
            }

            const T& operator[](size_t i) const {
                return this->_data[i];
            }

            size_t size() const noexcept {
                return this->_data.size();
            }

            bool contains(const T& value) const {
                return this->_index.contains(value);
            }

            typename std::vector<T>::const_iterator begin() const noexcept {
                return this->_data.begin();
            }

            typename std::vector<T>::const_iterator end() const noexcept {
                return this->_data.end();
            }

            typename std::vector<T>::iterator begin() noexcept {
                return this->_data.begin();
            }

            typename std::vector<T>::iterator end() noexcept {
                return this->_data.end();
            }

        private:
            std::vector<T> _data;
            std::unordered_map<T, size_t> _index;
    };
}

#endif /* !FASTVECTOR_HPP_ */
