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
                throw ParameterException("the position componant must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                registry.registerComponent<rtype::engine::component::position>();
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
                throw ParameterException("the velocity componant must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                registry.registerComponent<rtype::engine::component::velocity>();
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
                throw ParameterException("the controllable componant must have a speed field");
            }

            try {
                float speed = object["speed"].get<float>();

                registry.registerComponent<rtype::engine::component::controllable>();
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
                throw ParameterException("the drawable componant must have width, height, r, g, and b fields");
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

                registry.registerComponent<rtype::engine::component::drawable>();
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

                registry.registerComponent<rtype::engine::component::script>();
                registry.addComponent(entity, rtype::engine::component::script{filePath});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for script");
            }
        }
    }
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

            for (nlohmann::json::const_iterator component = entity["components"].cbegin(); component != entity["components"].cend(); component++) {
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
