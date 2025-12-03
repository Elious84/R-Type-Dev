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
#include "phx_collisions.hpp"
#include "ConfigLoader.hpp"
#include "utl_scripts_sys.hpp"

#define COMPONENT rtype::engine::component
#define SYSTEM rtype::engine::system
#define SYS_TYPE rtype::engine::GameEngine::systemType

namespace rtype {
    namespace engine {
        /**
         * @brief Game engine object
         * 
         */
        class GameEngine {
            public:
                enum systemType{
                    SIMULATION,
                    RENDERING
                };

                /**
                 * @brief Enumeration of types of the engine
                 * 
                 */
                enum EngineType {
                    NONE,
                    CLIENT,
                    SERVER
                };

                /**
                 * @brief Construct a new Game Engine object
                 * 
                 */
                GameEngine();

                /**
                 * @brief Destroy the Game Engine object
                 * 
                 */
                ~GameEngine() = default;

                /**
                 * @brief Run the game engine
                 * 
                 */
                void run();

            private:
                /**
                 * @brief Generates the entities and affect them their components
                 * 
                 */
                void spawnEntities();

                /**
                 * @brief Registry object
                 * 
                 */
                rtype::engine::Registry _registry;
        };
    }
}

#endif /* !GAMEENGINE_HPP_ */
