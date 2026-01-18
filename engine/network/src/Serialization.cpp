/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Serialization
*/

#include "Serialization.hpp"

const std::unordered_map<
    rtype::engine::network::Component,
    std::function<void (
        const rtype::engine::network::Serialization &,
        rtype::engine::Registry &,
        const std::vector<uint8_t> &,
        const size_t &,
        size_t &
    )>
> rtype::engine::network::Serialization::_updateFunctionsMap = {
    {
        rtype::engine::network::Component::POSITION,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<float> x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> y = ser.net_buffer_read<float>(buffer, i);

            if (!x || !y) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::position>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::position{*x, *y});
            } else {
                registry.getComponents<rtype::engine::component::position>()[entity_id].value().x = *x;
                registry.getComponents<rtype::engine::component::position>()[entity_id].value().y = *y;
            }
        }
    },
    {
        rtype::engine::network::Component::PROPOSED_POSITION,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<float> x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> y = ser.net_buffer_read<float>(buffer, i);

            if (!x || !y) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::proposed_position>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::proposed_position{*x, *y});
            } else {
                registry.getComponents<rtype::engine::component::proposed_position>()[entity_id].value().x = *x;
                registry.getComponents<rtype::engine::component::proposed_position>()[entity_id].value().y = *y;
            }
        }
    },
    {
        rtype::engine::network::Component::VELOCITY,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<float> x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> y = ser.net_buffer_read<float>(buffer, i);

            if (!x || !y) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::velocity>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::velocity{*x, *y});
            } else {
                registry.getComponents<rtype::engine::component::velocity>()[entity_id].value().x = *x;
                registry.getComponents<rtype::engine::component::velocity>()[entity_id].value().y = *y;
            }
        }
    },
    {
        rtype::engine::network::Component::DRAWABLE,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<Color> color = ser.net_buffer_read<Color>(buffer, i);
            std::optional<float> height = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> width = ser.net_buffer_read<float>(buffer, i);

            if (!color || !height || !width) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::drawable>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::drawable{*width, *height, *color});
            } else {
                registry.getComponents<rtype::engine::component::drawable>()[entity_id].value().color = *color;
                registry.getComponents<rtype::engine::component::drawable>()[entity_id].value().width = *width;
                registry.getComponents<rtype::engine::component::drawable>()[entity_id].value().height= *height;
            }
        }
    },
    {
        rtype::engine::network::Component::CONTROLLABLE,
        [](
            const Serialization &,
            Registry &registry,
            const std::vector<uint8_t> &,
            const size_t &entity_id,
            size_t &
        ) {
            if (!registry.getComponents<rtype::engine::component::controllable>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::controllable{});
            }
        }
    },
    {
        rtype::engine::network::Component::SCRIPT,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<char> c = ser.net_buffer_read<char>(buffer, i);

            if (!c) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::script>()[entity_id].has_value()) {
                if (*c == '\0') {
                    return;
                }
                registry.addComponent(entity_id, rtype::engine::component::script{std::string(1, *c)});
            } else {
                if (*c == '\0') {
                    registry.getComponents<rtype::engine::component::script>()[entity_id].value().filePath.clear();
                } else {
                    registry.getComponents<rtype::engine::component::script>()[entity_id].value().filePath += *c;
                }
            }
        }
    },
    {
        rtype::engine::network::Component::RECTANGULAR_HITBOX,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<unsigned int> width = ser.net_buffer_read<unsigned int>(buffer, i);
            std::optional<unsigned int> height = ser.net_buffer_read<unsigned int>(buffer, i);

            if (!width || !height) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::rectangular_hitbox>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::rectangular_hitbox{*height, *width});
            } else {
                registry.getComponents<rtype::engine::component::rectangular_hitbox>()[entity_id].value().height = *height;
                registry.getComponents<rtype::engine::component::rectangular_hitbox>()[entity_id].value().width = *width;
            }
        }
    },
    {
        rtype::engine::network::Component::LAYER,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<unsigned int> id = ser.net_buffer_read<unsigned int>(buffer, i);

            if (!id) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::layer>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::layer{std::list<unsigned int>{*id}});
            } else {
                registry.getComponents<rtype::engine::component::layer>()[entity_id].value().layerIds.push_back(*id);
            }
        }
    },
    {
        rtype::engine::network::Component::MASK,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<unsigned int> id = ser.net_buffer_read<unsigned int>(buffer, i);

            if (!id) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::mask>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::mask{std::list<unsigned int>{*id}});
            } else {
                registry.getComponents<rtype::engine::component::mask>()[entity_id].value().layerIds.push_back(*id);
            }
        }
    },
    {
        rtype::engine::network::Component::COLLISION,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<size_t> e_id = ser.net_buffer_read<size_t>(buffer, i);
            std::optional<float> x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> y = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> toi = ser.net_buffer_read<float>(buffer, i);

            if (!e_id || !x || !y || !toi) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::collision>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::collision{*e_id, *x, *y, *toi});
            } else {
                registry.getComponents<rtype::engine::component::collision>()[entity_id].value().entityId = *e_id;
                registry.getComponents<rtype::engine::component::collision>()[entity_id].value().x = *x;
                registry.getComponents<rtype::engine::component::collision>()[entity_id].value().y = *y;
                registry.getComponents<rtype::engine::component::collision>()[entity_id].value().toi = *toi;
            }
        }
    },
    {
        rtype::engine::network::Component::ELAPSED_TIME,
        [](
            const Serialization &,
            Registry &registry,
            const std::vector<uint8_t> &,
            const size_t &entity_id,
            size_t &
        ) {
            if (!registry.getComponents<rtype::engine::component::elapsed_time>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::elapsed_time{});
            }
        }
    },
    {
        rtype::engine::network::Component::TRANSFORM2D,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<float> pos_x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> pos_y = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> rotation = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> scale_x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> scale_y = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> origin_x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> origin_y = ser.net_buffer_read<float>(buffer, i);

            if (!pos_x || !pos_y || !rotation || !scale_x || !scale_y || !origin_x || !origin_y) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::transform2d>()[entity_id].has_value()) {
                rtype::engine::component::transform2d transform;
                transform.position = {*pos_x, *pos_y};
                transform.rotation = *rotation;
                transform.scale = {*scale_x, *scale_y};
                transform.origin = {*origin_x, *origin_y};
                registry.addComponent(entity_id, std::move(transform));
            } else {
                auto &transform = registry.getComponents<rtype::engine::component::transform2d>()[entity_id].value();
                transform.position = {*pos_x, *pos_y};
                transform.rotation = *rotation;
                transform.scale = {*scale_x, *scale_y};
                transform.origin = {*origin_x, *origin_y};
            }
        }
    },
    {
        rtype::engine::network::Component::SPRITE,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            // Read texture path (null-terminated string)
            std::string texturePath;
            while (i < buffer.size()) {
                std::optional<char> c = ser.net_buffer_read<char>(buffer, i);
                if (!c || *c == '\0') {
                    break;
                }
                texturePath += *c;
            }

            // Read source rectangle
            std::optional<float> source_x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> source_y = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> source_width = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> source_height = ser.net_buffer_read<float>(buffer, i);

            // Read tint color
            std::optional<uint8_t> tint_r = ser.net_buffer_read<uint8_t>(buffer, i);
            std::optional<uint8_t> tint_g = ser.net_buffer_read<uint8_t>(buffer, i);
            std::optional<uint8_t> tint_b = ser.net_buffer_read<uint8_t>(buffer, i);
            std::optional<uint8_t> tint_a = ser.net_buffer_read<uint8_t>(buffer, i);

            if (!source_x || !source_y || !source_width || !source_height || !tint_r || !tint_g || !tint_b || !tint_a) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::sprite>()[entity_id].has_value()) {
                rtype::engine::component::sprite sprite(texturePath, {*source_x, *source_y, *source_width, *source_height});
                sprite.tint = {*tint_r, *tint_g, *tint_b, *tint_a};
                registry.addComponent(entity_id, std::move(sprite));
            } else {
                auto &sprite = registry.getComponents<rtype::engine::component::sprite>()[entity_id].value();
                sprite.texturePath = texturePath;
                sprite.source = {*source_x, *source_y, *source_width, *source_height};
                sprite.tint = {*tint_r, *tint_g, *tint_b, *tint_a};
                if (!sprite.loaded) {
                    sprite.loadTexture();
                }
            }
        }
    },
    {
        rtype::engine::network::Component::SCROLLING_BACKGROUND,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<float> scroll_x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> scroll_y = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> offset_x = ser.net_buffer_read<float>(buffer, i);
            std::optional<float> offset_y = ser.net_buffer_read<float>(buffer, i);
            std::optional<uint8_t> autoScroll = ser.net_buffer_read<uint8_t>(buffer, i);

            if (!scroll_x || !scroll_y || !offset_x || !offset_y || !autoScroll) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::scrolling_background>()[entity_id].has_value()) {
                rtype::engine::component::scrolling_background scroll;
                scroll.scrollSpeed = {*scroll_x, *scroll_y};
                scroll.currentOffset = {*offset_x, *offset_y};
                scroll.autoScroll = (*autoScroll != 0);
                registry.addComponent(entity_id, std::move(scroll));
            } else {
                auto &scroll = registry.getComponents<rtype::engine::component::scrolling_background>()[entity_id].value();
                scroll.scrollSpeed = {*scroll_x, *scroll_y};
                scroll.currentOffset = {*offset_x, *offset_y};
                scroll.autoScroll = (*autoScroll != 0);
            }
        }
    },
    {
        rtype::engine::network::Component::NAME,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<char> c = ser.net_buffer_read<char>(buffer, i);

            if (!c) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::name>()[entity_id].has_value()) {
                if (*c == '\0') {
                    return;
                }
                registry.addComponent(entity_id, rtype::engine::component::name{std::string(1, *c)});
            } else {
                if (*c == '\0') {
                    registry.getComponents<rtype::engine::component::name>()[entity_id]->name.clear();
                } else {
                    registry.getComponents<rtype::engine::component::name>()[entity_id]->name += *c;
                }
            }
        }
    },
    {
        rtype::engine::network::Component::GROUP,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<char> c = ser.net_buffer_read<char>(buffer, i);

            if (!c) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::group>()[entity_id].has_value()) {
                if (*c == '\0') {
                    return;
                }
                registry.addComponent(entity_id, rtype::engine::component::group{std::string(1, *c)});
            } else {
                if (*c == '\0') {
                    registry.getComponents<rtype::engine::component::group>()[entity_id]->group.clear();
                } else {
                    registry.getComponents<rtype::engine::component::group>()[entity_id]->group += *c;
                }
            }
        }
    },
    {
        rtype::engine::network::Component::SCORE_INT,
        [](
            const Serialization &ser,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<long> score = ser.net_buffer_read<long>(buffer, i);

            if (!score) {
                return;
            }

            if (!registry.getComponents<rtype::engine::component::score_int>()[entity_id].has_value()) {
                registry.addComponent(entity_id, rtype::engine::component::score_int{*score});
            } else {
                registry.getComponents<rtype::engine::component::score_int>()[entity_id]->score = *score;
            }
        }
    }
};

