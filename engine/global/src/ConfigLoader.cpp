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
    _registry(registry)
{
}

rtype::engine::ConfigLoader::ConfigLoader(const rtype::engine::ConfigLoader &v) :
    _registry(v._registry)
{
}

void rtype::engine::ConfigLoader::loadConfig(const std::string &configFilePath)
{
    std::ifstream file;

    if (!std::filesystem::exists(configFilePath)) {
        throw ConfigFileException("config file not found");
    }
    file = std::ifstream(configFilePath);
    if (!file.is_open()) {
        throw ConfigFileException("can't open config file: " + configFilePath);
    }
    std::cout << "CONFIGLOADER: loading configuration file '" << configFilePath << "'" << std::endl;
    this->loadEntitiesConfigs(file);
}

void rtype::engine::ConfigLoader::loadEntitiesConfigs(std::ifstream &file) {
    nlohmann::json data = nlohmann::json::parse(file);
    std::vector<std::string> paths;

    if (!data.contains("entity_config")) {
        throw ConfigFileException("config file must contain an entity_config array");
    }
    paths = data["entity_config"].get<std::vector<std::string>>();
    for (const std::string &entityConfFile : paths)
        this->loadEntitiesConfig(entityConfFile);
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
        this->_factory.at(component.key())(this->_registry, newEntity, component.value());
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
        this->_factory.at(component.key())(this->_registry, entity, component.value());
    }
}

rtype::engine::ConfigLoader &rtype::engine::ConfigLoader::operator=(const rtype::engine::ConfigLoader &v)
{
    this->_registry = v._registry;
    return *this;
}
