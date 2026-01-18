/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** logic_controllable
*/

#include "logic_controllable.hpp"

size_t rtype::engine::component::controllable::generate_input_id() {
    size_t ans = this->input_id;

    this->input_id++;
    if (!this->input_id) {
        this->input_id++;
    }
    return ans;
}
