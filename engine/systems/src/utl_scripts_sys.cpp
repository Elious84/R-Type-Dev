/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#include "utl_scripts_sys.hpp"
#include <spdlog/spdlog.h>

const std::vector<std::string> SYS::Scripts::_functionNames = {
    "on_update",
    "input_manager"
};

SYS::Scripts::ScriptException::ScriptException(const std::string &exception) noexcept :
    Exception(exception)
{
}

SYS::Scripts::Scripts(rtype::engine::Registry &registry, rtype::engine::ConfigLoader &loader) :
    _registry(registry),
    _loader(loader),
    _frameCounter(0),
    _lastCleanupFrame(0)
{
    // Libraries available in Lua script.
    this->_lua.open_libraries(sol::lib::base, sol::lib::math);
    this->addComponentsUserTypes();
    this->setComponentGetters(registry);
    this->setLuaFunctions();
}

std::string SYS::Scripts::escapeJsonString(const std::string& str)
{
    std::string escaped;
    escaped.reserve(str.length());

    for (char c : str) {
        switch (c) {
            case '"':  escaped += "\\\""; break;
            case '\\': escaped += "\\\\"; break;
            case '\b': escaped += "\\b";  break;
            case '\f': escaped += "\\f";  break;
            case '\n': escaped += "\\n";  break;
            case '\r': escaped += "\\r";  break;
            case '\t': escaped += "\\t";  break;
            default:
                if (c >= 0 && c < 0x20) {
                    // Control characters - escape as \uXXXX
                    char buf[8];
                    snprintf(buf, sizeof(buf), "\\u%04x", static_cast<unsigned char>(c));
                    escaped += buf;
                } else {
                    escaped += c;
                }
        }
    }
    return escaped;
}

std::string SYS::Scripts::luaTableToJson(const sol::table& table)
{
    std::string json = "{";
    bool first = true;

    for (const auto& pair : table) {
        if (!first) {
            json += ",";
        }
        first = false;

        // Handle key (escape if string)
        if (pair.first.is<std::string>()) {
            json += "\"" + this->escapeJsonString(pair.first.as<std::string>()) + "\":";
        } else if (pair.first.is<int>()) {
            json += "\"" + std::to_string(pair.first.as<int>()) + "\":";
        }

        // Handle value
        sol::object value = pair.second;
        if (value.is<std::string>()) {
            json += "\"" + this->escapeJsonString(value.as<std::string>()) + "\"";
        } else if (value.is<int>()) {
            json += std::to_string(value.as<int>());
        } else if (value.is<float>()) {
            // Use fixed precision for cleaner output
            char buf[32];
            snprintf(buf, sizeof(buf), "%.6g", value.as<float>());
            json += buf;
        } else if (value.is<double>()) {
            char buf[32];
            snprintf(buf, sizeof(buf), "%.10g", value.as<double>());
            json += buf;
        } else if (value.is<bool>()) {
            json += value.as<bool>() ? "true" : "false";
        } else if (value.is<sol::table>()) {
            json += this->luaTableToJson(value.as<sol::table>());
        } else {
            json += "null";
        }
    }

    json += "}";
    return json;
}

void SYS::Scripts::setLuaFunctions()
{
    // Backward compatible: accept JSON string or Lua table
    this->_lua.set_function("spawn", [&](sol::object config) -> size_t {
        rtype::engine::Entity entity = this->_registry.spawnEntity();

        if (config.is<std::string>()) {
            // Legacy: JSON string
            this->_loader.loadComponentsConfig(config.as<std::string>(), entity);
        } else if (config.is<sol::table>()) {
            // New API: Lua table - convert to JSON
            sol::table configTable = config.as<sol::table>();
            std::string jsonConfig = this->luaTableToJson(configTable);
            this->_loader.loadComponentsConfig(jsonConfig, entity);
        }

        return entity.getId();
    });
    this->_lua.set_function("kill", [&](size_t entityId) -> void {
        this->_registry.killEntity(entityId);
    });
}

void SYS::Scripts::handleUpdateFunction(const size_t &entityI, const float delta)
{
    // Get function from entity's isolated environment
    sol::environment& env = this->_environments[entityI];
    sol::protected_function function = env[this->_functionNames[0]];
    sol::protected_function_result result;

    if (!function.valid() || function.get_type() != sol::type::function)
        return;
    // Cache function
    this->_functionsCache[entityI].insert_at(SYS::Scripts::functionType::UPDATE, function);
    // Execute function
    this->exeUpdateFunction(function, entityI, delta);
}

void SYS::Scripts::exeUpdateFunction(sol::protected_function &function, const size_t &entityI, const float delta)
{
    sol::protected_function_result result = function(entityI, delta);

    if (!result.valid()) {
        sol::error err = result;
        spdlog::warn("Script error for entity {} in on_update: {}", entityI, err.what());
        // Disable script to prevent repeated errors
        this->_disabledScripts.insert(entityI);
    }
}

void SYS::Scripts::handleInputFunction(containers::hybrid_array<COMPONENT::controllable> &ctrlbs, const size_t &entityI, const float delta)
{
    // Get function from entity's isolated environment
    sol::environment& env = this->_environments[entityI];
    sol::protected_function function = env[this->_functionNames[1]];

    if (!function.valid() || function.get_type() != sol::type::function)
        return;
    // Cache function
    this->_functionsCache[entityI].insert_at(SYS::Scripts::functionType::INPUT, function);
    // Execute function
    this->exeInputFunction(function, ctrlbs, entityI, delta);
}

