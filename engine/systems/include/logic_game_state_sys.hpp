/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** logic_game_state_sys
*/

#ifndef LOGIC_GAME_STATE_SYS_HPP_
#define LOGIC_GAME_STATE_SYS_HPP_

#include "Registry.hpp"
#include "logic_game_state.hpp"
#include "Zipper.hpp"

namespace rtype::engine::system {
    /**
     * @brief System that handles game state transitions (win/lose).
     *
     * This system monitors game_state components and triggers scene
     * transitions when the game state changes to WON or LOST.
     * It supports a configurable delay before the transition occurs.
     *
     * @param deltaTime Time elapsed since the previous frame (in seconds).
     * @param registry Reference to the ECS registry managing all entities and components.
     * @param gameStates Hybrid array of game_state components to be processed.
     */
    void game_state_system(
        const float &deltaTime,
        rtype::engine::Registry &registry,
        rtype::utils::hybrid_array<rtype::engine::component::game_state> &gameStates
    );
}

#endif /* !LOGIC_GAME_STATE_SYS_HPP_ */
