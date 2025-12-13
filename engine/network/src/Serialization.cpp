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
            const Serialization &obj,
            Registry &registry,
            const std::vector<uint8_t> &buffer,
            const size_t &entity_id,
            size_t &i
        ) {
            std::optional<float> x = obj.net_buffer_read<float>(buffer, i);
            std::optional<float> y = obj.net_buffer_read<float>(buffer, i);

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
};

rtype::engine::network::OpCode rtype::engine::network::Serialization::get_opcode(const std::vector<uint8_t> &buffer) const {
    if (buffer.size() < 1) {
        std::cerr << "missing opcode" << std::endl;
        return rtype::engine::network::OpCode::INVALID;
    }
    return static_cast<rtype::engine::network::OpCode>(buffer[0]);
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_ping_packet(const ping_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::ping_packet_t> rtype::engine::network::Serialization::deserialize_ping_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(ping_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete ping packet" << std::endl;
        return std::nullopt;
    }

    ping_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_connect_packet(const connect_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::connect_packet_t> rtype::engine::network::Serialization::deserialize_connect_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(connect_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete connect packet" << std::endl;
        return std::nullopt;
    }

    connect_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_accept_packet(const accept_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::accept_packet_t> rtype::engine::network::Serialization::deserialize_accept_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(accept_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete accept packet" << std::endl;
        return std::nullopt;
    }

    accept_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_deny_packet(const deny_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::deny_packet_t> rtype::engine::network::Serialization::deserialize_deny_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(deny_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete deny packet" << std::endl;
        return std::nullopt;
    }

    deny_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_disconnect_packet(const disconnect_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::disconnect_packet_t> rtype::engine::network::Serialization::deserialize_disconnect_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(disconnect_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete disconnect packet" << std::endl;
        return std::nullopt;
    }

    disconnect_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_kick_packet(const kick_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::kick_packet_t> rtype::engine::network::Serialization::deserialize_kick_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(kick_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete kick packet" << std::endl;
        return std::nullopt;
    }

    kick_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_join_lobby_packet(const join_lobby_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::join_lobby_packet_t> rtype::engine::network::Serialization::deserialize_join_lobby_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(join_lobby_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete join lobby packet" << std::endl;
        return std::nullopt;
    }

    join_lobby_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_accept_lobby_packet(const accept_lobby_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::accept_lobby_packet_t> rtype::engine::network::Serialization::deserialize_accept_lobby_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(accept_lobby_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete accept lobby packet" << std::endl;
        return std::nullopt;
    }

    accept_lobby_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_deny_lobby_packet(const deny_lobby_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::deny_lobby_packet_t> rtype::engine::network::Serialization::deserialize_deny_lobby_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(deny_lobby_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete deny lobby packet" << std::endl;
        return std::nullopt;
    }

    deny_lobby_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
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

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_ready_packet(const ready_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::ready_packet_t> rtype::engine::network::Serialization::deserialize_ready_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(ready_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete ready packet" << std::endl;
        return std::nullopt;
    }

    ready_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_start_game_packet(const start_game_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::start_game_packet_t> rtype::engine::network::Serialization::deserialize_start_game_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(start_game_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete start game packet" << std::endl;
        return std::nullopt;
    }

    start_game_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_entity_update_data(uint64_t entity_id, const std::vector<uint8_t> &data) {
    std::vector<uint8_t> buffer;
    size_t data_size = data.size();

    buffer.reserve(9 /* entity_id + entity_data_size */ + data_size);
    net_buffer_append(buffer, entity_id);
    buffer.push_back(data_size);
    buffer += data;
    return buffer;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_world_update_packet(const std::vector<uint8_t> &data) {
    std::vector<uint8_t> buffer;
    size_t data_size = data.size();

    buffer.reserve(2 /* opcode + data_size */ + data_size);
    buffer.push_back(rtype::engine::network::OpCode::WORLD_UPDATE);
    buffer.push_back(data_size);
    buffer += data;
    return buffer;
}

void rtype::engine::network::Serialization::deserialize_world_update_buffer(Registry &registry, const std::vector<uint8_t> &buffer) const {
    size_t i = 0;
    size_t buffer_size = buffer.size();

    // Check if all the required fields are present.
    if (buffer_size < 2 /* opcode + data_size */) {
        std::cerr << "missing required fields in world update buffer" << std::endl;
        return;
    }

    // OpCode extraction.
    std::optional<uint8_t> opcode = net_buffer_read<uint8_t>(buffer, i);

    if (!opcode) {
        return;
    }

    // Check OpCode sanity.
    if (*opcode != rtype::engine::network::OpCode::WORLD_UPDATE) {
        std::cerr << "invalid opcode" << std::endl;
        return;
    }

    std::optional<uint8_t> data_size = net_buffer_read<uint8_t>(buffer, i);

    if (!data_size) {
        return;
    }

    // Check data_size sanity.
    if (*data_size != buffer_size - i) {
        std::cerr << "uncorresponding data size" << std::endl;
        return;
    }

    // Explore all the entities listed.
    while (i < buffer_size) {
        std::optional<size_t> entity_id = net_buffer_read<size_t>(buffer, i);
        std::optional<uint8_t> entity_data_size = net_buffer_read<uint8_t>(buffer, i);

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
                std::cerr << "unknown component" << std::endl;
                continue;
            }

            // Call the update function of the component.
            this->_updateFunctionsMap.at(*component_id)(*this, registry, buffer, *entity_id, i);
        }
    }
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_entity_destroy_packet(const entity_destroy_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::entity_destroy_packet_t> rtype::engine::network::Serialization::deserialize_entity_destroy_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(entity_destroy_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete entity destroy packet" << std::endl;
        return std::nullopt;
    }

    entity_destroy_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_input_packet(const input_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::input_packet_t> rtype::engine::network::Serialization::deserialize_input_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(input_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete input packet" << std::endl;
        return std::nullopt;
    }

    input_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_death_packet(const death_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::death_packet_t> rtype::engine::network::Serialization::deserialize_death_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(death_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete death packet" << std::endl;
        return std::nullopt;
    }

    death_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_win_packet(const win_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::win_packet_t> rtype::engine::network::Serialization::deserialize_win_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(win_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete win packet" << std::endl;
        return std::nullopt;
    }

    win_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}

std::vector<uint8_t> rtype::engine::network::Serialization::serialize_lose_packet(const lose_packet_t &packet) const {
    size_t packet_size = sizeof(packet);
    std::vector<uint8_t> buffer(packet_size);

    std::memcpy(buffer.data(), &packet, packet_size);
    return buffer;
}

std::optional<rtype::engine::network::lose_packet_t> rtype::engine::network::Serialization::deserialize_lose_buffer(const std::vector<uint8_t> &buffer) const {
    size_t packet_size = sizeof(lose_packet_t);

    if (buffer.size() < packet_size) {
        std::cerr << "incomplete lose packet" << std::endl;
        return std::nullopt;
    }

    lose_packet_t packet;

    std::memcpy(&packet, buffer.data(), packet_size);
    return packet;
}
