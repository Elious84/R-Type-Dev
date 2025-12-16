/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#include "utl_scripts_sys.hpp"

const std::vector<std::string> SYS::Scripts::_functionNames = {
    "on_update",
    "input_manager"
};

SYS::Scripts::ScriptException::ScriptException(const std::string &exception) noexcept :
    Exception(exception)
{
}

SYS::Scripts::Scripts(Registry &registry, rtype::engine::ConfigLoader &loader) :
    _registry(registry),
    _cached(false),
    _loader(loader)
{
    // Libraries available in Lua script.
    this->_lua.open_libraries(sol::lib::base, sol::lib::math);

    // Position user data.
    this->_lua.new_usertype<COMPONENT::position>("Position",
        "x", &COMPONENT::position::x,
        "y", &COMPONENT::position::y
    );
    // Position functions.
    this->_lua.set_function("get_position", [&](size_t entityId) -> COMPONENT::position & {
        return this->_registry.getComponents<COMPONENT::position>()[entityId].value();
    });

    // Elapsed time data.
    this->_lua.new_usertype<COMPONENT::elapsed_time>("ElapsedTime",
        "now", &COMPONENT::elapsed_time::now
    );
    // Elapsed time functions.
    this->_lua.set_function("get_elapsed_time", [&](size_t entityId) -> COMPONENT::elapsed_time & {
        return this->_registry.getComponents<COMPONENT::elapsed_time>()[entityId].value();
    });

    // Velocity user data.
    this->_lua.new_usertype<COMPONENT::velocity>("Velocity",
        "x", &COMPONENT::velocity::x,
        "y", &COMPONENT::velocity::y
    );
    // Velocity functions.
    this->_lua.set_function("get_velocity", [&](size_t entityId) -> COMPONENT::velocity & {
        return this->_registry.getComponents<COMPONENT::velocity>()[entityId].value();
    });

    // Drawable user data.
    this->_lua.new_usertype<COMPONENT::drawable>("Drawable",
        "width", &COMPONENT::drawable::width,
        "height", &COMPONENT::drawable::height
    );

    // Drawable functions.
    this->_lua.set_function("get_drawable", [&](size_t entityId) -> COMPONENT::drawable & {
        return this->_registry.getComponents<COMPONENT::drawable>()[entityId].value();
    });

    this->_lua.set_function("spawn", [&](std::string config) -> void {
        rtype::engine::Entity entity = this->_registry.spawnEntity();

        this->_loader.loadComponentsConfig(config, entity);
    });
}

void SYS::Scripts::cacheAndExecuteFunctions(const containers::hybrid_array<COMPONENT::script> &scripts,
    containers::hybrid_array<COMPONENT::controllable> &ctrlbs, float delta)
{
    sol::load_result scriptFile;
    sol::protected_function function;

    for (const auto &[entityI, script] : rtype::IndexedZipper(scripts)) {
        scriptFile = this->_lua.load_file(std::string(SCRIPTS_DIR) + script.filePath);
        scriptFile();
        this->handleUpdateFunction(entityI, delta);
        this->handleInputFunction(ctrlbs, entityI, delta);
    }
}

void SYS::Scripts::handleUpdateFunction(const size_t &entityI, const float delta)
{
    sol::protected_function function = this->_lua[this->_functionNames[0]];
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
        throw ScriptException(err.what());
    }
}

void SYS::Scripts::handleInputFunction(containers::hybrid_array<COMPONENT::controllable> &ctrlbs, const size_t &entityI, const float delta)
{
    sol::protected_function function = this->_lua[this->_functionNames[1]];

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
            throw ScriptException(err.what());
        }
    }
    while (!inputQueue.empty()) {
        result = function(inputQueue.front(), entityI, delta);
        inputQueue.pop();
        if (!result.valid()) {
            sol::error err = result;
            throw ScriptException(err.what());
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

    if (!this->_cached) {
        // Cache and execute functions if not done
        this->cacheAndExecuteFunctions(scripts, ctrlbs, delta);
        this->_cached = true;
        return;
    }
    for (auto &[entityI, funcArray] : this->_functionsCache) {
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
