/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** clear_input_queues_sys
*/

#ifndef CLEAR_INPUT_QUEUES_SYS_HPP_
#define CLEAR_INPUT_QUEUES_SYS_HPP_

#include "Zipper.hpp"
#include "HybridArray.hpp"
#include "logic_controllable.hpp"
#include "Registry.hpp"

namespace rtype::engine::system {
    /**
     * @brief Clear inputs queues from all contorllable entities
     *
     * @param delta Delta time
     * @param registry Registry
     * @param ctrlbs Controllable components array
     */
    void clear_input_queues(
        const float &delta,
        rtype::engine::Registry &registry,
        rtype::utils::hybrid_array<rtype::engine::component::controllable> &ctrlbs
    );
}

#endif /* !CLEAR_INPUT_QUEUES_SYS_HPP_ */
