/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input polling system - Reads raw inputs from Raylib
*/

#ifndef INP_INPUT_POLLING_HPP_
#define INP_INPUT_POLLING_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "inp_input_state.hpp"
#include "inp_input_mapping.hpp"
#include "inp_pointer_input.hpp"
#include "Zipper.hpp"
#include <raylib.h>

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Polls keyboard/gamepad input and updates input_state components
             *
             * @details This system reads raw input from Raylib and updates the
             * input_state component for entities. If an entity has an input_mapping
             * component, it uses custom bindings; otherwise, it uses default controls.
             *
             * Default keyboard controls:
             * - Arrow keys / WASD: directional movement
             * - Space: ACTION_A (primary action)
             * - Left Shift: ACTION_B (dash/secondary)
             * - E: ACTION_X
             * - Q: ACTION_Y
             * - Enter: START
             * - Escape: SELECT
             *
             * @param registry Reference to the ECS registry
             * @param input_states Sparse array of input_state components
             * @param mappings Optional sparse array of input_mapping components
             */
            void input_polling_system(
                Registry &registry,
                rtype::utils::hybrid_array<component::input_state>& input_states,
                rtype::utils::hybrid_array<component::input_mapping>& mappings
            );

            /**
             * @brief Updates pointer input from mouse/touch
             *
             * @details Reads mouse position, buttons, and wheel from Raylib
             * and updates pointer_input components.
             *
             * @param registry Reference to the ECS registry
             * @param pointer_inputs Sparse array of pointer_input components
             */
            void pointer_polling_system(
                Registry &registry,
                rtype::utils::hybrid_array<component::pointer_input>& pointer_inputs
            );
        }
    }
}

#endif /* !INP_INPUT_POLLING_HPP_ */
