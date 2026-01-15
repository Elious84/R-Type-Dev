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
    _scriptDir("./")
{
}

rtype::engine::ConfigLoader::ConfigLoader(const rtype::engine::ConfigLoader &v) :
    _registry(v._registry),
    _scriptDir(v._scriptDir)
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
    if (data.contains("scenes")) {
        this->loadConfigFiles(data, "scenes", [this](const std::string &configFilePath)
            {
                this->_scenes.push_back(configFilePath);
                std::cout << "CONFIGLOADER: " + configFilePath +" scene added" << std::endl;
            }
        );
        this->loadScene(0);
    }
    else
        std::cerr << "CONFIGLOADER: no 'scenes' found" << std::endl;

    // this->loadConfigFiles(data, "entity_config", dirPath, [this](const std::string &configFilePath){ this->loadEntitiesConfig(configFilePath); });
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
    if (sceneId < this->_scenes.size()) {
        this->_registry.clearEntities();
        this->loadSceneConfig(this->_scenes[sceneId]);
        return true;
    }
    return false;
}
