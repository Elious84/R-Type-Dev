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

SYS::Scripts::Scripts(rtype::engine::Registry &registry, rtype::engine::ConfigLoader &loader) :
    _registry(registry),
    _cached(false),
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
        rtype::engine::Entity entity = this->_registry.spawnEntity();

        this->_loader.loadComponentsConfig(config, entity);
    });
    this->_lua.set_function("kill", [&](size_t entityId) -> void {
        this->_registry.killEntity(entityId);
    });
    // this->_lua.set_function("read_events", [this](EVENT_T type, sol::this_state ts) -> sol::table {
    //     sol::state_view lua(ts);
    //     rtype::engine::LetterBox &letterBox = this->_registry.getLetterBox();

    //     switch (type) {
    //         case EVENT_T::Collision:
    //             return sol::as_table(letterBox.read<rtype::engine::event::collision>());
    //         default:
    //             return lua.create_table();
    //     }
    // });

    this->_lua.set_function("read_events", [this](EVENT_T type, sol::this_state ts) -> sol::object {
        sol::state_view lua(ts);
        rtype::engine::LetterBox &letterBox = this->_registry.getLetterBox();

        const auto& collisions = this->_registry.getLetterBox().read<rtype::engine::event::collision>();

        for (const auto& ev : collisions) {
            std::cout << "col SCRIPT: " << ev.senderId << std::endl;
        }

        switch (type) {
            case EVENT_T::Collision:
                return sol::make_object(lua, sol::as_table(letterBox.read<rtype::engine::event::collision>()));
            default:
                return sol::make_object(lua, lua.create_table()); // empty table
        }
    });


                    // return sol::make_object(lua, std::cref(letterBox.read<rtype::engine::event::collision>()));

}

void SYS::Scripts::cacheAndExecuteFunctions(const containers::hybrid_array<COMPONENT::script> &scripts,
    containers::hybrid_array<COMPONENT::controllable> &ctrlbs, float delta)
{
    sol::load_result scriptFile;
    sol::protected_function function;

    for (const auto &[entityI, script] : rtype::IndexedZipper(scripts)) {
        scriptFile = this->_lua.load_file(script.filePath);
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

void SYS::Scripts::addComponentsUserTypes()
{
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
    this->_lua.new_enum<EventType>("EventType",
    {
        {"Collision", EVENT_T::Collision}
    });
    this->_lua.new_usertype<E_EVENT::collision>("CollisionEvent",
        "senderId", &E_EVENT::collision::senderId
    );
}

void SYS::Scripts::setComponentGetters(rtype::engine::Registry &registry)
{
    this->bindComponentGetters<COMPONENT::position, PROXY::PositionProxy>(registry, "position");
    this->bindComponentGetters<COMPONENT::velocity, PROXY::VelocityProxy>(registry, "velocity");
    this->bindComponentGetters<COMPONENT::elapsed_time, PROXY::ElapsedTimeProxy>(registry, "elapsed_time");
    this->bindComponentGetters<COMPONENT::drawable, PROXY::DrawableProxy>(registry, "drawable");
    this->bindComponentGetters<COMPONENT::collision, PROXY::CollisionProxy>(registry, "collision");
}
