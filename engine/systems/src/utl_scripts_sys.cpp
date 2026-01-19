/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#include "utl_scripts_sys.hpp"
#include "Events.hpp"
#include "sim_layer.hpp"
#include "inp_key_bindings.hpp"

SYS::Scripts::ScriptException::ScriptException(const std::string &exception) noexcept :
    Exception(exception)
{
}

SYS::Scripts::Scripts(rtype::engine::Registry &registry, bool can_act_on_registry, rtype::engine::ConfigLoader &loader) :
    _registry(registry),
    _can_act_on_registry(can_act_on_registry),
    _loader(loader)
{
    // Libraries available in Lua script.
    this->_lua.open_libraries(sol::lib::base, sol::lib::math, sol::lib::string);
    this->addComponentsUserTypes();
    this->setComponentGetters(registry);
    this->setLuaFunctions();
}

void SYS::Scripts::setLuaFunctions()
{
    // Register EventType enum
    this->_lua.new_enum("EventType",
        "Collision", SYS::Scripts::EventType::Collision,
        "ChangeScene", SYS::Scripts::EventType::ChangeScene,
        "ScoreInt", SYS::Scripts::EventType::ScoreInt
    );

    this->_lua.set_function("spawn", [&](std::string config) -> void {
        if (!this->_can_act_on_registry) {
            return;
        }

        rtype::engine::Entity entity = this->_registry.spawnEntity();

        this->_loader.loadComponentsConfig(config, entity);
    });
    this->_lua.set_function("kill", [&](size_t entityId) -> void {
        if (!this->_can_act_on_registry) {
            return;
        }

        this->_registry.killEntity(entityId);
    });
    this->_lua.set_function("get_entities_by_layer", [&](unsigned int layerId, sol::this_state ts) -> sol::table {
        sol::state_view lua(ts);
        sol::table result = lua.create_table();

        const auto &layers = this->_registry.getComponents<COMPONENT::layer>();
        int index = 1;
        for (size_t i = 0; i < layers.size(); ++i) {
            if (layers[i].has_value()) {
                for (const auto &id : layers[i].value().layerIds) {
                    if (id == layerId) {
                        result[index++] = i;
                        break;
                    }
                }
            }
        }
        return result;
    });
    this->_lua.set_function("read_events", [this](EVENT_T type, sol::this_state ts) -> sol::object {
        sol::state_view lua(ts);
        rtype::engine::LetterBox &letterBox = this->_registry.getLetterBox();
        sol::table eventsTable = lua.create_table();

        switch (type) {
            case EVENT_T::Collision:
                {
                    const std::vector<rtype::engine::event::collision> &events
                        = letterBox.read<rtype::engine::event::collision>();

                    for (const rtype::engine::event::collision &e : events) {
                        eventsTable.add(e);
                    }
                }
                break;

            case EVENT_T::ChangeScene:
                {
                    const std::vector<rtype::engine::event::changeScene> &events
                        = letterBox.read<rtype::engine::event::changeScene>();

                    for (const rtype::engine::event::changeScene &e : events) {
                        eventsTable.add(e);
                    }
                }
                break;

            case EVENT_T::ScoreInt:
                {
                    const std::vector<rtype::engine::event::scoreInt> &events
                        = letterBox.read<rtype::engine::event::scoreInt>();

                    for (const rtype::engine::event::scoreInt &e : events) {
                        eventsTable.add(e);
                    }
                }
                break;

            default:
                break;
        }
        return sol::make_object(lua, eventsTable);
    });
    this->_lua.set_function("publish_event", [this](sol::object event_data) {
        if (!this->_can_act_on_registry) {
            return;
        }

        rtype::engine::LetterBox &letterBox = this->_registry.getLetterBox();

        if (event_data.is<E_EVENT::collision>()) {
            letterBox.publish<E_EVENT::collision>(event_data.as<E_EVENT::collision>());
            return;
        }
        if (event_data.is<E_EVENT::changeScene>()) {
            letterBox.publish<E_EVENT::changeScene>(event_data.as<E_EVENT::changeScene>());
            return;
        }
        if (event_data.is<E_EVENT::scoreInt>()) {
            letterBox.publish<E_EVENT::scoreInt>(event_data.as<E_EVENT::scoreInt>());
            return;
        }
        throw std::runtime_error("unknown event");
    });

    // Key bindings getter for rebindable controls
    this->_lua.set_function("get_key_binding", [](const std::string& action) -> std::optional<int> {
        int k = rtype::engine::KeyBindings::getInstance().getKey(action);
        if (k == 0) return std::nullopt;
        return k;
    });
    this->_lua.set_function("reload_scene", [this]() {
        this->_loader.reloadScene();
    });
}

bool SYS::Scripts::load_function(const std::string &file_path, const std::string &function_name) {
    rtype::engine::system::Scripts::ScriptCache &script_cache = this->_cache[file_path];
    sol::protected_function function = script_cache._env[function_name];

    if (!function.valid() || function.get_type() != sol::type::function) {
        return false;
    }
    this->_cache[file_path]._functions[function_name] = function;
    return true;
}

