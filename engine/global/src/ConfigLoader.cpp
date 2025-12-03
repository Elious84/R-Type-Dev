/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader
*/

#include "ConfigLoader.hpp"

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

                registry.addComponent(entity, rtype::engine::component::position{x, y});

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

                registry.addComponent(entity, rtype::engine::component::velocity{x, y});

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

                registry.addComponent(entity, rtype::engine::component::controllable{speed});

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

                int r = object["r"].get<unsigned char>();
                int g = object["g"].get<unsigned char>();
                int b = object["b"].get<unsigned char>();

                int a;

                if (object.contains("a")) {
                    a = object["a"].get<unsigned char>();
                } else {
                    a = 255;
                }

                sf::Vector2f size(w, h);
                sf::Color color(r, g, b, a);

                registry.addComponent(entity, rtype::engine::component::drawable(size, color));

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

                registry.addComponent(entity, rtype::engine::component::script{filePath});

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

                registry.addComponent(entity, rtype::engine::component::collision{xPlus, xMinus, yPlus, yMinus});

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

                registry.addComponent(entity, rtype::engine::component::rectangular_hitbox{height, width});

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

                registry.addComponent(entity, rtype::engine::component::layer{list});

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

                registry.addComponent(entity, rtype::engine::component::mask{list});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for mask");
            }
        }
    },
    // elapsed_time component.
    {
        "elapsed_time",
        [](rtype::engine::Registry &registry, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                registry.addComponent(entity, rtype::engine::component::elapsed_time{});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for elapsed_time");
            }
        }
    },
};


rtype::engine::ConfigLoader::ConfigFileException::ConfigFileException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::ConfigLoader::ConfigLoader(Registry &registry) :
    _registry(registry) {
}

void rtype::engine::ConfigLoader::loadConfig() {
    // Check if config files directory exists.
    if (!std::filesystem::exists(CONFIG_FILES_DIR)) {
        throw ConfigFileException("CONFIG_FILES_DIR not found");
    }

    // Explores every config file.
    for (const std::filesystem::directory_entry &entry : std::filesystem::directory_iterator(CONFIG_FILES_DIR)) {
        if (entry.path().extension() != ".json") {
            continue;
        }

        std::ifstream file(entry.path());

        if (!file.is_open()) {
            throw ConfigFileException("can't open file " + std::string(entry.path()));
        }

        nlohmann::json data = nlohmann::json::parse(file);

        if (!data.contains("entities") || !data["entities"].is_array()) {
            throw ConfigFileException("config file must contain an array of entities");
        }

        for (const nlohmann::json &entity : data["entities"]) {
            Entity newEntity = this->_registry.spawnEntity();

            if (!entity.contains("components") || !entity["components"].is_object()) {
                throw ConfigFileException("an entity element must contain an object of components");
            }

            for (nlohmann::json::const_iterator component = entity["components"].begin(); component != entity["components"].end(); component++) {
                // Component not found.
                if (this->_factory.find(component.key()) == this->_factory.end()) {
                    continue;
                }

                // Call the entity add function of the component
                this->_factory.at(component.key())(this->_registry, newEntity, component.value());
            }
        }
    }
}
