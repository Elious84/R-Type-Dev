/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader
*/

#include "ConfigLoader.hpp"
#include "logic_entity_spawner_cmp.hpp"

const std::unordered_map<
    std::string,
    std::function<void (rtype::engine::Registry &, const rtype::engine::Entity &, const nlohmann::json &)>
> rtype::engine::ConfigLoader::_factory = {
    // Position component.
    {
        "position",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw ParameterException("the position component must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                registry.addComponent(entity, COMPONENT::position{x, y});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for position");
            }
        }
    },
    // Velocity component.
    {
        "velocity",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw ParameterException("the velocity component must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                registry.addComponent(entity, COMPONENT::velocity{x, y});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for velocity");
            }
        }
    },
    // Controllable component.
    {
        "controllable",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("speed")) {
                throw ParameterException("the controllable component must have a speed field");
            }

            try {
                float speed = object["speed"].get<float>();

                registry.addComponent(entity, COMPONENT::controllable{speed});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for controllable");
            }
        }
    },
    // Drawable component.
    {
        "drawable",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("width") || !object.contains("height") ||
                !object.contains("r") || !object.contains("g") || !object.contains("b")) {
                throw ParameterException("the drawable component must have width, height, r, g, and b fields");
            }

            try {
                float w = object["width"].get<float>();
                float h = object["height"].get<float>();

                unsigned char r = object["r"].get<unsigned char>();
                unsigned char g = object["g"].get<unsigned char>();
                unsigned char b = object["b"].get<unsigned char>();

                unsigned char a;

                if (object.contains("a")) {
                    a = object["a"].get<unsigned char>();
                } else {
                    a = 255;
                }

                Color color = {r, g, b, a};

                registry.addComponent(entity, COMPONENT::drawable(w, h, color));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for drawable");
            }
        }
    },
    // Script component.
    {
        "script",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("file")) {
                throw ParameterException("the script component must have a file field");
            }

            try {
                std::string filePath = object["file"].get<std::string>();

                registry.addComponent(entity, COMPONENT::script{filePath});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for script");
            }
        }
    },
    // Collision component.
    {
        "collision",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("xPlus") || !object.contains("xMinus") ||
                !object.contains("yPlus") || !object.contains("yMinus")) {
                throw ParameterException("the collision component must have xPlus, xMinus, yPlus and yMinus fields");
            }

            try {
                bool xPlus = object["xPlus"].get<bool>();
                bool xMinus = object["xMinus"].get<bool>();
                bool yPlus = object["yPlus"].get<bool>();
                bool yMinus = object["yMinus"].get<bool>();

                registry.addComponent(entity, COMPONENT::collision{xPlus, xMinus, yPlus, yMinus});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for collision");
            }
        }
    },
    // Rectangular hitbox component.
    {
        "rectangular_hitbox",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("height") || !object.contains("width")) {
                throw ParameterException("the rectangular hitbox component must have height and width fields");
            }

            try {
                unsigned int height = object["height"].get<unsigned int>();
                unsigned int width = object["width"].get<unsigned int>();

                registry.addComponent(entity, COMPONENT::rectangular_hitbox{height, width});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for rectangular hitbox");
            }
        }
    },
    // Layer component.
    {
        "layer",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("ids")) {
                throw ParameterException("the layer component must have ids field");
            }

            try {
                std::list<unsigned int> list;

                for (nlohmann::json::const_iterator id = object["ids"].begin(); id != object["ids"].end(); id++) {
                    list.push_back(id->get<unsigned int>());
                }

                registry.addComponent(entity, COMPONENT::layer{list});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for layer");
            }
        }
    },
    // Mask component.
    {
        "mask",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("ids")) {
                throw ParameterException("the mask component must have ids field");
            }

            if (!object["ids"].is_array()) {
                throw TypeException("the ids field must be an array of numbers for mask");
            }

            try {
                std::list<unsigned int> list;

                for (nlohmann::json::const_iterator id = object["ids"].begin(); id != object["ids"].end(); id++) {
                    list.push_back(id->get<unsigned int>());
                }

                registry.addComponent(entity, COMPONENT::mask{list});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for mask");
            }
        }
    },
    // ############################# LOGIC ################################
    // elapsed_time component.
    {
        "elapsed_time",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                registry.addComponent(entity, COMPONENT::elapsed_time{});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for elapsed_time");
            }
        }
    },
    // life_time component.
    {
        "life_time",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("time")) {
                throw ParameterException("the mask component must have time field");
            }
            try {
                registry.addComponent(entity, COMPONENT::life_time{object["time"].get<float>()});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for life_time");
            }
        }
    },
    // entity_spawner component.
    {
        "entity_spawner",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("amount") || !object.contains("spawnInterval") || !object.contains("entityComponents")) {
                throw ParameterException("the entity_spawner component must have amount, spawnInterval and entityComponents fields");
            }
            try {
                unsigned int amount = object["amount"].get<unsigned int>();
                float spawnInterval = object["spawnInterval"].get<float>();
                const nlohmann::json &components = object["entityComponents"];

                registry.addComponent(entity, COMPONENT::entity_spawner_cmp{
                    amount,
                    spawnInterval,
                    components.dump()
                });

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for life_time");
            }
        }
    },
    // ############################# SIMULATION ################################
    // health component.
    {
        "health",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("points") || !object.contains("maxPoints")) {
                throw ParameterException("the health component must have points and maxPoints fields");
            }
            try {
                uint32_t points = object["points"].get<uint32_t>();
                uint32_t maxPoints = object["maxPoints"].get<uint32_t>();

                registry.addComponent(entity, COMPONENT::health{points, maxPoints});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for health");
            }
        }
    },
    // health component.
    {
        "regen",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("rate")) {
                throw ParameterException("the regen component must have the rate field");
            }
            try {
                uint32_t rate = object["rate"].get<uint32_t>();

                registry.addComponent(entity, COMPONENT::regen{rate});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for regen");
            }
        }
    },
    // decay component.
    {
        "decay",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("rate")) {
                throw ParameterException("the decay component must have the rate field");
            }
            try {
                uint32_t rate = object["rate"].get<uint32_t>();

                registry.addComponent(entity, COMPONENT::decay{rate});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for decay");
            }
        }
    },
    // Transform2D component.
    {
        "transform2d",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                Vector2 pos = {
                    object.value("x", 0.0f),
                    object.value("y", 0.0f)
                };
                float rotation = object.value("rotation", 0.0f);
                Vector2 scale = {
                    object.value("scaleX", 1.0f),
                    object.value("scaleY", 1.0f)
                };

                registry.addComponent(entity, COMPONENT::transform2d{pos, rotation, scale});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for transform2d");
            }
        }
    },
    // Shape Renderer component.
    {
        "shape_renderer",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                float width = object.value("width", 50.0f);
                float height = object.value("height", 50.0f);
                Color color = {
                    static_cast<unsigned char>(object.value("r", 255)),
                    static_cast<unsigned char>(object.value("g", 255)),
                    static_cast<unsigned char>(object.value("b", 255)),
                    static_cast<unsigned char>(object.value("a", 255))
                };

                registry.addComponent(entity, COMPONENT::shape_renderer{width, height, color});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for shape_renderer");
            }
        }
    },
    // Text Renderer component.
    {
        "text_renderer",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("text")) {
                throw ParameterException("the text_renderer component must have a text field");
            }

            try {
                std::string text = object["text"].get<std::string>();
                int fontSize = object.value("fontSize", 20);
                Color color = {
                    static_cast<unsigned char>(object.value("r", 255)),
                    static_cast<unsigned char>(object.value("g", 255)),
                    static_cast<unsigned char>(object.value("b", 255)),
                    static_cast<unsigned char>(object.value("a", 255))
                };

                registry.addComponent(entity, COMPONENT::text_renderer{text, fontSize, color});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for text_renderer");
            }
        }
    },
    // Audio Source component.
    {
        "audio_source",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the audio_source component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();
                float volume = object.value("volume", 1.0f);
                float pitch = object.value("pitch", 1.0f);

                registry.addComponent(entity, COMPONENT::audio_source{path, volume, pitch});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for audio_source");
            }
        }
    },
    // Music Stream component.
    {
        "music_stream",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the music_stream component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();
                float volume = object.value("volume", 1.0f);
                bool loop = object.value("loop", true);

                registry.addComponent(entity, COMPONENT::music_stream{path, volume, loop});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for music_stream");
            }
        }
    },
    // Audio Mixer component.
    {
        "audio_mixer",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                float masterVolume = object.value("masterVolume", 1.0f);
                float musicVolume = object.value("musicVolume", 0.7f);
                float sfxVolume = object.value("sfxVolume", 0.8f);
                float voiceVolume = object.value("voiceVolume", 1.0f);
                float ambientVolume = object.value("ambientVolume", 0.5f);

                COMPONENT::audio_mixer mixer;
                mixer.masterVolume = masterVolume;
                mixer.musicVolume = musicVolume;
                mixer.sfxVolume = sfxVolume;
                mixer.voiceVolume = voiceVolume;
                mixer.ambientVolume = ambientVolume;

                registry.addComponent(entity, std::move(mixer));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for audio_mixer");
            }
        }
    },
    // UI Button component.
    {
        "ui_button",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y") || 
                !object.contains("width") || !object.contains("height")) {
                throw ParameterException("the ui_button component must have x, y, width, and height fields");
            }

            try {
                Rectangle bounds = {
                    object["x"].get<float>(),
                    object["y"].get<float>(),
                    object["width"].get<float>(),
                    object["height"].get<float>()
                };
                std::string text = object.value("text", "Button");

                registry.addComponent(entity, COMPONENT::ui_button{bounds, text});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_button");
            }
        }
    },
    // UI Label component.
    {
        "ui_label",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y") || !object.contains("text")) {
                throw ParameterException("the ui_label component must have x, y, and text fields");
            }

            try {
                Vector2 pos = {
                    object["x"].get<float>(),
                    object["y"].get<float>()
                };
                std::string text = object["text"].get<std::string>();
                Color color = {
                    static_cast<unsigned char>(object.value("r", 255)),
                    static_cast<unsigned char>(object.value("g", 255)),
                    static_cast<unsigned char>(object.value("b", 255)),
                    static_cast<unsigned char>(object.value("a", 255))
                };
                int fontSize = object.value("fontSize", 20);

                registry.addComponent(entity, COMPONENT::ui_label{pos, text, color, fontSize});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_label");
            }
        }
    },
    // UI Slider component.
    {
        "ui_slider",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y") || 
                !object.contains("width") || !object.contains("height")) {
                throw ParameterException("the ui_slider component must have x, y, width, and height fields");
            }

            try {
                Rectangle bounds = {
                    object["x"].get<float>(),
                    object["y"].get<float>(),
                    object["width"].get<float>(),
                    object["height"].get<float>()
                };
                float minValue = object.value("min", 0.0f);
                float maxValue = object.value("max", 100.0f);
                float currentValue = object.value("value", 50.0f);

                registry.addComponent(entity, COMPONENT::ui_slider{bounds, minValue, maxValue, currentValue});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_slider");
            }
        }
    },
    // UI Panel component.
    {
        "ui_panel",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y") || 
                !object.contains("width") || !object.contains("height")) {
                throw ParameterException("the ui_panel component must have x, y, width, and height fields");
            }

            try {
                Rectangle bounds = {
                    object["x"].get<float>(),
                    object["y"].get<float>(),
                    object["width"].get<float>(),
                    object["height"].get<float>()
                };
                Color bgColor = {
                    static_cast<unsigned char>(object.value("bgR", 30)),
                    static_cast<unsigned char>(object.value("bgG", 30)),
                    static_cast<unsigned char>(object.value("bgB", 30)),
                    static_cast<unsigned char>(object.value("bgA", 200))
                };

                registry.addComponent(entity, COMPONENT::ui_panel{bounds, bgColor});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_panel");
            }
        }
    },
    // UI Focus component.
    {
        "ui_focus",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                bool hasFocus = object.value("hasFocus", false);
                int tabIndex = object.value("tabIndex", 0);

                registry.addComponent(entity, COMPONENT::ui_focus{hasFocus, tabIndex});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_focus");
            }
        }
    }
};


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