void SYS::Scripts::exeInputFunction(sol::protected_function &function, containers::hybrid_array<COMPONENT::controllable> &ctrlbs,
    const size_t &entityI, const float delta)
{
    sol::protected_function_result result;
    std::optional<COMPONENT::controllable> &ctrl = ctrlbs[entityI];

    if (!ctrl.has_value())
        return;

    std::queue<uint16_t> &inputQueue = ctrl.value().inputs;

    if (inputQueue.empty()) {
        result = function(0, entityI, delta);
        if (!result.valid()) {
            sol::error err = result;
            spdlog::warn("Script error for entity {} in input_manager: {}", entityI, err.what());
            this->_disabledScripts.insert(entityI);
        }
    }
    while (!inputQueue.empty()) {
        result = function(inputQueue.front(), entityI, delta);
        inputQueue.pop();
        if (!result.valid()) {
            sol::error err = result;
            spdlog::warn("Script error for entity {} in input_manager: {}", entityI, err.what());
            this->_disabledScripts.insert(entityI);
            break; // Stop processing further inputs if script errored
        }
    }
}

void SYS::Scripts::executeFunction(const sol::protected_function &function, const size_t entityIndex, const float delta) const
{
    sol::protected_function_result result = function(entityIndex, delta);

    if (!result.valid()) {
        sol::error err = result;
        throw ScriptException(err.what());
    }
}

void SYS::Scripts::scripts_system(float delta,
    const containers::hybrid_array<COMPONENT::script> &scripts,
    containers::hybrid_array<COMPONENT::controllable> &ctrlbs)
{
    std::optional<sol::protected_function> func;
    sol::load_result scriptFile;

    // Check for new entities with scripts that aren't cached yet
    for (const auto &[entityI, script] : rtype::IndexedZipper(scripts)) {
        if (this->_functionsCache.find(entityI) == this->_functionsCache.end()) {
            // Check if script bytecode is already compiled
            auto compiledIt = this->_compiledScripts.find(script.filePath);
            if (compiledIt == this->_compiledScripts.end()) {
                // First time seeing this script - compile and cache it
                this->_compiledScripts[script.filePath] = this->_lua.load_file(script.filePath);
                compiledIt = this->_compiledScripts.find(script.filePath);
            }

            // Create isolated environment for this entity
            sol::environment env(this->_lua, sol::create, this->_lua.globals());
            this->_environments[entityI] = env;

            // Use cached compiled script with entity's environment
            sol::load_result& compiledScript = compiledIt->second;
            sol::protected_function scriptFunc = compiledScript;
            scriptFunc.set_environment(this->_environments[entityI]);
            scriptFunc();

            this->handleUpdateFunction(entityI, delta);
            this->handleInputFunction(ctrlbs, entityI, delta);
        }
    }

    // Increment frame counter
    _frameCounter++;

    // Batch cleanup: only run every 30 frames (~0.5s at 60fps) or when cache is large
    if (_frameCounter - _lastCleanupFrame >= 30 || _functionsCache.size() > 100) {
        // Clean up cache and environments for dead entities
        for (auto it = this->_functionsCache.begin(); it != this->_functionsCache.end(); ) {
            if (it->first >= scripts.size() || !scripts[it->first].has_value()) {
                this->_environments.erase(it->first);
                this->_disabledScripts.erase(it->first);
                it = this->_functionsCache.erase(it);
            } else {
                ++it;
            }
        }
        _lastCleanupFrame = _frameCounter;

        // Trigger Lua garbage collection after cleanup to prevent memory accumulation
        this->_lua.collect_garbage();
    }

    // Execute cached functions for all entities (skip disabled scripts)
    for (auto &[entityI, funcArray] : this->_functionsCache) {
        // Skip entities with disabled scripts
        if (this->_disabledScripts.find(entityI) != this->_disabledScripts.end()) {
            continue;
        }

        if (funcArray.size() > SYS::Scripts::functionType::UPDATE) {
            func = funcArray[SYS::Scripts::functionType::UPDATE];
            if (func != std::nullopt)
                this->exeUpdateFunction(func.value(), entityI, delta);
        }
        if (funcArray.size() > SYS::Scripts::functionType::INPUT) {
            func = funcArray[SYS::Scripts::functionType::INPUT];
            if (func != std::nullopt)
                this->exeInputFunction(func.value(), ctrlbs, entityI, delta);
        }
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
}

void SYS::Scripts::setComponentGetters(rtype::engine::Registry &registry)
{
    this->bindComponentGetters<COMPONENT::position, SYS::Scripts::PositionProxy>(registry, "position");
    this->bindComponentGetters<COMPONENT::velocity, SYS::Scripts::VelocityProxy>(registry, "velocity");
    this->bindComponentGetters<COMPONENT::elapsed_time, SYS::Scripts::ElapsedTimeProxy>(registry, "elapsed_time");
    this->bindComponentGetters<COMPONENT::drawable, SYS::Scripts::DrawableProxy>(registry, "drawable");
    this->bindComponentGetters<COMPONENT::collision, SYS::Scripts::CollisionProxy>(registry, "collision");
}
