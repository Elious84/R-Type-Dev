/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_scripts_proxies
*/

#ifndef UTL_SCRIPTS_PROXIES_HPP_
#define UTL_SCRIPTS_PROXIES_HPP_

#include <sol/sol.hpp>
#include "Registry.hpp"
#include "sim_position.hpp"
#include "sim_velocity.hpp"
#include "sim_collision.hpp"
#include "utl_script.hpp"
#include "logic_elapsed_time.hpp"
#include "logic_controllable.hpp"
#include "graph_drawable.hpp"
#include "sim_layer.hpp"
#include "sim_rectangular_hitbox.hpp"

#define COMPONENT rtype::engine::component

namespace rtype::engine::script::proxy {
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
                    if (v == comp.x)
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
                    if (v == comp.y)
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
                    if (v == comp.x)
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
                    if (v == comp.y)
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
                    if (v == comp.height)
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
                    if (v == comp.width)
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

    /**
     * @brief rtype::engine::component::layer lua proxy
     *
     */
    struct LayerProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        bool has_layer(unsigned int layerId) const {
            const auto &layers = registry.getComponents<COMPONENT::layer>()[entityId];
            if (!layers.has_value())
                return false;
            for (const auto &id : layers.value().layerIds) {
                if (id == layerId)
                    return true;
            }
            return false;
        }
    };

    /**
     * @brief rtype::engine::component::rectangular_hitbox lua proxy
     *
     */
    struct HitboxProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        float get_width() const {
            return registry.getComponents<COMPONENT::rectangular_hitbox>()[entityId].value().width;
        }

        float get_height() const {
            return registry.getComponents<COMPONENT::rectangular_hitbox>()[entityId].value().height;
        }
    };

}

#endif /* !UTL_SCRIPTS_PROXIES_HPP_ */
