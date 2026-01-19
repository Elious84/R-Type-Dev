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
#include "graph_effects.hpp"
#include "ui_pause_menu.hpp"
#include "logic_game_state.hpp"

const std::unordered_map<
    std::string,
    std::function<void (rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &, const nlohmann::json &)>
> rtype::engine::ConfigLoader::_factory = {
    // Position component.
    {
        "position",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw rtype::engine::ParameterException("the position component must have x and y fields");
            }
            try {
                float x = object["x"].get<float>();
                float y = object["y"].get<float>();

                loader._registry.addComponent(entity, COMPONENT::position{x, y});
                loader._registry.addComponent(entity, COMPONENT::proposed_position{x, y});
            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for position");
            }
        }
    },
    // Velocity component.
    {
        "velocity",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("x") || !object.contains("y")) {
                throw rtype::engine::ParameterException("the velocity component must have x and y fields");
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
                throw rtype::engine::ParameterException("the drawable component must have width, height, r, g, and b fields");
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
                throw rtype::engine::ParameterException("the script component must have a file field");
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
    // Trigger component (pass-through collisions).
    {
        "trigger",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                loader._registry.addComponent(entity, COMPONENT::trigger{});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for trigger");
            }
        }
    },
    // Static body component (cannot be pushed by collisions).
    {
        "static_body",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                loader._registry.addComponent(entity, COMPONENT::static_body{});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for static_body");
            }
        }
    },
    // Rectangular hitbox component.
    {
        "rectangular_hitbox",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("height") || !object.contains("width")) {
                throw rtype::engine::ParameterException("the rectangular hitbox component must have height and width fields");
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
                throw rtype::engine::ParameterException("the circular hitbox component must have radius field");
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
                throw rtype::engine::ParameterException("the layer component must have ids field");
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
                throw rtype::engine::ParameterException("the mask component must have ids field");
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
                throw rtype::engine::ParameterException("the mask component must have time field");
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
                throw rtype::engine::ParameterException("the entity_spawner component must have amount, spawnInterval and entityComponents fields");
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
                throw rtype::engine::ParameterException("the health component must have points and maxPoints fields");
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
                throw rtype::engine::ParameterException("the regen component must have the rate field");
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
                throw rtype::engine::ParameterException("the decay component must have the rate field");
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
                throw rtype::engine::ParameterException("the text_renderer component must have a text field");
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
                throw rtype::engine::ParameterException("the audio_source component must have a path field");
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
                throw rtype::engine::ParameterException("the music_stream component must have a path field");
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
                throw rtype::engine::ParameterException("the ui_button component must have x, y, width, and height fields");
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
                throw rtype::engine::ParameterException("the ui_label component must have x, y, and text fields");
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
                throw rtype::engine::ParameterException("the ui_slider component must have x, y, width, and height fields");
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
                throw rtype::engine::ParameterException("the ui_panel component must have x, y, width, and height fields");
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
                throw rtype::engine::ParameterException("the sprite component must have a path field");
            }

            try {
                std::string path = object["path"].get<std::string>();

                // Handle optional source rectangle for sprite sheets
                // Support both formats: sourceRect (x, y, width, height) and srcX/srcY/srcWidth/srcHeight
                Rectangle sourceRect = {0, 0, 0, 0};
                bool hasSourceRect = false;

                if (object.contains("sourceRect")) {
                    const auto& srcRect = object["sourceRect"];
                    sourceRect = {
                        srcRect.value("x", 0.0f),
                        srcRect.value("y", 0.0f),
                        srcRect.value("width", 0.0f),
                        srcRect.value("height", 0.0f)
                    };
                    hasSourceRect = true;
                } else if (object.contains("srcX") || object.contains("srcY") ||
                          object.contains("srcWidth") || object.contains("srcHeight")) {
                    // Support srcX, srcY, srcWidth, srcHeight format
                    sourceRect = {
                        object.value("srcX", 0.0f),
                        object.value("srcY", 0.0f),
                        object.value("srcWidth", 0.0f),
                        object.value("srcHeight", 0.0f)
                    };
                    hasSourceRect = true;
                }

                if (hasSourceRect) {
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
    },
    // Particle Emitter component.
    {
        "particle_emitter",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                COMPONENT::particle_emitter emitter;

                // Velocity settings
                emitter.velocity = {
                    object.value("velocityX", 0.0f),
                    object.value("velocityY", 0.0f)
                };
                emitter.velocityVariation = {
                    object.value("velocityVarX", 100.0f),
                    object.value("velocityVarY", 100.0f)
                };

                // Gravity
                emitter.gravity = {
                    object.value("gravityX", 0.0f),
                    object.value("gravityY", 100.0f)
                };

                // Lifetime settings
                emitter.lifetime = object.value("lifetime", 1.0f);
                emitter.lifetimeVariation = object.value("lifetimeVar", 0.2f);

                // Emission settings
                emitter.emissionRate = object.value("emissionRate", 10.0f);
                emitter.maxParticles = object.value("maxParticles", 100);

                // Color settings
                emitter.startColor = {
                    static_cast<unsigned char>(object.value("startR", 255)),
                    static_cast<unsigned char>(object.value("startG", 200)),
                    static_cast<unsigned char>(object.value("startB", 50)),
                    static_cast<unsigned char>(object.value("startA", 255))
                };
                emitter.endColor = {
                    static_cast<unsigned char>(object.value("endR", 255)),
                    static_cast<unsigned char>(object.value("endG", 50)),
                    static_cast<unsigned char>(object.value("endB", 0)),
                    static_cast<unsigned char>(object.value("endA", 0))
                };

                // Size settings
                emitter.startSize = object.value("startSize", 10.0f);
                emitter.endSize = object.value("endSize", 2.0f);

                // Shape (0=CIRCLE, 1=RECTANGLE, 2=PIXEL, 3=RING, 4=TRIANGLE)
                int shapeInt = object.value("shape", 0);
                emitter.shape = static_cast<COMPONENT::ParticleShape>(shapeInt);

                // Behavior flags
                emitter.active = object.value("active", true);
                emitter.oneShot = object.value("oneShot", true);
                emitter.burst = object.value("burst", true);

                loader._registry.addComponent(entity, std::move(emitter));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for particle_emitter");
            }
        }
    },
    // Pause State component (singleton-like for global pause state).
    {
        "pause_state",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &) {
            try {
                std::cout << "DEBUG: Creating pause_state component for entity " << entity << std::endl;
                loader._registry.addComponent(entity, COMPONENT::pause_state{});
                std::cout << "DEBUG: pause_state component created successfully" << std::endl;
            } catch (const nlohmann::json::exception &) {
                std::cerr << "ERROR: Failed to create pause_state component" << std::endl;
                throw TypeException("one or many fields are not of the required type for pause_state");
            }
        }
    },
    // UI Menu Tag component (marks which menu an entity belongs to).
    {
        "ui_menu_tag",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                int menuId = object.value("menu", 0);
                int zIndex = object.value("zIndex", 0);

                COMPONENT::MenuState menu = static_cast<COMPONENT::MenuState>(menuId);
                loader._registry.addComponent(entity, COMPONENT::ui_menu_tag{menu, zIndex});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_menu_tag");
            }
        }
    },
    // UI Button Action component (action identifier for button callbacks).
    {
        "ui_button_action",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("action")) {
                throw rtype::engine::ParameterException("the ui_button_action component must have an action field");
            }

            try {
                std::string actionId = object["action"].get<std::string>();
                loader._registry.addComponent(entity, COMPONENT::ui_button_action{actionId});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_button_action");
            }
        }
    },
    // UI Slider Binding component (binds slider to volume control).
    {
        "ui_slider_binding",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                std::string bindingType = object.value("binding", "custom");
                std::string customId = object.value("customId", "");

                COMPONENT::ui_slider_binding::BindingType type = COMPONENT::ui_slider_binding::BindingType::CUSTOM;
                if (bindingType == "master") {
                    type = COMPONENT::ui_slider_binding::BindingType::MASTER_VOLUME;
                } else if (bindingType == "music") {
                    type = COMPONENT::ui_slider_binding::BindingType::MUSIC_VOLUME;
                } else if (bindingType == "sfx") {
                    type = COMPONENT::ui_slider_binding::BindingType::SFX_VOLUME;
                }

                loader._registry.addComponent(entity, COMPONENT::ui_slider_binding{type, customId});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_slider_binding");
            }
        }
    },
    // UI Control Binding component (for rebindable controls display).
    {
        "ui_control_binding",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            if (!object.contains("actionName")) {
                throw rtype::engine::ParameterException("the ui_control_binding component must have an actionName field");
            }

            try {
                std::string actionName = object["actionName"].get<std::string>();
                int keyCode = object.value("keyCode", 0);

                loader._registry.addComponent(entity, COMPONENT::ui_control_binding{actionName, keyCode});

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for ui_control_binding");
            }
        }
    },
    // Game State component (win/lose tracking).
    {
        "game_state",
        [](rtype::engine::ConfigLoader &loader, const rtype::engine::Entity &entity, const nlohmann::json &object) {
            try {
                COMPONENT::game_state gameState;

                // Parse initial state (default: PLAYING)
                std::string stateStr = object.value("state", "PLAYING");
                if (stateStr == "WON") {
                    gameState.state = COMPONENT::GameStateType::WON;
                } else if (stateStr == "LOST") {
                    gameState.state = COMPONENT::GameStateType::LOST;
                } else {
                    gameState.state = COMPONENT::GameStateType::PLAYING;
                }

                // Scene IDs for win/lose transitions
                gameState.winSceneId = object.value("winSceneId", 0);
                gameState.loseSceneId = object.value("loseSceneId", 0);

                // Transition delay (time before switching scenes)
                gameState.transitionDelay = object.value("transitionDelay", 0.0f);

                loader._registry.addComponent(entity, std::move(gameState));

            } catch (const nlohmann::json::exception &) {
                throw TypeException("one or many fields are not of the required type for game_state");
            }
        }
    }
};