void SYS::Scripts::load_file(const std::string &file_path) {
    sol::environment env(this->_lua, sol::create, this->_lua.globals());
    sol::load_result script_file = this->_lua.load_file(file_path);
    sol::protected_function target = script_file;

    env.set_on(target);

    sol::protected_function_result result = target();

    if (!result.valid()) {
        sol::error err = result;

        throw ScriptException(err.what());
    }
    this->_cache[file_path] = {env, {}};
}

void SYS::Scripts::exec_on_update_function(const sol::protected_function &function, size_t entity_id, float delta) {
    sol::protected_function_result result = function(entity_id, delta);

    if (!result.valid()) {
        sol::error err = result;

        throw ScriptException(err.what());
    }
}

void SYS::Scripts::exec_input_manager_function(const sol::protected_function &function, size_t entity_id,
    float delta, const rtype::utils::hybrid_array<COMPONENT::controllable> &ctrlbs) {
    sol::protected_function_result result;
    const std::optional<COMPONENT::controllable> &ctrl = ctrlbs[entity_id];

    if (!ctrl.has_value())
        return;

    std::deque<rtype::engine::component::controllable::input> inputQueue = ctrl.value().inputs;

    if (inputQueue.empty()) {
        result = function(0, entity_id, delta);
        if (!result.valid()) {
            sol::error err = result;
            throw ScriptException(err.what());
        }
    }
    while (!inputQueue.empty()) {
        result = function(inputQueue.front().input, entity_id, delta);
        inputQueue.pop_front();
        if (!result.valid()) {
            sol::error err = result;
            throw ScriptException(err.what());
        }
    }
}

void SYS::Scripts::exec_functions(const std::string &file_path, size_t entity_id, float delta,
    const rtype::utils::hybrid_array<COMPONENT::controllable> &ctrlbs) {
    std::unordered_map<std::string, sol::protected_function> &file_functions = this->_cache[file_path]._functions;

    if (file_functions.find("on_update") != file_functions.end()) {
        this->exec_on_update_function(file_functions["on_update"], entity_id, delta);
    }
    if (file_functions.find("input_manager") != file_functions.end()) {
        this->exec_input_manager_function(file_functions["input_manager"], entity_id, delta, ctrlbs);
    }
}

void SYS::Scripts::scripts_system(float delta,
    const rtype::utils::hybrid_array<COMPONENT::script> &scripts,
    const rtype::utils::hybrid_array<COMPONENT::controllable> &ctrlbs)
{
    std::optional<sol::protected_function> function;

    for (auto &&[entity_id, script] : rtype::IndexedZipper(scripts)) {
        // If the file has not been cached, cache it.
        if (this->_cache.find(script.filePath) == this->_cache.end()) {
            this->load_file(script.filePath);
            this->load_function(script.filePath, "on_update");
            this->load_function(script.filePath, "input_manager");
        }
        this->exec_functions(script.filePath, entity_id, delta, ctrlbs);
    }
}

