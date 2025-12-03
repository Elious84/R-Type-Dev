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
#include "phx_position.hpp"
#include "phx_velocity.hpp"
#include "utl_script.hpp"
#include "logic_elapsed_time.hpp"
#include "Exceptions.hpp"

#define SCRIPTS_DIR "../scripts/"
#define ON_UPDATE_FUNC_NAME "on_update"

namespace rtype::engine::system {
    class Scripts {
        public:
            /**
             * @brief Construct a new Scripts object
             *
             * @param registry The registry object
             */
            Scripts(Registry &registry);

            /**
             * @brief Destroy the Scripts object
             *
             */
            ~Scripts() = default;

            /**
             * @brief Load and save an update function
             *
             * @param scripts The sparse array of scripts components
             * @param delta The elapsed time since the begining of the program in seconds
             */
            void cacheAndExecuteUpdateFunctions(const rtype::engine::sparse_array<rtype::engine::component::script> &scripts, float delta);

            /**
             * @brief System function handling external scripts
             *
             * @param scripts The sparse array of scripts components
             * @param delta The elapsed time since the begining of the program in seconds
             */
            void scripts_system(const rtype::engine::sparse_array<rtype::engine::component::script> &scripts, float delta);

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
             * @brief Cache for all update functions
             *
             */
            std::unordered_map<size_t, sol::protected_function> _updateFunctionsCache;
    };
}

#endif /* !UTL_SCRIPTS_SYS_HPP_ */
