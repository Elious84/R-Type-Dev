/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#include "utl_scripts_sys.hpp"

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

void rtype::engine::system::Scripts::cacheAndExecuteUpdateFunctions(const rtype::engine::sparse_array<rtype::engine::component::script> &scripts, float delta) {
    for (size_t i = 0; i < scripts.size(); i++) {
        const rtype::engine::sparse_array<rtype::engine::component::script>::value_type &script = scripts[i];

        if (script.has_value()) {
            sol::load_result scriptFile = this->_lua.load_file(std::string(SCRIPTS_DIR) + script->filePath);

            // Execute script globaly.
            scriptFile();

            // Get update function from the script.
            sol::protected_function updateFunction = this->_lua[ON_UPDATE_FUNC_NAME];

            if (!updateFunction.valid()) {
                throw ScriptException("can't get update function");
            }

            // Cache update function.
            this->_updateFunctionsCache[i] = updateFunction;

            // Execute update function.
            sol::protected_function_result result = updateFunction(i, delta);

            if (!result.valid()) {
                sol::error err = result;

                throw ScriptException(err.what());
            }
        }
    }
}

void rtype::engine::system::Scripts::scripts_system(const rtype::engine::sparse_array<rtype::engine::component::script> &scripts, float delta) {
    if (!this->_cached) {
        this->cacheAndExecuteUpdateFunctions(scripts, delta);

        // All entities with a script component have been explored,
        // we can consider we cached all the update functions.
        this->_cached = true;
        return;
    }

    // Iterate in all cached functions.
    for (std::unordered_map<size_t, sol::protected_function>::const_reference it : this->_updateFunctionsCache) {
        // Execute cached update function.
        sol::protected_function_result result = it.second(it.first, delta);

        if (!result.valid()) {
            sol::error err = result;

            throw ScriptException(err.what());
        }
    }
}
