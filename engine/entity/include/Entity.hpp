/*
** EPITECH PROJECT, 2025
** R-Type ECS
** File description:
** Entity
*/

#ifndef ENTITY_HPP_
#define ENTITY_HPP_

#include "External.hpp"

namespace rtype {
    namespace engine {
        class Registry;

        /**
         * @brief Class representing an entity of any type in the game
         * 
         */
        class Entity {
            friend class rtype::engine::Registry;

            public:
                /**
                 * @brief Destroy the Entity object
                 * 
                 */
                ~Entity() = default;

                /**
                 * @brief Explicitely cast the entity object to its related
                 * 
                 * @return size_t The id of the entity
                 */
                operator size_t() const;

            private:
                /**
                 * @brief Construct a new Entity object
                 * 
                 * @param id The id of the entity
                 */
                Entity(size_t id);

                /**
                 * @brief Entity id
                 * 
                 */
                size_t _id;
        };
    }
};

#endif /* !ENTITY_HPP_ */
