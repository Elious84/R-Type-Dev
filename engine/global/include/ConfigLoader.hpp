/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader
*/

#ifndef CONFIGLOADER_HPP_
#define CONFIGLOADER_HPP_

#include <nlohmann/json.hpp>
#include <iostream>
#include "Registry.hpp"
#include "phx_position.hpp"
#include "phx_velocity.hpp"
#include "graph_drawable.hpp"
#include "utl_controllable.hpp"
#include "utl_script.hpp"
#include "phx_collision.hpp"
#include "phx_rectangular_hitbox.hpp"
#include "phx_layer.hpp"
#include "phx_mask.hpp"
#include "logic_elapsed_time.hpp"
#include "logic_life_time.hpp"
#include "graph_comp.hpp"
#include "aud_audio.hpp"
#include "ui_menu.hpp"
#include "ui_input.hpp"

#define CONFIG_FILES_DIR "../config/"

namespace rtype {
    namespace engine {
        /**
         * @brief Object used to load user config files
         *
         */
        class ConfigLoader {
            public:
                /**
                 * @brief unordered map storing each component type and a function to register it and add it to an entiy
                 *
                 */
                static const std::unordered_map<std::string, std::function<void (Registry &, const Entity &, const nlohmann::json &)>> _factory;

                /**
                 * @brief Construct a new Config Loader object
                 *
                 * @param registry Registry object which will register the created entities with their components
                 */
                ConfigLoader(Registry &registry);

                /**
                 * @brief Destroy the Config Loader object
                 *
                 */
                ~ConfigLoader() = default;

                /**
                 * @brief Load the config files and create the entities and their components
                 *
                 */
                void loadConfig();

                class ConfigFileException : public Exception {
                    public:
                        /**
                         * @brief Construct a new Config File Exception object
                         *
                         * @param exception The description of the exception
                         */
                        ConfigFileException(const std::string &exception) noexcept;

                        /**
                         * @brief Destroy the Config File Exception object
                         *
                         */
                        ~ConfigFileException() noexcept = default;
                };

            private:
                /**
                 * @brief Registry object
                 *
                 */
                Registry &_registry;
        };
    }
}

#endif /* !CONFIGLOADER_HPP_ */
