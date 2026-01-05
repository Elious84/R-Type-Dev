/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader - Component Factory
**
** ECS ARCHITECTURE NOTES:
** =======================
** The factory now uses ResourceManager for loading graphics resources.
** When a sprite or animated_sprite is created from JSON, we:
** 1. Load the texture via ResourceManager (returns a handle)
** 2. Store the handle in the component
** 3. The actual texture stays in ResourceManager
**
** This means:
** - Textures are shared across entities using the same image
** - Components are pure data (just handles + metadata)
** - Resource cleanup is handled by ResourceManager
*/

#include "ConfigLoader.hpp"
#include "ResourceManager.hpp"
#include "logic_entity_spawner_cmp.hpp"
#include "net_data_inputs.hpp"

const std::unordered_map<
    std::string,
    std::function<void (rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &, const nlohmann::json &)>
> rtype::engine::ConfigLoader::_factory = {
    // Position component.
    {
        "position",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw ParameterException("the position component must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                loader._registry.addComponent(entity, COMPONENT::position{x, y});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for position");
            }
        }
    },
    // Proposed position component.
    {
        "proposed_position",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw ParameterException("the proposed_position component must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                loader._registry.addComponent(entity, COMPONENT::proposed_position{x, y});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for proposed_position");
            }
        }
    },
    // Velocity component.
    {
        "velocity",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw ParameterException("the velocity component must have x and y fields");
            }

            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                loader._registry.addComponent(entity, COMPONENT::velocity{x, y});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for velocity");
            }
        }
    },
    // Controllable component.
    {
        "controllable",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                loader._registry.addComponent(entity, COMPONENT::controllable{});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for controllable");
            }
        }
    },
    // Drawable component.
    {
        "drawable",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::drawable(w, h, color));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for drawable");
            }
        }
    },
    // ############################# GRAPHICS ################################
    // Sprite component - NEW: Uses ResourceManager
    {
        "sprite",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the sprite component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();

                // Load texture via ResourceManager
                // Note: path should be a full relative path from the engine working directory
                auto& rm = resource::ResourceManager::instance();
                resource::TextureHandle handle = rm.loadTexture(path);

                if (!handle.isValid()) {
                    throw ParameterException("Failed to load texture: " + path);
                }

                // Get texture dimensions for source rectangle
                auto [width, height] = rm.getTextureSize(handle);

                // Default source is full texture, can be overridden
                Rectangle source = {
                    object.value("sourceX", 0.0f),
                    object.value("sourceY", 0.0f),
                    object.value("sourceWidth", static_cast<float>(width)),
                    object.value("sourceHeight", static_cast<float>(height))
                };

                // Parse optional tint color
                Color tint = {
                    static_cast<unsigned char>(object.value("r", 255)),
                    static_cast<unsigned char>(object.value("g", 255)),
                    static_cast<unsigned char>(object.value("b", 255)),
                    static_cast<unsigned char>(object.value("a", 255))
                };

                loader._registry.addComponent(entity, COMPONENT::sprite{handle, source, tint});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for sprite");
            }
        }
    },
    // Tiled Sprite component - NEW: Uses ResourceManager
    {
        "tiled_sprite",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the tiled_sprite component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();

                auto& rm = resource::ResourceManager::instance();
                resource::TextureHandle handle = rm.loadTexture(path);

                if (!handle.isValid()) {
                    throw ParameterException("Failed to load texture: " + path);
                }

                auto [width, height] = rm.getTextureSize(handle);

                Vector2 tileSize = {
                    object.value("tileWidth", static_cast<float>(width)),
                    object.value("tileHeight", static_cast<float>(height))
                };

                Vector2 repeatCount = {
                    object.value("repeatX", 1.0f),
                    object.value("repeatY", 1.0f)
                };

                COMPONENT::tiled_sprite tiled{handle, tileSize, repeatCount};

                // Optional tint
                if (object.contains("r")) {
                    tiled.tint = {
                        static_cast<unsigned char>(object.value("r", 255)),
                        static_cast<unsigned char>(object.value("g", 255)),
                        static_cast<unsigned char>(object.value("b", 255)),
                        static_cast<unsigned char>(object.value("a", 255))
                    };
                }

                loader._registry.addComponent(entity, std::move(tiled));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for tiled_sprite");
            }
        }
    },
    // Animated Sprite component - NEW: Uses ResourceManager
    {
        "animated_sprite",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path") || !object.contains("frameWidth") ||
                !object.contains("frameHeight") || !object.contains("frameCount")) {
                throw ParameterException("the animated_sprite component must have path, frameWidth, frameHeight, and frameCount fields");
            }

            try {
                std::string path = object["path"].get<std::string>();

                auto& rm = resource::ResourceManager::instance();
                resource::TextureHandle handle = rm.loadTexture(path);

                if (!handle.isValid()) {
                    throw ParameterException("Failed to load texture: " + path);
                }

                int frameWidth = object["frameWidth"].get<int>();
                int frameHeight = object["frameHeight"].get<int>();
                int frameCount = object["frameCount"].get<int>();

                // Calculate frames per row from texture width
                auto [texWidth, texHeight] = rm.getTextureSize(handle);
                int framesPerRow = object.value("framesPerRow", texWidth / frameWidth);

                float fps = object.value("fps", 10.0f);

                COMPONENT::animated_sprite anim{handle, frameWidth, frameHeight, frameCount, framesPerRow, fps};

                // Optional settings
                anim.loop = object.value("loop", true);
                anim.playing = object.value("playing", true);

                if (object.contains("r")) {
                    anim.tint = {
                        static_cast<unsigned char>(object.value("r", 255)),
                        static_cast<unsigned char>(object.value("g", 255)),
                        static_cast<unsigned char>(object.value("b", 255)),
                        static_cast<unsigned char>(object.value("a", 255))
                    };
                }

                loader._registry.addComponent(entity, std::move(anim));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for animated_sprite");
            }
        }
    },
    // Script component.
    {
        "script",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("file")) {
                throw ParameterException("the script component must have a file field");
            }

            try {
                std::string filePath = object["file"].get<std::string>();

                loader._registry.addComponent(entity, COMPONENT::script{loader._scriptDir + filePath});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for script");
            }
        }
    },
    // Collision component.
    {
        "collision",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                loader._registry.addComponent(entity, COMPONENT::collision{entity});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for collision");
            }
        }
    },
    // Rectangular hitbox component.
    {
        "rectangular_hitbox",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("height") || !object.contains("width")) {
                throw ParameterException("the rectangular hitbox component must have height and width fields");
            }

            try {
                unsigned int height = object["height"].get<unsigned int>();
                unsigned int width = object["width"].get<unsigned int>();

                loader._registry.addComponent(entity, COMPONENT::rectangular_hitbox{height, width});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for rectangular hitbox");
            }
        }
    },
    // Layer component.
    {
        "layer",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("ids")) {
                throw ParameterException("the layer component must have ids field");
            }

            try {
                std::list<unsigned int> list;

                for (nlohmann::json::const_iterator id = object["ids"].begin(); id != object["ids"].end(); id++) {
                    list.push_back(id->get<unsigned int>());
                }

                loader._registry.addComponent(entity, COMPONENT::layer{list});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for layer");
            }
        }
    },
    // Mask component.
    {
        "mask",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::mask{list});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for mask");
            }
        }
    },
    // ############################# LOGIC ################################
    // elapsed_time component.
    {
        "elapsed_time",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                loader._registry.addComponent(entity, COMPONENT::elapsed_time{});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for elapsed_time");
            }
        }
    },
    // life_time component.
    {
        "life_time",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("time")) {
                throw ParameterException("the mask component must have time field");
            }
            try {
                loader._registry.addComponent(entity, COMPONENT::life_time{object["time"].get<float>()});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for life_time");
            }
        }
    },
    // entity_spawner component.
    {
        "entity_spawner",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("amount") || !object.contains("spawnInterval") || !object.contains("entityComponents")) {
                throw ParameterException("the entity_spawner component must have amount, spawnInterval and entityComponents fields");
            }
            try {
                unsigned int amount = object["amount"].get<unsigned int>();
                float spawnInterval = object["spawnInterval"].get<float>();
                const nlohmann::json &components = object["entityComponents"];

                loader._registry.addComponent(entity, COMPONENT::entity_spawner_cmp{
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
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("points") || !object.contains("maxPoints")) {
                throw ParameterException("the health component must have points and maxPoints fields");
            }
            try {
                uint32_t points = object["points"].get<uint32_t>();
                uint32_t maxPoints = object["maxPoints"].get<uint32_t>();

                loader._registry.addComponent(entity, COMPONENT::health{points, maxPoints});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for health");
            }
        }
    },
    // health component.
    {
        "regen",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("rate")) {
                throw ParameterException("the regen component must have the rate field");
            }
            try {
                uint32_t rate = object["rate"].get<uint32_t>();

                loader._registry.addComponent(entity, COMPONENT::regen{rate});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for regen");
            }
        }
    },
    // decay component.
    {
        "decay",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("rate")) {
                throw ParameterException("the decay component must have the rate field");
            }
            try {
                uint32_t rate = object["rate"].get<uint32_t>();

                loader._registry.addComponent(entity, COMPONENT::decay{rate});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for decay");
            }
        }
    },
    // Transform2D component.
    {
        "transform2d",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::transform2d{pos, rotation, scale});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for transform2d");
            }
        }
    },
    // Shape Renderer component.
    {
        "shape_renderer",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                float width = object.value("width", 50.0f);
                float height = object.value("height", 50.0f);
                Color color = {
                    static_cast<unsigned char>(object.value("r", 255)),
                    static_cast<unsigned char>(object.value("g", 255)),
                    static_cast<unsigned char>(object.value("b", 255)),
                    static_cast<unsigned char>(object.value("a", 255))
                };

                loader._registry.addComponent(entity, COMPONENT::shape_renderer{width, height, color});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for shape_renderer");
            }
        }
    },
    // Text Renderer component.
    {
        "text_renderer",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                // Optionally load custom font
                resource::FontHandle fontHandle{};
                if (object.contains("font")) {
                    std::string fontPath = object["font"].get<std::string>();
                    auto& rm = resource::ResourceManager::instance();
                    fontHandle = rm.loadFont(fontPath, fontSize);
                }

                COMPONENT::text_renderer textComp{text, fontHandle, fontSize, color};
                loader._registry.addComponent(entity, std::move(textComp));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for text_renderer");
            }
        }
    },
    // Audio Source component.
    {
        "audio_source",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the audio_source component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();
                float volume = object.value("volume", 1.0f);
                float pitch = object.value("pitch", 1.0f);

                loader._registry.addComponent(entity, COMPONENT::audio_source{path, volume, pitch});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for audio_source");
            }
        }
    },
    // Music Stream component.
    {
        "music_stream",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the music_stream component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();
                float volume = object.value("volume", 1.0f);
                bool loop = object.value("loop", true);

                loader._registry.addComponent(entity, COMPONENT::music_stream{path, volume, loop});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for music_stream");
            }
        }
    },
    // Audio Mixer component.
    {
        "audio_mixer",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, std::move(mixer));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for audio_mixer");
            }
        }
    },
    // UI Button component.
    {
        "ui_button",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::ui_button{bounds, text});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_button");
            }
        }
    },
    // UI Label component.
    {
        "ui_label",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::ui_label{pos, text, color, fontSize});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_label");
            }
        }
    },
    // UI Slider component.
    {
        "ui_slider",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::ui_slider{bounds, minValue, maxValue, currentValue});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_slider");
            }
        }
    },
    // UI Panel component.
    {
        "ui_panel",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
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

                loader._registry.addComponent(entity, COMPONENT::ui_panel{bounds, bgColor});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_panel");
            }
        }
    },
    // UI Focus component.
    {
        "ui_focus",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                bool hasFocus = object.value("hasFocus", false);
                int tabIndex = object.value("tabIndex", 0);

                loader._registry.addComponent(entity, COMPONENT::ui_focus{hasFocus, tabIndex});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_focus");
            }
        }
    }
};
