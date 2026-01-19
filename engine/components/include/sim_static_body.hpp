/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_static_body
*/

#ifndef SIM_STATIC_BODY_HPP_
#define SIM_STATIC_BODY_HPP_

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Static body component
             *
             * Entities with this component cannot be pushed by collisions.
             * They can still detect collisions and be collided with,
             * but their position will never be modified by the collision system.
             * Useful for turrets, walls, and other immovable obstacles.
             */
            struct static_body {
            };
        }
    }
}

#endif /* !SIM_STATIC_BODY_HPP_ */
