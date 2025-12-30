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
                    return registry.getComponents<COMPONENT::velocity>()[entityId].value().x;
                }

                float get_y() const {
                    return registry.getComponents<COMPONENT::velocity>()[entityId].value().y;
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
                    return registry.getComponents<COMPONENT::position>()[entityId].value().x;
                }

                float get_y() const {
                    return registry.getComponents<COMPONENT::position>()[entityId].value().y;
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
                    return registry.getComponents<COMPONENT::drawable>()[entityId].value().height;
                }

                float get_width() const {
                    return registry.getComponents<COMPONENT::drawable>()[entityId].value().width;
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
                    return registry.getComponents<COMPONENT::elapsed_time>()[entityId].value().now;
                }
            };

            struct CollisionProxy {
                size_t entityId;
                rtype::engine::Registry &registry;

                size_t get_entityId() const {
                    return registry.getComponents<COMPONENT::collision>()[entityId].value().entityId;
                }

                float get_x() const {
                    return registry.getComponents<COMPONENT::collision>()[entityId].value().x;
                }

                float get_y() const {
                    return registry.getComponents<COMPONENT::collision>()[entityId].value().y;
                }

                float get_toi() const {
                    return registry.getComponents<COMPONENT::collision>()[entityId].value().toi;
                }
            };

        public:
            /**
             * @brief Construct a new Scripts object
             *
             * @param registry The registry object
             */
            Scripts(rtype::engine::Registry &registry, rtype::engine::ConfigLoader &loader);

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

            void setLuaFunctions();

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
             * @brief Reference to config loader
             *
             */
            rtype::engine::ConfigLoader &_loader;

            /**
             * @brief Names of all handled functions
             *
             */
            static const std::vector<std::string> _functionNames;
    };
}

#endif /* !UTL_SCRIPTS_SYS_HPP_ */
