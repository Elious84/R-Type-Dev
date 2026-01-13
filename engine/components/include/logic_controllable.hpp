/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** logic_controllable
*/

#ifndef LOGIC_CONTROLLABLE_HPP_
#define LOGIC_CONTROLLABLE_HPP_

#include <cstdint>
#include <cstddef>
#include <deque>
#include <queue>

namespace rtype::engine::component {
    /**
     * @brief Controllable component
     *
     */
    struct controllable {
        /**
         * @brief Input structure storing an input and the packet ID
         *
         */
        struct input {
            size_t input_id = 0;
            uint16_t input = 0;
        };

        /**
         * @brief Inputs done by the user
         *
         */
        std::deque<input> inputs;

        /**
         * @brief Inputs to be sent to the server (only in network mode)
         *
         */
        std::queue<input> inputs_to_send;

        /**
         * @brief Inputs to be replayed for reconciliation (only in network mode)
         *
         */
        std::deque<input> inputs_to_replay;

        /**
         * @brief ID of the next input
         *
         */
        size_t input_id = 1;

        /**
         * @brief Get next input ID and increment it
         *
         * @return size_t Input ID
         */
        size_t generate_input_id();
    };
}

#endif /* !LOGIC_CONTROLLABLE_HPP_ */
