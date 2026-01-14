/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#include "utl_scripts_sys.hpp"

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
    this->_lua.open_libraries(sol::lib::base, sol::lib::math);
    this->addComponentsUserTypes();
    this->setComponentGetters(registry);
    this->setLuaFunctions();
}

void SYS::Scripts::setLuaFunctions()
{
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
    float delta, const containers::hybrid_array<COMPONENT::controllable> &ctrlbs) {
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
    const containers::hybrid_array<COMPONENT::controllable> &ctrlbs) {
    std::unordered_map<std::string, sol::protected_function> &file_functions = this->_cache[file_path]._functions;

    if (file_functions.find("on_update") != file_functions.end()) {
        this->exec_on_update_function(file_functions["on_update"], entity_id, delta);
    }
    if (file_functions.find("input_manager") != file_functions.end()) {
        this->exec_input_manager_function(file_functions["input_manager"], entity_id, delta, ctrlbs);
    }
}

void SYS::Scripts::scripts_system(float delta,
    const containers::hybrid_array<COMPONENT::script> &scripts,
    const containers::hybrid_array<COMPONENT::controllable> &ctrlbs)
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
    this->_lua.new_usertype<SYS::Scripts::PositionProxy>("Position",
        "x", sol::property(
            &SYS::Scripts::PositionProxy::get_x,
            &SYS::Scripts::PositionProxy::set_x
        ),
        "y", sol::property(
            &SYS::Scripts::PositionProxy::get_y,
            &SYS::Scripts::PositionProxy::set_y
        )
    );
    this->_lua.new_usertype<SYS::Scripts::VelocityProxy>("Velocity",
        "x", sol::property(
            &SYS::Scripts::VelocityProxy::get_x,
            &SYS::Scripts::VelocityProxy::set_x
        ),
        "y", sol::property(
            &SYS::Scripts::VelocityProxy::get_y,
            &SYS::Scripts::VelocityProxy::set_y
        )
    );
    this->_lua.new_usertype<SYS::Scripts::ElapsedTimeProxy>("ElapsedTime",
        "now", sol::property(
            &SYS::Scripts::ElapsedTimeProxy::get_now
        )
    );
    this->_lua.new_usertype<SYS::Scripts::DrawableProxy>("Drawable",
        "width", sol::property(
            &SYS::Scripts::DrawableProxy::get_width,
            &SYS::Scripts::DrawableProxy::set_width
        ),
        "height", sol::property(
            &SYS::Scripts::DrawableProxy::get_height,
            &SYS::Scripts::DrawableProxy::set_height
        )
    );
    this->_lua.new_usertype<SYS::Scripts::CollisionProxy>("Collision",
        "entityId", sol::property(
            &SYS::Scripts::CollisionProxy::get_entityId
        ),
        "x", sol::property(
            &SYS::Scripts::CollisionProxy::get_x
        ),
        "y", sol::property(
            &SYS::Scripts::CollisionProxy::get_y
        ),
        "toi", sol::property(
            &SYS::Scripts::CollisionProxy::get_toi
        )
    );
    this->_lua.new_usertype<SYS::Scripts::SpriteProxy>("Sprite",
        "srcX", sol::property(
            &SYS::Scripts::SpriteProxy::get_srcX,
            &SYS::Scripts::SpriteProxy::set_srcX
        ),
        "srcY", sol::property(
            &SYS::Scripts::SpriteProxy::get_srcY,
            &SYS::Scripts::SpriteProxy::set_srcY
        ),
        "srcWidth", sol::property(
            &SYS::Scripts::SpriteProxy::get_srcWidth
        ),
        "srcHeight", sol::property(
            &SYS::Scripts::SpriteProxy::get_srcHeight
        )
    );
}

void SYS::Scripts::setComponentGetters(rtype::engine::Registry &registry)
{
    this->bindComponentGetters<COMPONENT::position, SYS::Scripts::PositionProxy>(registry, "position");
    this->bindComponentGetters<COMPONENT::velocity, SYS::Scripts::VelocityProxy>(registry, "velocity");
    this->bindComponentGetters<COMPONENT::elapsed_time, SYS::Scripts::ElapsedTimeProxy>(registry, "elapsed_time");
    this->bindComponentGetters<COMPONENT::drawable, SYS::Scripts::DrawableProxy>(registry, "drawable");
    this->bindComponentGetters<COMPONENT::collision, SYS::Scripts::CollisionProxy>(registry, "collision");
    this->bindComponentGetters<COMPONENT::sprite, SYS::Scripts::SpriteProxy>(registry, "sprite");
}
