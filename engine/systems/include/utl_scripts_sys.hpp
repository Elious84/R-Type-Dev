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
#include "sim_collision.hpp"
#include "utl_script.hpp"
#include "logic_elapsed_time.hpp"
#include "Exceptions.hpp"
#include "Zipper.hpp"
#include "SparseArray.hpp"
#include "logic_controllable.hpp"
#include "ConfigLoader.hpp"

#define FUNC_NAME_N 2
#define COMPONENT rtype::engine::component
#define SYS rtype::engine::system

namespace rtype::engine::system {
    class Scripts {
        public:
            // ---------------- PROXIES ---------------

            /**
             * @brief rtype::engine::component::velocity lua proxy
             *
             */
            struct VelocityProxy {
                size_t entityId;
                rtype::engine::Registry &registry;

                void set_x(float v) {
                    registry.updateComponent<COMPONENT::velocity>(entityId,
                        [v](COMPONENT::velocity &comp)
                        {
                            if (comp.x == v)
                                return false;
                            comp.x = v;
                            return true;
                        }
                    );
                }

                void set_y(float v) {
                    registry.updateComponent<COMPONENT::velocity>(entityId,
                        [v](COMPONENT::velocity &comp)
                        {
                            if (comp.y == v)
                                return false;
                            comp.y = v;
                            return true;
                        }
                    );
                }

                float get_x() const {
                    auto& comps = registry.getComponents<COMPONENT::velocity>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().x;
                }

                float get_y() const {
                    auto& comps = registry.getComponents<COMPONENT::velocity>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().y;
                }
            };

            /**
             * @brief rtype::engine::component::position lua proxy
             *
             */
            struct PositionProxy {
                size_t entityId;
                rtype::engine::Registry &registry;

                void set_x(float v) {
                    registry.updateComponent<COMPONENT::position>(entityId,
                        [v](COMPONENT::position &comp)
                        {
                            if (comp.x == v)
                                return false;
                            comp.x = v;
                            return true;
                        }
                    );
                }

                void set_y(float v) {
                    registry.updateComponent<COMPONENT::position>(entityId,
                        [v](COMPONENT::position &comp)
                        {
                            if (comp.y == v)
                                return false;
                            comp.y = v;
                            return true;
                        }
                    );
                }

                float get_x() const {
                    auto& comps = registry.getComponents<COMPONENT::position>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().x;
                }

                float get_y() const {
                    auto& comps = registry.getComponents<COMPONENT::position>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().y;
                }
            };

            /**
             * @brief rtype::engine::component::drawable lua proxy
             *
             */
            struct DrawableProxy {
                size_t entityId;
                rtype::engine::Registry &registry;

                void set_height(float v) {
                    registry.updateComponent<COMPONENT::drawable>(entityId,
                        [v](COMPONENT::drawable &comp)
                        {
                            if (comp.height == v)
                                return false;
                            comp.height = v;
                            return true;
                        }
                    );
                }

                void set_width(float v) {
                    registry.updateComponent<COMPONENT::drawable>(entityId,
                        [v](COMPONENT::drawable &comp)
                        {
                            if (comp.width == v)
                                return false;
                            comp.width = v;
                            return true;
                        }
                    );
                }

                float get_height() const {
                    auto& comps = registry.getComponents<COMPONENT::drawable>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().height;
                }

                float get_width() const {
                    auto& comps = registry.getComponents<COMPONENT::drawable>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().width;
                }
            };

            /**
             * @brief rtype::engine::component::elapsed_time lua proxy
             *
             */
            struct ElapsedTimeProxy {
                size_t entityId;
                rtype::engine::Registry &registry;

                float get_now() const {
                    auto& comps = registry.getComponents<COMPONENT::elapsed_time>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().now;
                }
            };

            struct CollisionProxy {
                size_t entityId;
                rtype::engine::Registry &registry;

                size_t get_entityId() const {
                    auto& comps = registry.getComponents<COMPONENT::collision>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0;
                    }
                    return comps[entityId].value().entityId;
                }

                float get_x() const {
                    auto& comps = registry.getComponents<COMPONENT::collision>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().x;
                }

                float get_y() const {
                    auto& comps = registry.getComponents<COMPONENT::collision>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().y;
                }

                float get_toi() const {
                    auto& comps = registry.getComponents<COMPONENT::collision>();
                    if (entityId >= comps.size() || !comps[entityId].has_value()) {
                        return 0.0f;
                    }
                    return comps[entityId].value().toi;
                }
            };

