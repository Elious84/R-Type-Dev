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
#include <cstdint>

#include "Registry.hpp"
#include "sim_position.hpp"
#include "sim_proposed_position.hpp"
#include "sim_velocity.hpp"
#include "graph_drawable.hpp"
#include "logic_controllable.hpp"
#include "utl_script.hpp"
#include "sim_collision.hpp"
#include "sim_rectangular_hitbox.hpp"
#include "sim_layer.hpp"
#include "sim_mask.hpp"
#include "sim_health.hpp"
#include "sim_regen.hpp"
#include "sim_decay.hpp"
#include "logic_elapsed_time.hpp"
#include "logic_life_time.hpp"
#include "graph_comp.hpp"
#include "aud_audio.hpp"
#include "ui_menu.hpp"
#include "ui_input.hpp"

#define COMPONENT rtype::engine::component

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
                static const std::unordered_map<std::string, std::function<void (ConfigLoader &, const Entity &, const nlohmann::json &)>> _factory;

                /**
                 * @brief Construct a new Config Loader object
                 *
                 * @param registry Registry object which will register the created entities with their components
                 */
                ConfigLoader(Registry &registry);

                /**
                 * @brief Construct a new Config Loader object from passed loader
                 *
                 * @param registry Registry object which will register the created entities with their components
                 */
                ConfigLoader(const rtype::engine::ConfigLoader &v);

                /**
                 * @brief Destroy the Config Loader object
                 *
                 */
                ~ConfigLoader() = default;

                /**
                * @brief Loads a configuration file and initializes engine settings.
                *
                * Opens and parses the specified configuration file, then loads any
                * global or entity-related settings defined within it.
                *
                * @param configFilePath Path to the configuration file to load.
                */
                void loadConfig(const std::string &configFilePath);

                /**
                 * @brief Loads entity configuration definitions from a file.
                 *
                 * Opens the specified JSON configuration file and extracts all entity
                 * definitions it contains, preparing them for spawning.
                 *
                 * @param configFilePath Path to the JSON file with entity configuration definitions.
                 */
                void loadEntitiesConfig(const std::string &configFilePath);

                /**
                 * @brief Loads entity configuration definitions from a directory.
                 *
                 * Opens the specified directory and calls loadEntitiesConfig() on all files
                 *
                 * @param configDirPath Path to a directory containing entities configuration files.
                 */
                void loadEntitiesConfigDir(const std::string &configDirPath);

                /**
                 * @brief Create the entities and their components from config string
                 *
                 * @param config String containing json formated config
                 */
                void loadComponentsConfig(const std::string &config, rtype::engine::Entity &entity);

                /**
                 * @brief Copy-assignment operator.
                 *
                 * Replaces the contents of this ConfigLoader with those of another.
                 * Performs a deep copy of all configuration data managed by the
                 * source instance.
                 *
                 * @param v  The ConfigLoader instance to copy from.
                 *
                 * @return A reference to this ConfigLoader after assignment.
                 */
                // rtype::engine::ConfigLoader &operator=(const rtype::engine::ConfigLoader &v);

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
                 * @brief Spawns a new entity using the provided JSON configuration.
                 *
                 * Creates an entity and assigns components based on the fields present
                 * in the given JSON object.
                 *
                 * @param entityConfig JSON object describing the entity and its components.
                 */
                void spawnEntity(const nlohmann::json &entityConfig);


                void loadScriptConfig(nlohmann::json &config);

                void loadSceneConfig(const std::string &configFilePath);

                bool loadScene(size_t sceneId);

                template <typename Fn>
                void loadConfigFiles(nlohmann::json &config, const std::string &listName, Fn &&loader) {
                    std::vector<std::string> paths;

                    if (!config.contains(listName) || !config[listName].is_array()) {
                        throw ConfigFileException("config file must contain a "+ listName + " array");
                    }
                    paths = config[listName].get<std::vector<std::string>>();
                    for (const std::string &confFile : paths) {
                        if (this->getFileName(confFile) == "*")
                            this->loadConfigDir(this->_configDir + this->getDirPath(confFile), loader);
                        else
                            loader(this->_configDir + confFile);
                    }
                }

                template <typename Fn>
                void loadConfigDir(const std::string &configDirPath, Fn &&loader) {
                    if (!std::filesystem::exists(configDirPath)) {
                        throw ConfigFileException("config directory not found (" + configDirPath + ")");
                    }
                    for (const std::filesystem::__cxx11::directory_entry &entry : std::filesystem::directory_iterator(configDirPath)) {
                        if (std::filesystem::is_regular_file(entry.path())) {
                            loader(entry.path().string());
                        }
                    }
                }

                /**
                 * @brief Return the path of the directory containing filePath.
                 *
                 * @param filePath Input file path.
                 */
                const std::string getDirPath(const std::string &filePath);

                /**
                 * @brief Return the name of the file from its path.
                 *
                 * @param filePath Input file path.
                 */
                const std::string getFileName(const std::string &filePath);

            private:
                /**
                 * @brief Registry object
                 *
                 */
                Registry &_registry;

                /**
                 * @brief Path to script directory
                 *
                 */
                std::string _scriptDir;

                std::string _configDir;

                std::vector<std::string> _scenes;
        };
    }
}

#endif /* !CONFIGLOADER_HPP_ */
