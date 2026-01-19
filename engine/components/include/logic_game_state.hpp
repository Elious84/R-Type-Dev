/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** logic_game_state
*/

#ifndef LOGIC_GAME_STATE_HPP_
#define LOGIC_GAME_STATE_HPP_

#include <cstdint>

namespace rtype::engine::component {
    /**
     * @brief Enum representing the current game state
     *
     */
    enum class GameStateType {
        PLAYING,
        WON,
        LOST
    };

    /**
     * @brief game_state component for tracking win/lose conditions
     *
     * This component is used to track the game state and trigger
     * scene transitions when the game is won or lost.
     * It should be attached to a single entity per game (e.g., a game manager entity).
     */
    struct game_state {
        /**
         * @brief Current state of the game
         *
         */
        GameStateType state = GameStateType::PLAYING;

        /**
         * @brief Scene ID to load when the game is won
         *
         */
        uint32_t winSceneId = 0;

        /**
         * @brief Scene ID to load when the game is lost
         *
         */
        uint32_t loseSceneId = 0;

        /**
         * @brief Time spent in current state (for delayed transitions)
         *
         */
        float stateTime = 0.0f;

        /**
         * @brief Delay before transitioning to win/lose scene (0 = immediate)
         *
         */
        float transitionDelay = 0.0f;

        /**
         * @brief Whether the transition has been triggered
         *
         */
        bool transitionTriggered = false;
    };
}

#endif /* !LOGIC_GAME_STATE_HPP_ */
