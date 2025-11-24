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

        class Entity {
            friend class rtype::engine::Registry;

            public:
                ~Entity() = default;

                operator size_t() const;

            private:
                Entity(size_t id);

                size_t _id;
        };
    }
};

#endif /* !ENTITY_HPP_ */
