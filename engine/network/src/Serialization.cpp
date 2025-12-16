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

    buffer.reserve(2 /* opcode + data_size */ + packet.data_size * 2 /* client_id + is_ready */);

    // Opcode.
    buffer.push_back(packet.opcode);

    // Data size.
    buffer.push_back(packet.data_size);

    // Check if packet.data contains the same number of elements as packet.data_size.
    if (packet.data.size() != packet.data_size) {
        std::cerr << "invalid number of elements in data field of lobby state packet" << std::endl;
        return std::vector<uint8_t>();
    }

    // Data.
    for (const rtype::engine::network::lobby_state_data_t &data : packet.data) {
        buffer.push_back(data.client_id);
        buffer.push_back(data.is_ready);
    }

    return buffer;
}

std::optional<rtype::engine::network::lobby_state_packet_t> rtype::engine::network::Serialization::deserialize_lobby_state_buffer(const std::vector<uint8_t> &buffer) const {
    lobby_state_packet_t packet;
    size_t buffer_size = buffer.size();

    // Check if opcode and data size are at least present.
    if (buffer_size < 2) {
        std::cerr << "missing or incomplete header in lobby state buffer" << std::endl;
        return std::nullopt;
    }

    packet.opcode = buffer[0];
    packet.data_size = buffer[1];

    // Check if the buffer contains all the bytes.
    size_t expected_size = 2 /* opcode + data_size */ + packet.data_size * 2 /* client_id + is_ready */;

    if (buffer_size != expected_size) {
        std::cerr << "invalid number of bytes in lobby state buffer" << std::endl;
        return std::nullopt;
    }

    packet.data.reserve(packet.data_size);

    for (uint8_t i = 0; i < packet.data_size; i++) {
        size_t offset = 2 + i * 2; // Offset, starting from 2 to skip opcode and data_size bytes.
        lobby_state_data_t item;

        item.client_id = buffer[offset];
        item.is_ready = buffer[offset + 1];
        packet.data.push_back(item);
    }

    return packet;
}

void rtype::engine::network::Serialization::deserialize_entity_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const {
    size_t i = 0;
    size_t buffer_size = buffer.size();

    // Check if all the required fields are present.
    if (buffer_size < 12 /* opcode + entity_id + component_id + data_size */) {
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

    std::optional<uint64_t> entity_id = net_buffer_read<uint64_t>(buffer, i);
    std::optional<rtype::engine::network::Component> component_id = net_buffer_read<rtype::engine::network::Component>(buffer, i);
    std::optional<uint16_t> data_size = net_buffer_read<uint16_t>(buffer, i);

    if (!entity_id || !component_id || !data_size) {
        return;
    }

    // Check data_size sanity.
    if (*data_size != buffer_size - i) {
        std::cerr << __func__ << ": uncorresponding data size (current: " << buffer_size - i << " ; expected: " << *data_size << ")" << std::endl;
        return;
    }

    // Component not found.
    if (this->_updateFunctionsMap.find(*component_id) == this->_updateFunctionsMap.end()) {
        std::cerr << __func__ << ": unknown component (received: " << static_cast<int>(*component_id) << ")" << std::endl;
        return;
    }

    // Call the update function of the component.
    this->_updateFunctionsMap.at(*component_id)(*this, registry, buffer, *entity_id, i);
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_entity_update_data(uint64_t entity_id, const std::vector<uint8_t> &data) {
    std::vector<uint8_t> buffer;
    size_t data_size = data.size();

    buffer.reserve(10 /* entity_id + entity_data_size */ + data_size);
    net_buffer_append(buffer, entity_id);
    net_buffer_append(buffer, static_cast<uint16_t>(data_size));
    buffer += data;
    return buffer;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_world_update_packet(const std::vector<uint8_t> &data) {
    std::vector<uint8_t> buffer;
    size_t data_size = data.size();

    buffer.reserve(3 /* opcode + data_size */ + data_size);
    buffer.push_back(rtype::engine::network::OpCode::WORLD_UPDATE);
    net_buffer_append(buffer, static_cast<uint16_t>(data_size));
    buffer += data;
    return buffer;
}

void rtype::engine::network::Serialization::deserialize_world_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const {
    size_t i = 0;
    size_t buffer_size = buffer.size();

    // Check if all the required fields are present.
    if (buffer_size < 3 /* opcode + data_size */) {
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

    std::optional<uint16_t> data_size = net_buffer_read<uint16_t>(buffer, i);

    if (!data_size) {
        return;
    }

    // Check data_size sanity.
    if (*data_size != buffer_size - i) {
        std::cerr << __func__ << ": uncorresponding data size (current: " << buffer_size - i << " ; expected: " << *data_size << ")" << std::endl;
        return;
    }

    // Explore all the entities listed.
    while (i < buffer_size) {
        std::optional<size_t> entity_id = net_buffer_read<size_t>(buffer, i);
        std::optional<uint16_t> entity_data_size = net_buffer_read<uint16_t>(buffer, i);

        if (!entity_id || !entity_data_size) {
            return;
        }

        size_t bytes_to_explore = i + *entity_data_size;

        // Explore all the components of the current entity.
        while (i < bytes_to_explore) {
            std::optional<rtype::engine::network::Component> component_id = net_buffer_read<rtype::engine::network::Component>(buffer, i);

            if (!component_id) {
                return;
            }

            // Component not found.
            if (this->_updateFunctionsMap.find(*component_id) == this->_updateFunctionsMap.end()) {
                std::cerr << __func__ << ": unknown component (received: " << static_cast<int>(*component_id) << ")" << std::endl;
                continue;
            }

            // Call the update function of the component.
            this->_updateFunctionsMap.at(*component_id)(*this, registry, buffer, *entity_id, i);
        }
    }
}
