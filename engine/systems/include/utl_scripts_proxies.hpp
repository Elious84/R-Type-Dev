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
#include "sim_proposed_position.hpp"
#include "sim_velocity.hpp"
#include "sim_collision.hpp"
#include "utl_script.hpp"
#include "logic_elapsed_time.hpp"
#include "logic_controllable.hpp"
#include "graph_drawable.hpp"
#include "utl_name.hpp"
#include "utl_group.hpp"
#include "utl_score_int.hpp"
#include "sim_layer.hpp"
#include "sim_rectangular_hitbox.hpp"
#include "graph_sprite.hpp"
#include "logic_game_state.hpp"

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
            if (!registry.getComponents<rtype::engine::component::proposed_position>()[entityId].has_value()) {
                return;
            }
            registry.updateComponent<COMPONENT::proposed_position>(entityId,
                [v](COMPONENT::proposed_position &comp)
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
            if (!registry.getComponents<rtype::engine::component::proposed_position>()[entityId].has_value()) {
                return;
            }
            registry.updateComponent<COMPONENT::proposed_position>(entityId,
                [v](COMPONENT::proposed_position &comp)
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

    /**
     * @brief rtype::engine::component::collision lua proxy
     *
     */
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
     * @brief rtype::engine::component::name lua proxy
     *
     */
    struct NameProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        std::string get_name() const {
            if (registry.getComponents<COMPONENT::name>()[entityId].has_value()) {
                return registry.getComponents<COMPONENT::name>()[entityId].value().name;
            }
            return "";
        }
    };

    /**
     * @brief rtype::engine::component::group lua proxy
     *
     */
    struct GroupProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        std::string get_group() const {
            if (registry.getComponents<COMPONENT::group>()[entityId].has_value()) {
                return registry.getComponents<COMPONENT::group>()[entityId].value().group;
            }
            return "";
        }
    };

    /**
     * @brief rtype::engine::component::score_int lua proxy
     *
     */
    struct ScoreIntProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        void set_score(long v) {
            registry.updateComponent<COMPONENT::score_int>(entityId,
                [v](COMPONENT::score_int &comp)
                {
                    if (v == comp.score)
                        return false;
                    comp.score = v;
                    return true;
                }
            );
        }

        long get_score() const {
            auto &components = registry.getComponents<COMPONENT::score_int>();
            if (entityId < components.size() && components[entityId].has_value()) {
                return components[entityId].value().score;
            }
            return 0;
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

    /**
     * @brief rtype::engine::component::sprite lua proxy
     *
     */
    struct SpriteProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        void set_srcX(float v) {
            registry.updateComponent<COMPONENT::sprite>(entityId,
                [v](COMPONENT::sprite &comp)
                {
                    if (comp.source.x == v)
                        return false;
                    comp.source.x = v;
                    // Preserve width and height when updating x
                    if (comp.source.width == 0.0f && comp.hasSourceRect) {
                        comp.source.width = comp.initialSourceRect.width;
                    }
                    if (comp.source.height == 0.0f && comp.hasSourceRect) {
                        comp.source.height = comp.initialSourceRect.height;
                    }
                    return true;
                }
            );
        }

        void set_srcY(float v) {
            registry.updateComponent<COMPONENT::sprite>(entityId,
                [v](COMPONENT::sprite &comp)
                {
                    if (comp.source.y == v)
                        return false;
                    comp.source.y = v;
                    return true;
                }
            );
        }

        float get_srcX() const {
            return registry.getComponents<COMPONENT::sprite>()[entityId].value().source.x;
        }

        float get_srcY() const {
            return registry.getComponents<COMPONENT::sprite>()[entityId].value().source.y;
        }

        float get_srcWidth() const {
            return registry.getComponents<COMPONENT::sprite>()[entityId].value().source.width;
        }

        float get_srcHeight() const {
            return registry.getComponents<COMPONENT::sprite>()[entityId].value().source.height;
        }
    };

    /**
     * @brief rtype::engine::component::game_state lua proxy
     *
     */
    struct GameStateProxy {
        size_t entityId;
        rtype::engine::Registry &registry;

        bool has_component() const {
            const auto &components = registry.getComponents<COMPONENT::game_state>();
            return entityId < components.size() && components[entityId].has_value();
        }

        void set_state(int state) {
            if (!has_component())
                return;
            registry.updateComponent<COMPONENT::game_state>(entityId,
                [state](COMPONENT::game_state &comp)
                {
                    COMPONENT::GameStateType newState = static_cast<COMPONENT::GameStateType>(state);
                    if (comp.state == newState)
                        return false;
                    comp.state = newState;
                    comp.stateTime = 0.0f;
                    comp.transitionTriggered = false;
                    return true;
                }
            );
        }

        int get_state() const {
            if (!has_component())
                return static_cast<int>(COMPONENT::GameStateType::PLAYING);
            return static_cast<int>(registry.getComponents<COMPONENT::game_state>()[entityId].value().state);
        }

        void set_win_scene_id(uint32_t sceneId) {
            if (!has_component())
                return;
            registry.updateComponent<COMPONENT::game_state>(entityId,
                [sceneId](COMPONENT::game_state &comp)
                {
                    if (comp.winSceneId == sceneId)
                        return false;
                    comp.winSceneId = sceneId;
                    return true;
                }
            );
        }

        uint32_t get_win_scene_id() const {
            if (!has_component())
                return 0;
            return registry.getComponents<COMPONENT::game_state>()[entityId].value().winSceneId;
        }

        void set_lose_scene_id(uint32_t sceneId) {
            if (!has_component())
                return;
            registry.updateComponent<COMPONENT::game_state>(entityId,
                [sceneId](COMPONENT::game_state &comp)
                {
                    if (comp.loseSceneId == sceneId)
                        return false;
                    comp.loseSceneId = sceneId;
                    return true;
                }
            );
        }

        uint32_t get_lose_scene_id() const {
            if (!has_component())
                return 0;
            return registry.getComponents<COMPONENT::game_state>()[entityId].value().loseSceneId;
        }

        float get_state_time() const {
            if (!has_component())
                return 0.0f;
            return registry.getComponents<COMPONENT::game_state>()[entityId].value().stateTime;
        }

        void set_transition_delay(float delay) {
            if (!has_component())
                return;
            registry.updateComponent<COMPONENT::game_state>(entityId,
                [delay](COMPONENT::game_state &comp)
                {
                    if (comp.transitionDelay == delay)
                        return false;
                    comp.transitionDelay = delay;
                    return true;
                }
            );
        }

        float get_transition_delay() const {
            if (!has_component())
                return 0.0f;
            return registry.getComponents<COMPONENT::game_state>()[entityId].value().transitionDelay;
        }

        bool is_transition_triggered() const {
            if (!has_component())
                return false;
            return registry.getComponents<COMPONENT::game_state>()[entityId].value().transitionTriggered;
        }
    };
}

#endif /* !UTL_SCRIPTS_PROXIES_HPP_ */
