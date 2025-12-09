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

#define SCRIPTS_DIR "../scripts/"
#define ON_UPDATE_FUNC_NAME "on_update"
#define INPUT_MANAGER_FUNC_NAME "input_manager"
#define FUNC_NAME_N 2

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
             * @brief System function handling external scripts
             *
             * @param scripts The hybrid array of scripts components
             * @param delta The elapsed time since the begining of the program in seconds
             */
            void scripts_system(const containers::hybrid_array<rtype::engine::component::script> &scripts, float delta);

        private:
            /**
             * @brief Load and save all available functions
             *
             * @param scripts The hybrid array of scripts components
             * @param delta The elapsed time between two ticks
             */
            void cacheAndExecuteFunctions(const containers::hybrid_array<rtype::engine::component::script> &scripts, float delta);

            /**
             * @brief Execute function
             *
             * @param function Lua function
             * @param entityIndex Index of the entity who owns the lua
             * @param delta The elapsed time between two ticks
             */
            void executeFunction(const sol::protected_function &function, const size_t entityIndex, const float delta) const;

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

            /**
             * @brief Names of all handled functions
             *
             */
            static const std::vector<std::string> _functionNames;
    };
}

#endif /* !UTL_SCRIPTS_SYS_HPP_ */