        public:
            /**
             * @brief Construct a new Scripts object
             *
             * @param registry The registry object
             */
            Scripts(rtype::engine::Registry &registry, bool can_act_on_registry, rtype::engine::ConfigLoader &loader);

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
                const containers::hybrid_array<COMPONENT::controllable> &ctrlbs);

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

            void setLuaFunctions();

            /**
             * @brief Escape a string for JSON format
             *
             * @param str The string to escape
             * @return std::string The escaped string
             */
            std::string escapeJsonString(const std::string& str);

            /**
             * @brief Convert Lua table to JSON string
             *
             * @param table The Lua table to convert
             * @return std::string The JSON representation
             */
            std::string luaTableToJson(const sol::table& table);

            /**
             * @brief Set the API functions usable in the Lua file
             *
             */
            void setLuaFunctions();

            /**
             * @brief Sets all component getters
             *
             */
            void setComponentGetters(rtype::engine::Registry &registry);

            /**
             * @brief Declares all component user types
             *
             */
            void addComponentsUserTypes();

            /**
             * @brief Binds a Lua getter for an ECS component using a proxy.
             *
             * Registers a Lua function `get_<name>` that returns a proxy constructed
             * from an entity ID and the ECS registry. The proxy mediates all access
             * to the component, allowing the registry to handle validation and
             * versioning.
             *
             * @tparam Component ECS component type.
             * @tparam Proxy     Proxy type exposed to Lua.
             * @param registry   ECS registry (must outlive Lua proxies).
             * @param name       Component name used to form `get_<name>`.
             */
            template <typename Component, typename Proxy>
            void bindComponentGetters(Registry& registry, const std::string& name)
            {
                this->_lua.set_function("get_" + name,
                    [&](size_t entityId) -> Proxy {
                        return Proxy{ entityId, registry };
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
             * @brief Load a Lua function
             *
             * @param file_path Path of the Lua file
             * @param function_name Function name to load
             * @return true Function successfully loaded
             * @return false Error when loading function
             */
            bool load_function(const std::string &file_path, const std::string &function_name);

            /**
             * @brief Load a Lua file
             *
             * @param file_path Path of the Lua file
             */
            void load_file(const std::string &file_path);

            /**
             * @brief Exec on_update Lua function
             * 
             * @param function Function to exec
             * @param entity_id ID of the entity
             * @param delta Delta time
             */
            void exec_on_update_function(const sol::protected_function &function, size_t entity_id, float delta);

            /**
             * @brief Exec input_manager Lua function
             * 
             * @param function Function to exec
             * @param entity_id ID of the entity
             * @param delta Delta time
             * @param ctrlbs Controllable components array
             */
            void exec_input_manager_function(const sol::protected_function &function, size_t entity_id,
                float delta, const containers::hybrid_array<COMPONENT::controllable> &ctrlbs);

            /**
             * @brief Exec Lua functions
             * 
             * @param file_path File path of the entity's script component
             * @param entity_id ID of the entity
             * @param delta Delta time
             * @param ctrlbs Controllable components array
             */
            void exec_functions(const std::string &file_path, size_t entity_id, float delta,
                const containers::hybrid_array<COMPONENT::controllable> &ctrlbs);

            /**
             * @brief The registry object
             *
             */
            Registry &_registry;

            /**
             * @brief Cache for all functions
             *
             */
            std::unordered_map<size_t, rtype::engine::sparse_array<sol::protected_function>> _functionsCache;

            /**
             * @brief Per-entity Lua environments for script isolation
             *
             */
            std::unordered_map<size_t, sol::environment> _environments;

            /**
             * @brief Cache of compiled scripts by file path (avoids re-parsing)
             *
             */
            std::unordered_map<std::string, sol::load_result> _compiledScripts;

            /**
             * @brief Set of entity IDs with disabled scripts (due to errors)
             *
             */
            std::unordered_set<size_t> _disabledScripts;

            /**
             * @brief Frame counter for batched operations
             *
             */
            size_t _frameCounter;

            /**
             * @brief Last frame when cleanup was performed
             *
             */
            size_t _lastCleanupFrame;
            /**
             * @brief Defines if the scripts can create and/or destroy entities
             *
             */
            bool _can_act_on_registry;

            /**
             * @brief Lua config object
             *
             */
            sol::state _lua;

            /**
             * @brief Reference to config loader
             *
             */
            rtype::engine::ConfigLoader &_loader;

            /**
             * @brief Script cache structure storing script env and functions
             *
             */
            struct ScriptCache {
                /**
                 * @brief Lua env
                 *
                 */
                sol::environment _env;

                /**
                 * @brief Map of Lua functions
                 *
                 */
                std::unordered_map<std::string, sol::protected_function> _functions;
            };

            /**
             * @brief Cache storing a map of Lua file infos from a file name
             *
             */
            std::unordered_map<std::string, ScriptCache> _cache;
    };
}

#endif /* !UTL_SCRIPTS_SYS_HPP_ */
