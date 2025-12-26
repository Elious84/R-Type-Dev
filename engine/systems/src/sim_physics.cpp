/*
** EPITECH PROJECT, 2025
** bootstrap
** File description:
** Position
*/

#include "sim_physics.hpp"

/**
 * @brief Retrieves the collision component for a given entity, if it exists.
 *
 * @param cols Array of collision components.
 * @param entityI Index of the entity to query.
 * @return std::optional<COMPONENT::collision> Collision component if present, otherwise std::nullopt.
 */
static std::optional<COMPONENT::collision> getCollisions(containers::hybrid_array<COMPONENT::collision> &cols, size_t entityI) {
    if (cols.size() > entityI)
        return cols[entityI];
    return std::nullopt;
}

/**
 * @brief Computes the resolved position after applying collision response.
 *
 * Applies time-of-impact (TOI) and slides along the collision normal.
 *
 * @param pos Current position of the entity.
 * @param pPos Proposed target position of the entity.
 * @param col Collision component containing TOI and collision normal.
 * @return rtype::vec2f The resolved position after collision.
 */
static rtype::vec2f resolvePosition(rtype::engine::component::position &pos,
    rtype::engine::component::proposed_position &pPos,
    rtype::engine::component::collision &col
)
{
    float movementX  = pPos.x - pos.x; // Proposed movement
    float movementY  = pPos.y - pos.y;
    float traveledX  = movementX * col.toi; // Distance to travel before collision
    float traveledY  = movementY * col.toi;
    float remainingX = movementX * (1.0f - col.toi); // Distance from collision to target
    float remainingY = movementY * (1.0f - col.toi);
    float dot = remainingX * col.x + remainingY * col.y;

    remainingX -= col.x * dot;
    remainingY -= col.y * dot;
    // Resolve postition
    return rtype::vec2f{pos.x + traveledX + remainingX, pos.y + traveledY + remainingY};
}

/**
 * @brief Updates the entity's proposed position based on collisions and returns final position.
 *
 * Cancels movement along axes where a collision occurred and ensures proper sliding.
 *
 * @param registry Reference to the ECS registry.
 * @param entityId The ID of the entity being updated.
 * @param pos Current position of the entity.
 * @param pPos Proposed position of the entity.
 * @param col Collision component for the entity.
 * @return rtype::vec2f The final resolved position of the entity after collisions.
 */
static rtype::vec2f handleCollisions(rtype::engine::Registry &registry,
    size_t &entityId,
    rtype::engine::component::position &pos,
    rtype::engine::component::proposed_position &pPos,
    rtype::engine::component::collision &col
)
{
    rtype::vec2f finalPos = resolvePosition(pos, pPos, col);

    // Cancel blocked intent
    if (col.x != 0.0f)
        registry.updateComponent<COMPONENT::proposed_position>(entityId,
            [finalPos](COMPONENT::proposed_position &pPos)
            {
                pPos.x = finalPos.x;
            }
        );
    if (col.y != 0.0f)
        registry.updateComponent<COMPONENT::proposed_position>(entityId,
            [finalPos](COMPONENT::proposed_position &pPos)
            {
                pPos.y = finalPos.y;
            }
        );
    return finalPos;
}

void rtype::engine::system::position_system(const float &,
    rtype::engine::Registry &registry,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::collision> &cols
)
{
    const auto& collisions = registry.getLetterBox().read<rtype::engine::event::collision>();

    for (const auto& ev : collisions) {
        std::cout << "col ph: " << ev.senderId << std::endl;
    }
    std::cout << "[Physics] Registry address: " << &registry << std::endl;


    for (auto &&[entityId, pos, pPos] : rtype::IndexedZipper(poss, pPoss)) {
        std::optional<COMPONENT::collision> colOpt = getCollisions(cols, entityId);
        rtype::vec2f finalPos{pPos.x, pPos.y};

        if (colOpt.has_value()) {
            finalPos = handleCollisions(registry, entityId, pos, pPos, colOpt.value());
        }
        if (pos.x != finalPos.x || pos.y != finalPos.y) {
            registry.updateComponent<COMPONENT::position>(entityId,
                [finalPos](COMPONENT::position &pos)
                {
                    pos.x = finalPos.x;
                    pos.y = finalPos.y;
                }
            );
        }
    }
}

void rtype::engine::system::movement_system(const float &deltaTime,
    rtype::engine::Registry &registry,
    containers::hybrid_array<COMPONENT::position> &poss,
    containers::hybrid_array<COMPONENT::proposed_position> &pPoss,
    containers::hybrid_array<COMPONENT::velocity> &vels
)
{
    // std::cout << "mov" << std::endl;

    const auto& collisions = registry.getLetterBox().read<rtype::engine::event::collision>();

    for (const auto& ev : collisions) {
        std::cout << "col ph: " << ev.senderId << std::endl;
    }

    for (auto &&[entityId,pos, ppos, vel] : rtype::IndexedZipper(poss, pPoss, vels)) {
        registry.updateComponent<COMPONENT::proposed_position>(entityId,
            [deltaTime, &vel](COMPONENT::proposed_position &ppos)
            {
                ppos.x += vel.x * deltaTime;
                ppos.y += vel.y * deltaTime;
            }
        );
    }
}