rtype::engine::network::OpCode rtype::engine::network::Serialization::get_opcode(const std::vector<uint8_t> &buffer) const {
    if (buffer.size() < 1) {
        std::cerr << "missing opcode" << std::endl;
        return rtype::engine::network::OpCode::INVALID;
    }
    return static_cast<rtype::engine::network::OpCode>(buffer[0]);
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_lobby_state_packet(const lobby_state_packet_t &packet) const {
    std::vector<uint8_t> buffer;

    buffer.reserve(1 /* opcode */ + packet.players.size() * 2 /* client_id + is_ready */);

    // Opcode.
    buffer.push_back(packet.opcode);

    // Data.
    for (const rtype::engine::network::player_t &player : packet.players) {
        buffer.push_back(player.client_id);
        buffer.push_back(player.is_ready);
    }

    return buffer;
}

std::optional<rtype::engine::network::lobby_state_packet_t> rtype::engine::network::Serialization::deserialize_lobby_state_buffer(const std::vector<uint8_t> &buffer) const {
    lobby_state_packet_t packet;
    size_t buffer_size = buffer.size();
    size_t i = 0;

    // Check if opcode field is at least present.
    if (buffer_size < 1) {
        std::cerr << "missing or incomplete header in lobby state buffer" << std::endl;
        return std::nullopt;
    }

    // OpCode extraction.
    std::optional<uint8_t> opcode = net_buffer_read<uint8_t>(buffer, i);

    if (!opcode) {
        return std::nullopt;
    }

    // Check OpCode sanity.
    if (*opcode != rtype::engine::network::OpCode::LOBBY_STATE) {
        std::cerr << __func__ << ": invalid opcode (received: " << static_cast<int>(*opcode) << ")" << std::endl;
        return std::nullopt;
    }

    packet.opcode = *opcode;

    while (i < buffer_size) {
        player_t player;
        std::optional<uint8_t> client_id = net_buffer_read<uint8_t>(buffer, i);
        std::optional<uint8_t> is_ready = net_buffer_read<uint8_t>(buffer, i);

        if (!client_id || !is_ready) {
            return packet;
        }

        player.client_id = *client_id;
        player.is_ready = *is_ready;
        packet.players.push_back(player);
    }

    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_entity(uint64_t entity_id, const std::vector<uint8_t> &data) const {
    std::vector<uint8_t> buffer;
    size_t data_size = data.size();

    buffer.reserve(10 /* entity_id + data_size */ + data_size);
    net_buffer_append(buffer, entity_id);
    net_buffer_append(buffer, static_cast<uint16_t>(data_size));
    buffer += data;
    return buffer;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_world_update_packet(const std::vector<uint8_t> &data) const {
    std::vector<uint8_t> buffer;

    buffer.reserve(1 /* opcode */ + data.size());
    buffer.push_back(rtype::engine::network::OpCode::WORLD_UPDATE);
    buffer += data;
    return buffer;
}

void rtype::engine::network::Serialization::deserialize_world_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const {
    size_t i = 0;
    size_t buffer_size = buffer.size();

    // Check if all the required fields are present.
    if (buffer_size < 1 /* opcode */) {
        std::cerr << __func__ << ": missing required fields (size: " << buffer_size << ")" << std::endl;
        return;
    }

    // OpCode extraction.
    std::optional<uint8_t> opcode = net_buffer_read<uint8_t>(buffer, i);

    if (!opcode) {
        return;
    }

    // Check OpCode sanity.
    if (*opcode != rtype::engine::network::OpCode::WORLD_UPDATE) {
        std::cerr << __func__ << ": invalid opcode (received: " << static_cast<int>(*opcode) << ")" << std::endl;
        return;
    }

    // Explore all the entities listed.
    while (i < buffer_size) {
        std::optional<size_t> entity_id = net_buffer_read<size_t>(buffer, i);
        std::optional<uint16_t> entity_data_size = net_buffer_read<uint16_t>(buffer, i);

        if (!entity_id || !entity_data_size) {
            return;
        }

        if (!this->update_entity_components(*entity_id, *entity_data_size, registry, buffer, i)) {
            return;
        }
    }
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_entity_update_packet(const std::vector<uint8_t> &data) const {
    std::vector<uint8_t> buffer;

    buffer.reserve(1 /* opcode */ + data.size());
    buffer.push_back(rtype::engine::network::OpCode::ENTITY_UPDATE);
    buffer += data;
    return buffer;
}

void rtype::engine::network::Serialization::deserialize_entity_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const {
    size_t i = 0;
    size_t buffer_size = buffer.size();

    // Check if all the required fields are present.
    if (buffer_size < 11 /* opcode + entity_id + data_size */) {
        std::cerr << __func__ << ": missing required fields (size: " << buffer_size << ")" << std::endl;
        return;
    }

    // OpCode extraction.
    std::optional<uint8_t> opcode = net_buffer_read<uint8_t>(buffer, i);

    if (!opcode) {
        return;
    }

    // Check OpCode sanity.
    if (*opcode != rtype::engine::network::OpCode::ENTITY_UPDATE) {
        std::cerr << __func__ << ": invalid opcode (received: " << static_cast<int>(*opcode) << ")" << std::endl;
        return;
    }

    std::optional<size_t> entity_id = net_buffer_read<size_t>(buffer, i);
    std::optional<uint16_t> data_size = net_buffer_read<uint16_t>(buffer, i);

    if (!entity_id || !data_size) {
        return;
    }

    this->update_entity_components(*entity_id, *data_size, registry, buffer, i);
}

bool rtype::engine::network::Serialization::update_entity_components(
    const size_t &entity_id,
    const uint16_t &data_size,
    Registry &registry,
    const std::vector<uint8_t> &buffer,
    size_t &i
) const {
    size_t bytes_to_explore = i + data_size;

    // Explore all the components of the current entity.
    while (i < bytes_to_explore) {
        std::optional<rtype::engine::network::Component> component_id = net_buffer_read<rtype::engine::network::Component>(buffer, i);

        if (!component_id) {
            return false;
        }

        if (!this->update_component(entity_id, *component_id, registry, buffer, i)) {
            return false;
        }
    }
    return true;
}

bool rtype::engine::network::Serialization::update_component(
    const size_t &entity_id,
    const rtype::engine::network::Component &component_id,
    Registry &registry,
    const std::vector<uint8_t> &buffer,
    size_t &i
) const {
    // Component not found.
    if (this->_updateFunctionsMap.find(component_id) == this->_updateFunctionsMap.end()) {
        std::cerr << __func__ << ": unknown component (received: " << static_cast<int>(component_id) << ")" << std::endl;
        return false;
    }

    // Call the update function of the component.
    this->_updateFunctionsMap.at(component_id)(*this, registry, buffer, entity_id, i);
    return true;
}
