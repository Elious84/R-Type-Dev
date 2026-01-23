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
#include <filesystem>

#include "Registry.hpp"
#include "inp_key_bindings.hpp"
#include "controls_manager.hpp"
#include "sim_position.hpp"
#include "sim_proposed_position.hpp"
#include "sim_velocity.hpp"
#include "graph_drawable.hpp"
#include "logic_controllable.hpp"
#include "utl_script.hpp"
#include "sim_collision.hpp"
#include "sim_trigger.hpp"
#include "sim_static_body.hpp"
#include "sim_rectangular_hitbox.hpp"
#include "sim_circular_hitbox.hpp"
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
#include "ui_pause_menu.hpp"
#include "utl_score_int.hpp"

#define COMPONENT rtype::engine::component

namespace rtype {
    namespace engine {
        /**
         * @brief Loads engine, scene, entity, and component configurations from JSON files.
         */
        class ConfigLoader {
        public:
            /**
             * @brief Component factory mapping component names to registration functions.
             */
            static const std::unordered_map<std::string,
                std::function<void(ConfigLoader &, const Entity &, const nlohmann::json &)>> _factory;

            /**
             * @brief Initialize loader with target registry.
             * @param registry Registry receiving created entities and components.
             */
            ConfigLoader(Registry &registry);

            /**
             * @brief Copy constructor.
             */
            ConfigLoader(const rtype::engine::ConfigLoader &v);

            /**
             * @brief Default destructor.
             */
            ~ConfigLoader() = default;

            /**
             * @brief Load global configuration file.
             * @param configFilePath Path to config file.
             */
            void loadConfig(const std::string &configFilePath);

            /**
             * @brief Load entity definition files.
             * @param configFilePath Path to entity config file.
             */
            void loadEntitiesConfig(const std::string &configFilePath);

            /**
             * @brief Load and attach components to an entity from JSON.
             * @param config JSON string.
             * @param entity Target entity.
             */
            void loadComponentsConfig(const std::string &config, rtype::engine::Entity &entity);

            /**
             * @brief Load a scene by index (1 based).
             * @param sceneId Scene identifier.
             * @return True on success.
             */
            bool loadScene(size_t sceneId);

            /**
             * @brief Reload current scene (_currentScene).
             */
            void reloadScene();

            /**
             * @brief Resets loadedScene.
             */
            void tickStart();

            /**
             * @brief Exception thrown on configuration errors.
             */
            class ConfigFileException : public Exception {
            public:
                /**
                 * @brief Construct exception with message.
                 * @param exception Error description.
                 */
                ConfigFileException(const std::string &exception) noexcept;

                /**
                 * @brief Default destructor.
                 */
                ~ConfigFileException() noexcept = default;
            };

        private:
            /**
             * @brief Create an entity from JSON definition.
             * @param entityConfig Entity configuration.
             */
            void spawnEntity(const nlohmann::json &entityConfig);

            /**
             * @brief Load script-related configuration.
             * @param config JSON config.
             */
            void loadScriptConfig(nlohmann::json &config);

            /**
             * @brief Load controls configuration.
             * @param config JSON config.
             */
            void loadControlsFile(nlohmann::json &config);

            /**
             * @brief Save controls configuration back to file.
             */
            void saveControlsFile();

            /**
             * @brief Load scene configuration file.
             * @param configFilePath Path to scene config.
             */
            void loadSceneConfig(const std::string &configFilePath);

            /**
             * @brief Load multiple config files listed in JSON.
             */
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

            /**
             * @brief Load all config files from a directory.
             */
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
             * @brief Extract directory path from file path.
             */
            const std::string getDirPath(const std::string &filePath);

            /**
             * @brief Extract file name from file path.
             */
            const std::string getFileName(const std::string &filePath);

            /**
             * @brief Get human-readable key name from key code.
             */
            std::string getKeyName(int keyCode);
            void clearEntities();

        private:
            /** @brief Target registry. */
            Registry &_registry;

            /** @brief Script directory path. */
            std::string _scriptDir;

            /** @brief Configuration root directory. */
            std::string _configDir;

            /** @brief Controls file path. */
            std::string _controlsFilePath;
            /** @brief Multiple load on single tick countermeasure. Resets eery tick in tickStart() */
            bool _loadedScene;

            /** @brief Current loaded scene id. */
            size_t _currentScene;

            /** @brief Available scene file paths. */
            std::vector<std::string> _scenes;
        };
    }
}

#endif /* !CONFIGLOADER_HPP_ */
