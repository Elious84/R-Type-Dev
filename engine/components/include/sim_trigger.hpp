/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_trigger
*/

#ifndef PHX_TRIGGER_HPP_
#define PHX_TRIGGER_HPP_

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Trigger component
             *
             * Entities with this component will detect collisions
             * but won't cause physical blocking (pass-through collisions).
             * Useful for pickups, bonuses, checkpoints, etc.
             */
            struct trigger {
            };
        }
    }
}

#endif /* !PHX_TRIGGER_HPP_ */
