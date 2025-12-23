/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_collision
*/

#ifndef PHX_COLLISION_HPP_
#define PHX_COLLISION_HPP_

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Collision component
             *
             */
            struct collision {
                /**
                 * @brief to complete
                 *
                 */
                size_t entityId;
                float x = 0.0;
                float y = 0.0;
                float toi = 1.0;
            };
        }
    }
}


#endif /* !PHX_COLLISION_HPP_ */
