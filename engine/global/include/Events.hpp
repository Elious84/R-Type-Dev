/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Events
*/

#ifndef EVENTS_HPP_
#define EVENTS_HPP_

#include <string>

namespace rtype::engine::event {
    struct collision {
        size_t senderId;
        size_t receiverId;
    };

    struct changeScene {
        size_t sceneId;
    };

    struct scoreInt {
        size_t entityId;
        long score;
    };
}

#endif /* !EVENTS_HPP_ */
