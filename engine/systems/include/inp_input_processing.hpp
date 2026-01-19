/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Input processing - Converts raw inputs to game actions
*/

#ifndef INP_INPUT_PROCESSING_HPP_
#define INP_INPUT_PROCESSING_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "inp_input_state.hpp"
#include "inp_action_state.hpp"
#include "inp_input_buffer.hpp"
#include "sim_velocity.hpp"
#include "utl_controllable.hpp"
#include "Zipper.hpp"

namespace rtype {
    namespace engine {
        namespace system {
            /**
             * @brief Converts input_state to velocity for movement
             *
             * @details Reads directional inputs from input_state and applies
             * velocity to entities with controllable component. Supports
             * diagonal movement normalization.
             *
             * @param registry Reference to the ECS registry
             * @param input_states Sparse array of input_state components
             * @param velocities Sparse array of velocity components
             * @param controllables Sparse array of controllable components
             */
            void input_to_movement_system(
                Registry &registry,
                rtype::utils::hybrid_array<component::input_state>& input_states,
                rtype::utils::hybrid_array<component::velocity>& velocities,
                rtype::utils::hybrid_array<component::controllable>& controllables
            );

            /**
             * @brief Updates action_state from input_state
             *
             * @details Maps input buttons to game actions and handles
             * cooldowns and durations. Updates action_state components.
             *
             * @param registry Reference to the ECS registry
             * @param input_states Sparse array of input_state components
             * @param action_states Sparse array of action_state components
             * @param delta_time Time elapsed since last frame
             */
            void input_to_action_system(
                Registry &registry,
                rtype::utils::hybrid_array<component::input_state>& input_states,
                rtype::utils::hybrid_array<component::action_state>& action_states,
                float delta_time
            );

            /**
             * @brief Buffers inputs for combo/sequence detection
             *
             * @details Reads input_state and adds new inputs to input_buffer.
             * Automatically expires old inputs.
             *
             * @param registry Reference to the ECS registry
             * @param input_states Sparse array of input_state components
             * @param input_buffers Sparse array of input_buffer components
             * @param game_time Current game time
             */
            void input_buffering_system(
                Registry &registry,
                rtype::utils::hybrid_array<component::input_state>& input_states,
                rtype::utils::hybrid_array<component::input_buffer>& input_buffers,
                float game_time
            );
        }
    }
}

#endif /* !INP_INPUT_PROCESSING_HPP_ */
