/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** net_data_reasons
*/

#ifndef NET_DATA_REASONS_HPP_
#define NET_DATA_REASONS_HPP_

#include <cstdint>
#include <unordered_map>
#include <string>

namespace rtype::engine::network {
    /**
     * @brief Network reasons enum
     *
     */
    enum Reason : uint8_t {
        UNSPECIFIED,
        FULL,
        CONNECTION_ERROR,
        CHEATER,
        SERVER_CLOSED,
        INACTIVE,
        NO_MORE_ENTITY_CONTROLLABLE
    };

    /**
     * @brief Reasons map affecting a message to a reason
     * 
     */
    inline const std::unordered_map<Reason, std::string> reasonsMap = {
        {rtype::engine::network::Reason::UNSPECIFIED, "Unspecified reason"},
        {rtype::engine::network::Reason::FULL, "Full"},
        {rtype::engine::network::Reason::CONNECTION_ERROR, "Connection error"},
        {rtype::engine::network::Reason::CHEATER, "Cheater"},
        {rtype::engine::network::Reason::SERVER_CLOSED, "Server closed"},
        {rtype::engine::network::Reason::INACTIVE, "Inactive"},
        {rtype::engine::network::Reason::NO_MORE_ENTITY_CONTROLLABLE, "No more entity controllable"},
    };
}

#endif /* !NET_DATA_REASONS_HPP_ */
