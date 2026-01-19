/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** logic_game_state_sys
*/

#include "logic_game_state_sys.hpp"
#include "Events.hpp"
#include "LetterBox.hpp"

namespace rtype::engine::system {
    void game_state_system(
        const float &deltaTime,
        rtype::engine::Registry &registry,
        rtype::utils::hybrid_array<rtype::engine::component::game_state> &gameStates)
    {
        for (auto &&[gameState] : rtype::Zipper(gameStates)) {
            // Only process if game is won or lost
            if (gameState.state == rtype::engine::component::GameStateType::PLAYING) {
                continue;
            }

            // If transition already triggered, skip
            if (gameState.transitionTriggered) {
                continue;
            }

            // Accumulate time in current state
            gameState.stateTime += deltaTime;

            // Check if delay has passed
            if (gameState.stateTime >= gameState.transitionDelay) {
                // Trigger scene transition based on state
                size_t targetScene = 0;
                if (gameState.state == rtype::engine::component::GameStateType::WON) {
                    targetScene = gameState.winSceneId;
                } else if (gameState.state == rtype::engine::component::GameStateType::LOST) {
                    targetScene = gameState.loseSceneId;
                }

                // Publish the scene change event
                if (targetScene > 0) {
                    registry.getLetterBox().publish<rtype::engine::event::changeScene>(
                        rtype::engine::event::changeScene{targetScene}
                    );
                }

                // Mark transition as triggered
                gameState.transitionTriggered = true;
            }
        }
    }
}
