/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader
*/

#include "ConfigLoader.hpp"

rtype::engine::ConfigLoader::ConfigFileException::ConfigFileException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::ConfigLoader::ConfigLoader(Registry &registry) :
    _registry(registry),
    _scriptDir("./"),
    _loadedScene(false),
    _currentScene(0)
{
}

rtype::engine::ConfigLoader::ConfigLoader(const rtype::engine::ConfigLoader &v) :
    _registry(v._registry),
    _scriptDir(v._scriptDir),
    _loadedScene(false),
    _currentScene(0)
{
}

void rtype::engine::ConfigLoader::loadConfig(const std::string &configFilePath)
{
    std::ifstream file;
    nlohmann::json data;

    this->_configDir = this->getDirPath(configFilePath);
    if (!std::filesystem::exists(configFilePath)) {
        throw ConfigFileException("config file not found");
    }
    file = std::ifstream(configFilePath);
    if (!file.is_open()) {
        throw ConfigFileException("can't open config file: " + configFilePath);
    }
    std::cout << "CONFIGLOADER: loading configuration file '" << configFilePath << "'" << std::endl;
    data = nlohmann::json::parse(file);
    if (data.contains("scripts"))
        this->loadScriptConfig(data);
    if (data.contains("players"))
        this->loadConfigFiles(data, "players", [this](const std::string &configFilePath){ this->loadEntitiesConfig(configFilePath); });
    else
        std::cerr << "CONFIGLOADER: no 'players' found" << std::endl;
    if (data.contains("scenes")) {
        this->loadConfigFiles(data, "scenes", [this](const std::string &configFilePath)
            {
                this->_scenes.push_back(configFilePath);
                std::cout << "CONFIGLOADER: " + configFilePath +" scene added" << std::endl;
            }
        );
    }
    else
        std::cerr << "CONFIGLOADER: no 'scenes' found" << std::endl;
}

void rtype::engine::ConfigLoader::loadScriptConfig(nlohmann::json &config)
{
    std::string configPath = config["scripts"].get<std::string>();
    size_t sepIndex = configPath.rfind('/');

    if (sepIndex >= configPath.size()) {
        configPath += '/';
    }
    this->_scriptDir = this->_configDir + configPath;
}

void rtype::engine::ConfigLoader::spawnEntity(const nlohmann::json &entityConfig) {
    Entity newEntity = this->_registry.spawnEntity();

    if (!entityConfig.contains("components") || !entityConfig["components"].is_object()) {
        throw ConfigFileException("an entity element must contain an object of components");
    }
    // Iterates over all components in entity config
    for (nlohmann::json::const_iterator component = entityConfig["components"].begin(); component != entityConfig["components"].end(); component++) {
        // Component not found.
        if (this->_factory.find(component.key()) == this->_factory.end()) {
            std::cerr << component.key() << " component not found" << std::endl;
            continue;
        }
        // Call the entity add function of the component
        this->_factory.at(component.key())(*this, newEntity, component.value());
    }
}

void rtype::engine::ConfigLoader::loadComponentsConfig(const std::string &config, rtype::engine::Entity &entity) {
    nlohmann::json data = nlohmann::json::parse(config);

    for (nlohmann::json::const_iterator component = data.begin(); component != data.end(); component++) {
        // Component not found.
        if (this->_factory.find(component.key()) == this->_factory.end()) {
            continue;
        }
        // Call the entity add function of the component
        this->_factory.at(component.key())(*this, entity, component.value());
    }
}

const std::string rtype::engine::ConfigLoader::getDirPath(const std::string &filePath) {
    std::string dirPath;
    size_t sepIndex = filePath.rfind('/');

    if (sepIndex < filePath.size()) {
        dirPath = filePath.substr(0, sepIndex + 1);
        return dirPath;
    }
    return "";
}

const std::string rtype::engine::ConfigLoader::getFileName(const std::string &filePath) {
    std::string fileName;
    size_t sepIndex = filePath.rfind('/');

    if (sepIndex < filePath.size()) {
        fileName = filePath.substr(sepIndex + 1, filePath.size());
        return fileName;
    }
    return filePath;
}

void rtype::engine::ConfigLoader::loadEntitiesConfig(const std::string &configFilePath) {
    std::ifstream file(configFilePath);
    nlohmann::json data;

    if (!file.is_open()) {
        throw ConfigFileException("can't open file " + configFilePath);
    }
    std::cout << "CONFIGLOADER: loading entities file '" << configFilePath << "'" << std::endl;
    data = nlohmann::json::parse(file);
    if (!data.contains("entities") || !data["entities"].is_array()) {
        throw ConfigFileException("config file must contain an array of entities");
    }
    // Iterates over all entities in configuration file
    for (const nlohmann::json &entityConfig : data["entities"]) {
        this->spawnEntity(entityConfig);
    }
}

void rtype::engine::ConfigLoader::loadSceneConfig(const std::string &filePath) {
    std::ifstream file(filePath);
    nlohmann::json data;

    if (!file.is_open()) {
        throw ConfigFileException("can't open file " + filePath);
    }
    std::cout << "CONFIGLOADER: loading scene file '" << filePath << "'" << std::endl;
    data = nlohmann::json::parse(file);
    if (!data.contains("entity_config") || !data["entity_config"].is_array()) {
        throw ConfigFileException("config file must contain an array of entities");
    }
    this->loadConfigFiles(data, "entity_config", [this](const std::string &configFilePath){ this->loadEntitiesConfig(configFilePath); });
}

bool rtype::engine::ConfigLoader::loadScene(size_t sceneId)
{
    if (!this->_loadedScene && sceneId > 0 &&
            sceneId < this->_scenes.size() + 1 &&
            sceneId != this->_currentScene) {
        this->clearEntities();
        this->loadSceneConfig(this->_scenes[sceneId - 1]);
        this->_currentScene = sceneId;
        this->_loadedScene = true;
        return true;
    }
    return false;
}

void rtype::engine::ConfigLoader::reloadScene()
{
    if (!this->_loadedScene && this->_currentScene > 0 && this->_currentScene < this->_scenes.size() + 1) {
        this->clearEntities();
        this->loadSceneConfig(this->_scenes[this->_currentScene - 1]);
        this->_loadedScene = true;
    }
}

void rtype::engine::ConfigLoader::clearEntities() {
    if (this->_registry.getLastEntityI() <= 0)
        return;
    std::cout << "last entity I: " << this->_registry.getLastEntityI() << std::endl;
    for (size_t entity = 0 ; entity < this->_registry.getLastEntityI() ; entity++) {
        if (this->_registry.getComponent<COMPONENT::controllable>(entity) == std::nullopt) {
            std::cout << "killing: " << entity << std::endl;
            this->_registry.killEntity(entity);
        } else {
            std::cout << "Can't kill: " << entity << std::endl;
        }
    }
}

void rtype::engine::ConfigLoader::tickStart()
{
    this->_loadedScene = false;
}
