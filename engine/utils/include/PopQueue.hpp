/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PopQueue
*/

#ifndef POPQUEUE_HPP_
#define POPQUEUE_HPP_

#include <queue>

namespace  rtype::engine {
    class Registry;
}

namespace rtype::utils {
    template <typename T>
    class PopQueue {
        public:
            friend rtype::engine::Registry;

            PopQueue():
                _queue()
            {};

            ~PopQueue() = default;

            T pop() {
                T value = this->_queue.front();

                this->_queue.pop();
                return value;
            }

            bool empty() {
                return this->_queue.empty();
            }

        private:
            void push(const T &value) {
                this->_queue.push(value);
            }

        private:
            std::queue<T> _queue;

    };
}

#endif /* !POPQUEUE_HPP_ */
