/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConfigLoader
*/

#include "ConfigLoader.hpp"
#include "logic_entity_spawner_cmp.hpp"
#include "net_data_inputs.hpp"
#include "graph_comp.hpp"
#include "utl_name.hpp"
#include "utl_group.hpp"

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
    // Circular hitbox component.
    {
        "circular_hitbox",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("radius")) {
                throw ParameterException("the circular hitbox component must have radius field");
            }

            try {
                unsigned int radius = object["radius"].get<unsigned int>();

                loader._registry.addComponent(entity, COMPONENT::circular_hitbox{radius});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for circular hitbox");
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
                Color color = {
                    static_cast<unsigned char>(object.value("r", 255)),
                    static_cast<unsigned char>(object.value("g", 255)),
                    static_cast<unsigned char>(object.value("b", 255)),
                    static_cast<unsigned char>(object.value("a", 255))
                };
                bool filled = object.value("filled", true);
                float thickness = object.value("thickness", 1.0f);

                std::string typeStr = object.value("type", "rectangle");
                COMPONENT::shape_renderer shape;
                shape.color = color;
                shape.filled = filled;
                shape.thickness = thickness;

                if (typeStr == "circle") {
                    shape.type = COMPONENT::shape_renderer::ShapeType::CIRCLE;
                    float radius = object.value("radius", 25.0f);
                    shape.size = {radius, radius};
                } else if (typeStr == "line") {
                    shape.type = COMPONENT::shape_renderer::ShapeType::LINE;
                    float length = object.value("length", 50.0f);
                    shape.size = {length, 0.0f};
                } else if (typeStr == "triangle") {
                    shape.type = COMPONENT::shape_renderer::ShapeType::TRIANGLE;
                    float width = object.value("width", 50.0f);
                    float height = object.value("height", 50.0f);
                    shape.size = {width, height};
                } else {
                    shape.type = COMPONENT::shape_renderer::ShapeType::RECTANGLE;
                    float width = object.value("width", 50.0f);
                    float height = object.value("height", 50.0f);
                    shape.size = {width, height};
                }

                loader._registry.addComponent(entity, std::move(shape));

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

                loader._registry.addComponent(entity, COMPONENT::text_renderer{text, fontSize, color});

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
    },
    // Sprite component.
    {
        "sprite",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("path")) {
                throw ParameterException("the sprite component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();

                // Handle optional source rectangle for sprite sheets
                if (object.contains("sourceRect")) {
                    const auto& srcRect = object["sourceRect"];
                    Rectangle sourceRect = {
                        srcRect.value("x", 0.0f),
                        srcRect.value("y", 0.0f),
                        srcRect.value("width", 0.0f),
                        srcRect.value("height", 0.0f)
                    };
                    // Use move to avoid copy (sprite is non-copyable)
                    COMPONENT::sprite spriteComp{path, sourceRect};
                    loader._registry.addComponent(entity, std::move(spriteComp));
                } else {
                    // Use move to avoid copy (sprite is non-copyable)
                    COMPONENT::sprite spriteComp{path};
                    loader._registry.addComponent(entity, std::move(spriteComp));
                }

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for sprite");
            }
        }
    },
    // Scrolling Background component.
    {
        "scrolling_background",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                Vector2 scrollSpeed = {
                    object.value("scrollSpeedX", -50.0f),
                    object.value("scrollSpeedY", 0.0f)
                };
                bool autoScroll = object.value("autoScroll", true);

                COMPONENT::scrolling_background scrollBg{scrollSpeed};
                scrollBg.autoScroll = autoScroll;
                loader._registry.addComponent(entity, std::move(scrollBg));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for scrolling_background");
            }
        }
    },
    // Name component.
    {
        "name",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                std::string name = object.value("name", "");

                loader._registry.addComponent(entity, COMPONENT::name{name});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for name");
            }
        }
    },
    // Group component.
    {
        "group",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                std::string group = object.value("group", "");

                loader._registry.addComponent(entity, COMPONENT::group{group});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for group");
            }
        }
    },
    // Score int component.
    {
        "score_int",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                long score = object.value("score", 0);

                loader._registry.addComponent(entity, COMPONENT::score_int{score});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for score");
            }
        }
    }
};
