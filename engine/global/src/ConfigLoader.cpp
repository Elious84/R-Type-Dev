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
    if (data.contains("controls_file"))
        this->loadControlsFile(data);
    if (data.contains("ui_entities")) {
        this->loadConfigFiles(data, "ui_entities", [this](const std::string &configFilePath)
            {
                this->loadEntitiesConfig(configFilePath);
                std::cout << "CONFIGLOADER: " + configFilePath +" UI entities loaded" << std::endl;
            }
        );
    }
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

void rtype::engine::ConfigLoader::loadControlsFile(nlohmann::json &config)
{
    std::cout << "DEBUG: loadControlsFile called" << std::endl;

    this->_controlsFilePath = this->_configDir + config["controls_file"].get<std::string>();
    std::cout << "DEBUG: Loading controls from: " << this->_controlsFilePath << std::endl;

    // Set the controls file path in the ControlsManager
    ControlsManager::setControlsFilePath(this->_controlsFilePath);

    if (!std::filesystem::exists(this->_controlsFilePath)) {
        std::cerr << "CONFIGLOADER: controls file not found: " << this->_controlsFilePath << std::endl;
        return;
    }

    std::ifstream controlsFile(this->_controlsFilePath);
    if (!controlsFile.is_open()) {
        std::cerr << "CONFIGLOADER: can't open controls file: " << this->_controlsFilePath << std::endl;
        return;
    }

    nlohmann::json controlsData = nlohmann::json::parse(controlsFile);
    auto& keyBindings = rtype::engine::KeyBindings::getInstance();

    if (controlsData.contains("controls")) {
        auto& controls = controlsData["controls"];

        if (controls.contains("pause") && controls["pause"].contains("keyCode")) {
            int pauseKeyCode = controls["pause"]["keyCode"].get<int>();
            keyBindings.setKey("pause", pauseKeyCode);
            std::cout << "CONFIGLOADER: pause key set to keyCode: " << pauseKeyCode << std::endl;
        }

        if (controls.contains("up") && controls["up"].contains("keyCode")) {
            int keyCode = controls["up"]["keyCode"].get<int>();
            keyBindings.setKey("up", keyCode);
        }

        if (controls.contains("down") && controls["down"].contains("keyCode")) {
            int keyCode = controls["down"]["keyCode"].get<int>();
            keyBindings.setKey("down", keyCode);
        }

        if (controls.contains("left") && controls["left"].contains("keyCode")) {
            int keyCode = controls["left"]["keyCode"].get<int>();
            keyBindings.setKey("left", keyCode);
        }

        if (controls.contains("right") && controls["right"].contains("keyCode")) {
            int keyCode = controls["right"]["keyCode"].get<int>();
            keyBindings.setKey("right", keyCode);
        }

        if (controls.contains("shoot") && controls["shoot"].contains("keyCode")) {
            int keyCode = controls["shoot"]["keyCode"].get<int>();
            keyBindings.setKey("fire", keyCode);
        }

        std::cout << "CONFIGLOADER: controls loaded successfully" << std::endl;
    }
}

void rtype::engine::ConfigLoader::saveControlsFile()
{
    if (this->_controlsFilePath.empty()) {
        std::cerr << "CONFIGLOADER: No controls file path set, cannot save" << std::endl;
        return;
    }

    auto& keyBindings = rtype::engine::KeyBindings::getInstance();

    // Create the controls JSON structure
    nlohmann::json controlsData;
    controlsData["controls"]["pause"]["keyCode"] = keyBindings.getKey("pause");
    controlsData["controls"]["pause"]["key"] = getKeyName(keyBindings.getKey("pause"));

    controlsData["controls"]["up"]["keyCode"] = keyBindings.getKey("up");
    controlsData["controls"]["up"]["key"] = getKeyName(keyBindings.getKey("up"));

    controlsData["controls"]["down"]["keyCode"] = keyBindings.getKey("down");
    controlsData["controls"]["down"]["key"] = getKeyName(keyBindings.getKey("down"));

    controlsData["controls"]["left"]["keyCode"] = keyBindings.getKey("left");
    controlsData["controls"]["left"]["key"] = getKeyName(keyBindings.getKey("left"));

    controlsData["controls"]["right"]["keyCode"] = keyBindings.getKey("right");
    controlsData["controls"]["right"]["key"] = getKeyName(keyBindings.getKey("right"));

    controlsData["controls"]["shoot"]["keyCode"] = keyBindings.getKey("fire");
    controlsData["controls"]["shoot"]["key"] = getKeyName(keyBindings.getKey("fire"));

    // Write to file
    std::ofstream controlsFile(this->_controlsFilePath);
    if (!controlsFile.is_open()) {
        std::cerr << "CONFIGLOADER: Cannot open controls file for writing: " << this->_controlsFilePath << std::endl;
        return;
    }

    controlsFile << controlsData.dump(4) << std::endl;
    controlsFile.close();

    std::cout << "CONFIGLOADER: Controls saved to " << this->_controlsFilePath << std::endl;
}

std::string rtype::engine::ConfigLoader::getKeyName(int keyCode)
{
    switch (keyCode) {
        case KEY_UP: return "UP";
        case KEY_DOWN: return "DOWN";
        case KEY_LEFT: return "LEFT";
        case KEY_RIGHT: return "RIGHT";
        case KEY_SPACE: return "SPACE";
        case KEY_ENTER: return "ENTER";
        case KEY_ESCAPE: return "ESC";
        case KEY_TAB: return "TAB";
        case KEY_P: return "P";
        case KEY_M: return "M";
        case KEY_A: return "A";
        case KEY_B: return "B";
        case KEY_C: return "C";
        case KEY_D: return "D";
        case KEY_E: return "E";
        case KEY_F: return "F";
        case KEY_G: return "G";
        case KEY_H: return "H";
        case KEY_I: return "I";
        case KEY_J: return "J";
        case KEY_K: return "K";
        case KEY_L: return "L";
        case KEY_N: return "N";
        case KEY_O: return "O";
        case KEY_Q: return "Q";
        case KEY_R: return "R";
        case KEY_S: return "S";
        case KEY_T: return "T";
        case KEY_U: return "U";
        case KEY_V: return "V";
        case KEY_W: return "W";
        case KEY_X: return "X";
        case KEY_Y: return "Y";
        case KEY_Z: return "Z";
        default: return "UNKNOWN";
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
    const rtype::utils::FastVector<size_t> &liveEntities = this->_registry.getLiveEntities();

    for (const size_t &entity : liveEntities) {
        // Preserve controllable entities (players)
        if (this->_registry.getComponent<COMPONENT::controllable>(entity) != std::nullopt)
            continue;
        // Preserve pause menu entities (pause_state manager and UI elements)
        if (this->_registry.getComponent<COMPONENT::pause_state>(entity) != std::nullopt)
            continue;
        if (this->_registry.getComponent<COMPONENT::ui_menu_tag>(entity) != std::nullopt)
            continue;
        // Preserve audio mixer entity (for volume settings)
        if (this->_registry.getComponent<COMPONENT::audio_mixer>(entity) != std::nullopt)
            continue;
        this->_registry.killEntity(entity);
    }
}

void rtype::engine::ConfigLoader::tickStart()
{
    this->_loadedScene = false;
}
