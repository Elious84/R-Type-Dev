/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#ifndef GAMEENGINE_HPP_
#define GAMEENGINE_HPP_

#include "Entity.hpp"
#include "Registry.hpp"
#include "utl_controllable.hpp"
#include "graph_drawable.hpp"
#include "phx_position.hpp"
#include "phx_velocity.hpp"
#include "graph_display.hpp"
#include "utl_inputs.hpp"
#include "phx_physics.hpp"
#include "phx_colisions.hpp"

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system
#define SYS_TYPE rtype::engine::GameEngine::systemType

namespace rtype {
    namespace engine {
        class GameEngine {
            public:
                enum systemType{
                    SIMULATION,
                    RENDERING
                };

                GameEngine();
                ~GameEngine();

                void run();

            private:
                void spawnEntities();

                rtype::engine::Registry _registry;
        };
    }
}


#endif /* !GAMEENGINE_HPP_ */
