/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_sys
*/

#ifndef UTL_SCRIPTS_SYS_HPP_
#define UTL_SCRIPTS_SYS_HPP_

#include <sol/sol.hpp>
#include "Registry.hpp"
#include "sim_position.hpp"
#include "sim_velocity.hpp"
#include "utl_script.hpp"
#include "logic_elapsed_time.hpp"
#include "Exceptions.hpp"
#include "Zipper.hpp"
#include "SparseArray.hpp"
#include "logic_controllable.hpp"
#include "ConfigLoader.hpp"

#define SCRIPTS_DIR "../scripts/"
#define FUNC_NAME_N 2
#define COMPONENT rtype::engine::component
#define SYS rtype::engine::system

namespace rtype::engine::system {
    class Scripts {
        public:
            /**
             * @brief Construct a new Scripts object
             *
             * @param registry The registry object
             */
            Scripts(Registry &registry, rtype::engine::ConfigLoader &loader);

            /**
             * @brief Destroy the Scripts object
             *
             */
            ~Scripts() = default;

            /**
             * @brief System function handling external scripts
             *
             * @param scripts The hybrid array of scripts components
             * @param delta The elapsed time since the begining of the program in seconds
             */
            void scripts_system(float delta,
                const containers::hybrid_array<COMPONENT::script> &scripts,
                containers::hybrid_array<COMPONENT::controllable> &ctrlbs);

        private:
            enum functionType {
                UPDATE,
                INPUT
            };

            void handleUpdateFunction(const size_t &entityI, const float delta);
            void exeUpdateFunction(sol::protected_function &function, const size_t &entityI, const float delta);
            void handleInputFunction(containers::hybrid_array<COMPONENT::controllable> &ctrlbs
                , const size_t &entityI, const float delta);
            void exeInputFunction(sol::protected_function &function, containers::hybrid_array<COMPONENT::controllable> &ctrlbs
                , const size_t &entityI, const float delta);

            /**
             * @brief Load and save all available functions
             *
             * @param scripts The hybrid array of scripts components
             * @param delta The elapsed time between two ticks
             */
            void cacheAndExecuteFunctions(const containers::hybrid_array<COMPONENT::script> &scripts,
                containers::hybrid_array<COMPONENT::controllable> &ctrlbs, float delta);

            /**
             * @brief Execute function
             *
             * @param function Lua function
             * @param entityIndex Index of the entity who owns the lua
             * @param delta The elapsed time between two ticks
             */
            void executeFunction(const sol::protected_function &function, const size_t entityIndex, const float delta) const;

            template <typename Component>
            void bindComponentGetters(Registry& registry, const std::string& name)
            {
                this->_lua.set_function(
                    "get_" + name,
                    [&registry](size_t entityId) -> Component& {
                        return registry.getComponents<Component>()[entityId].value();
                    }
                );
                this->_lua.set_function(
                    "get_" + name + "_const",
                    [&registry](size_t entityId) -> const Component& {
                        return registry.getComponents<Component>()[entityId].value();
                    }
                );
            }

        public:
            /**
             * @brief An exception object related to scripts exceptions
             *
             */
            class ScriptException : public Exception {
                public:
                    /**
                     * @brief Construct a new Script Exception object
                     *
                     * @param exception The description of the exception
                     */
                    ScriptException(const std::string &exception) noexcept;

                    /**
                     * @brief Destroy the Script Exception object
                     *
                     */
                    ~ScriptException() noexcept = default;
            };

        private:
            /**
             * @brief The registry object
             *
             */
            Registry &_registry;

            /**
             * @brief Lua config object
             *
             */
            sol::state _lua;

            /**
             * @brief Specifies if all the scripts functions have been cached
             *
             */
            bool _cached;

            /**
             * @brief Cache for all functions
             *
             */
            std::unordered_map<size_t, rtype::engine::sparse_array<sol::protected_function>> _functionsCache;

            rtype::engine::ConfigLoader &_loader;

            /**
             * @brief Names of all handled functions
             *
             */
            static const std::vector<std::string> _functionNames;
    };
}

#endif /* !UTL_SCRIPTS_SYS_HPP_ */