void SYS::Scripts::addComponentsUserTypes()
{
    // Register event types
    this->_lua.new_usertype<rtype::engine::event::collision>("CollisionEvent",
        "first", &rtype::engine::event::collision::senderId,
        "second", &rtype::engine::event::collision::colliderId
    );

    this->_lua.new_usertype<PROXY::PositionProxy>("Position",
        "x", sol::property(
            &PROXY::PositionProxy::get_x,
            &PROXY::PositionProxy::set_x
        ),
        "y", sol::property(
            &PROXY::PositionProxy::get_y,
            &PROXY::PositionProxy::set_y
        )
    );
    this->_lua.new_usertype<PROXY::VelocityProxy>("Velocity",
        "x", sol::property(
            &PROXY::VelocityProxy::get_x,
            &PROXY::VelocityProxy::set_x
        ),
        "y", sol::property(
            &PROXY::VelocityProxy::get_y,
            &PROXY::VelocityProxy::set_y
        )
    );
    this->_lua.new_usertype<PROXY::ElapsedTimeProxy>("ElapsedTime",
        "now", sol::property(
            &PROXY::ElapsedTimeProxy::get_now
        )
    );
    this->_lua.new_usertype<PROXY::DrawableProxy>("Drawable",
        "width", sol::property(
            &PROXY::DrawableProxy::get_width,
            &PROXY::DrawableProxy::set_width
        ),
        "height", sol::property(
            &PROXY::DrawableProxy::get_height,
            &PROXY::DrawableProxy::set_height
        )
    );
    this->_lua.new_usertype<PROXY::CollisionProxy>("Collision",
        "entityId", sol::property(
            &PROXY::CollisionProxy::get_entityId
        ),
        "x", sol::property(
            &PROXY::CollisionProxy::get_x
        ),
        "y", sol::property(
            &PROXY::CollisionProxy::get_y
        ),
        "toi", sol::property(
            &PROXY::CollisionProxy::get_toi
        )
    );
    this->_lua.new_usertype<PROXY::NameProxy>("Name",
        "name", sol::property(
            &PROXY::NameProxy::get_name
        )
    );
    this->_lua.new_usertype<PROXY::GroupProxy>("Group",
        "group", sol::property(
            &PROXY::GroupProxy::get_group
        )
    );
    this->_lua.new_usertype<PROXY::ScoreIntProxy>("ScoreInt",
        "get_score", &PROXY::ScoreIntProxy::get_score,
        "set_score", &PROXY::ScoreIntProxy::set_score,
        "score", sol::property(
            &PROXY::ScoreIntProxy::get_score,
            &PROXY::ScoreIntProxy::set_score
        )
    );
    this->_lua.new_usertype<PROXY::SpriteProxy>("Sprite",
        "srcX", sol::property(
            &PROXY::SpriteProxy::get_srcX,
            &PROXY::SpriteProxy::set_srcX
        ),
        "srcY", sol::property(
            &PROXY::SpriteProxy::get_srcY,
            &PROXY::SpriteProxy::set_srcY
        ),
        "srcWidth", sol::property(
            &PROXY::SpriteProxy::get_srcWidth
        ),
        "srcHeight", sol::property(
            &PROXY::SpriteProxy::get_srcHeight
        )
    );
    this->_lua.new_usertype<PROXY::LayerProxy>("Layer",
        "has_layer", &PROXY::LayerProxy::has_layer
    );
    this->_lua.new_usertype<PROXY::HitboxProxy>("Hitbox",
        "width", sol::property(
            &PROXY::HitboxProxy::get_width
        ),
        "height", sol::property(
            &PROXY::HitboxProxy::get_height
        )
    );
    this->_lua.new_enum<EventType>("EventType",
    {
        {"Collision", EVENT_T::Collision},
        {"ChangeScene", EVENT_T::ChangeScene},
        {"ScoreInt", EVENT_T::ScoreInt}
    });
    this->_lua.new_usertype<E_EVENT::changeScene>("ChangeSceneEvent",
        "scene_id", &E_EVENT::changeScene::sceneId
    );
    this->_lua.new_usertype<E_EVENT::scoreInt>("ScoreIntEvent",
        "entity_id", &E_EVENT::scoreInt::entityId,
        "score", &E_EVENT::scoreInt::score
    );
    // GameState proxy and enum
    this->_lua.new_enum<COMPONENT::GameStateType>("GameStateType",
    {
        {"PLAYING", COMPONENT::GameStateType::PLAYING},
        {"WON", COMPONENT::GameStateType::WON},
        {"LOST", COMPONENT::GameStateType::LOST}
    });
    this->_lua.new_usertype<PROXY::GameStateProxy>("GameState",
        "has_component", &PROXY::GameStateProxy::has_component,
        "state", sol::property(
            &PROXY::GameStateProxy::get_state,
            &PROXY::GameStateProxy::set_state
        ),
        "win_scene_id", sol::property(
            &PROXY::GameStateProxy::get_win_scene_id,
            &PROXY::GameStateProxy::set_win_scene_id
        ),
        "lose_scene_id", sol::property(
            &PROXY::GameStateProxy::get_lose_scene_id,
            &PROXY::GameStateProxy::set_lose_scene_id
        ),
        "state_time", sol::property(
            &PROXY::GameStateProxy::get_state_time
        ),
        "transition_delay", sol::property(
            &PROXY::GameStateProxy::get_transition_delay,
            &PROXY::GameStateProxy::set_transition_delay
        ),
        "transition_triggered", sol::property(
            &PROXY::GameStateProxy::is_transition_triggered
        )
    );
}

void SYS::Scripts::setComponentGetters(rtype::engine::Registry &registry)
{
    this->bindComponentGetters<COMPONENT::position, PROXY::PositionProxy>(registry, "position");
    this->bindComponentGetters<COMPONENT::velocity, PROXY::VelocityProxy>(registry, "velocity");
    this->bindComponentGetters<COMPONENT::elapsed_time, PROXY::ElapsedTimeProxy>(registry, "elapsed_time");
    this->bindComponentGetters<COMPONENT::drawable, PROXY::DrawableProxy>(registry, "drawable");
    this->bindComponentGetters<COMPONENT::collision, PROXY::CollisionProxy>(registry, "collision");
    this->bindComponentGetters<COMPONENT::name, PROXY::NameProxy>(registry, "name");
    this->bindComponentGetters<COMPONENT::group, PROXY::GroupProxy>(registry, "group");
    this->bindComponentGetters<COMPONENT::score_int, PROXY::ScoreIntProxy>(registry, "score_int");
    this->bindComponentGetters<COMPONENT::sprite, PROXY::SpriteProxy>(registry, "sprite");
    this->bindComponentGetters<COMPONENT::layer, PROXY::LayerProxy>(registry, "layer");
    this->bindComponentGetters<COMPONENT::rectangular_hitbox, PROXY::HitboxProxy>(registry, "hitbox");
    this->bindComponentGetters<COMPONENT::game_state, PROXY::GameStateProxy>(registry, "game_state");
}
