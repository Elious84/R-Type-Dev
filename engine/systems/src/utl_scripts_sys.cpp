/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#include "utl_scripts_sys.hpp"

const std::vector<std::string> rtype::engine::system::Scripts::_functionNames = {
    "on_update",
    "input_manager"
};

rtype::engine::system::Scripts::ScriptException::ScriptException(const std::string &exception) noexcept :
    Exception(exception)
{
}

rtype::engine::system::Scripts::Scripts(Registry &registry) :
    _registry(registry),
    _cached(false)
{
    // Libraries available in Lua script.
    this->_lua.open_libraries(sol::lib::base, sol::lib::math);

    // Position user data.
    this->_lua.new_usertype<rtype::engine::component::position>("Position",
        "x", &rtype::engine::component::position::x,
        "y", &rtype::engine::component::position::y
    );
    // Position functions.
    this->_lua.set_function("get_position", [&](size_t entityId) -> rtype::engine::component::position & {
        return this->_registry.getComponents<rtype::engine::component::position>()[entityId].value();
    });

    // Elapsed time data.
    this->_lua.new_usertype<rtype::engine::component::elapsed_time>("ElapsedTime",
        "now", &rtype::engine::component::elapsed_time::now
    );
    // Elapsed time functions.
    this->_lua.set_function("get_elapsed_time", [&](size_t entityId) -> rtype::engine::component::elapsed_time & {
        return this->_registry.getComponents<rtype::engine::component::elapsed_time>()[entityId].value();
    });

    // Velocity user data.
    this->_lua.new_usertype<rtype::engine::component::velocity>("Velocity",
        "x", &rtype::engine::component::velocity::x,
        "y", &rtype::engine::component::velocity::y
    );
    // Velocity functions.
    this->_lua.set_function("get_velocity", [&](size_t entityId) -> rtype::engine::component::velocity & {
        return this->_registry.getComponents<rtype::engine::component::velocity>()[entityId].value();
    });
}

void rtype::engine::system::Scripts::cacheAndExecuteFunctions(const containers::hybrid_array<rtype::engine::component::script> &scripts, float delta)
{
    sol::load_result scriptFile;
    sol::protected_function function;

    for (const auto &[entityI, script] : rtype::IndexedZipper(scripts)) {
        scriptFile = this->_lua.load_file(std::string(SCRIPTS_DIR) + script.filePath);
        scriptFile();

        // Handle all functions by iterating through their names
        for (size_t funcI = 0; funcI < this->_functionNames.size(); funcI++) {
            function = this->_lua[this->_functionNames[funcI]];
            if (function.valid() && function.get_type() == sol::type::function) {
                // Cache function
                this->_functionsCache[entityI].insert_at(funcI, function);
                // Execute function
                this->executeFunction(function, entityI, delta);
            }
        }
    }
}

void rtype::engine::system::Scripts::executeFunction(const sol::protected_function &function, const size_t entityIndex, const float delta) const
{
    sol::protected_function_result result = function(entityIndex, delta);

    if (!result.valid()) {
        sol::error err = result;
        throw ScriptException(err.what());
    }
}

void rtype::engine::system::Scripts::scripts_system(const containers::hybrid_array<rtype::engine::component::script> &scripts, float delta)
{
    if (!this->_cached) {
        // Cache and execute functions if not done
        this->cacheAndExecuteFunctions(scripts, delta);
        this->_cached = true;
        return;
    }
    for (auto &[entityI, funcArray] : this->_functionsCache) {
        // Execute cached functions
        for (const std::optional<sol::protected_function> &func : funcArray) {
            if (func != std::nullopt)
                this->executeFunction(func.value(), entityI, delta);
        }
    }
}
