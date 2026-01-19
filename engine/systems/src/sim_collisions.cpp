/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_collisions
*/

#include "../include/sim_collisions.hpp"
#include <cmath>

/**
 * @brief Computes the normalized entry and exit times of a moving rectangular hitbox
 *        against a target hitbox along both x and y axes.
 *
 * @param movement The movement vector of the moving object.
 * @param mPos Position of the moving object.
 * @param mHitbox Hitbox of the moving object.
 * @param tPos Position of the target object.
 * @param tHitbox Hitbox of the target object.
 * @param entry Output parameter to store the entry times along x and y.
 * @param exit Output parameter to store the exit times along x and y.
 */
static void compute_entry_exit(
    const rtype::vec2f &movement,
    const COMPONENT::position &mPos,
    const COMPONENT::rectangular_hitbox &mHitbox,
    const COMPONENT::position &tPos,
    const COMPONENT::rectangular_hitbox &tHitbox,
    rtype::vec2f &entry,
    rtype::vec2f &exit
)
{
    rtype::vec2f invEntry;
    rtype::vec2f invExit;

    // Handle x axis
    if (movement.x > 0.0f) {
        invEntry.x = tPos.x - (mPos.x + mHitbox.width);
        invExit.x  = (tPos.x + tHitbox.width) - mPos.x;
    } else {
        invEntry.x = (tPos.x + tHitbox.width) - mPos.x;
        invExit.x  = tPos.x - (mPos.x + mHitbox.width);
    }
    // Handle y axis
    if (movement.y > 0.0f) {
        invEntry.y = tPos.y - (mPos.y + mHitbox.height);
        invExit.y  = (tPos.y + tHitbox.height) - mPos.y;
    } else {
        invEntry.y = (tPos.y + tHitbox.height) - mPos.y;
        invExit.y  = tPos.y - (mPos.y + mHitbox.height);
    }
    entry = {(movement.x == 0.0f) ? -INFINITY : invEntry.x / movement.x,
        (movement.y == 0.0f) ? -INFINITY : invEntry.y / movement.y};
    exit = {(movement.x == 0.0f) ?  INFINITY : invExit.x  / movement.x,
        (movement.y == 0.0f) ?  INFINITY : invExit.y  / movement.y
    };
}

/**
 * @brief Determines if a moving hitbox overlaps a target hitbox at the given entry times.
 *
 * @param mPos Position of the moving object.
 * @param mHitbox Hitbox of the moving object.
 * @param tPos Position of the target object.
 * @param tHitbox Hitbox of the target object.
 * @param entry Normalized entry times along x and y axes.
 * @return true if there is an overlap, false otherwise.
 */
static bool overlap(const COMPONENT::position &mPos,
    const COMPONENT::rectangular_hitbox &mHitbox,
    const COMPONENT::position &tPos,
    const COMPONENT::rectangular_hitbox &tHitbox,
    const rtype::vec2f &entry
)
{
    bool overlapX = mPos.x < tPos.x + tHitbox.width &&
        mPos.x + mHitbox.width > tPos.x;
    bool overlapY = mPos.y < tPos.y + tHitbox.height &&
        mPos.y + mHitbox.height > tPos.y;
    bool collideX = entry.x > entry.y;

    if (collideX && !overlapY) // Exit if no overlap in y
        return false;
    if (!collideX && !overlapX) // Exit if no overlap in x
        return false;
    return true;
}

/**
 * @brief Handles collision detection and pushes player when wall collides.
 *
 * @param registry Registry containing components.
 * @param mId ID of the moving object (player).
 * @param mPos Current position of the moving object.
 * @param mPPos Proposed position of the moving object.
 * @param mHitbox Hitbox of the moving object.
 * @param tPPos Proposed position of the target (wall).
 * @param tHitbox Hitbox of the target object.
 * @param mCollision Collision component of the moving object to update.
 *
 * @return true A collision occured
 * @return false No collisions occured
 */
static bool handle_collisions_sweep(rtype::engine::Registry &registry,
    const size_t &mId,
    const size_t &tId,
    const COMPONENT::position &mPos,
    const COMPONENT::proposed_position &mPPos,
    const COMPONENT::rectangular_hitbox &mHitbox,
    const COMPONENT::proposed_position &tPPos,
    const COMPONENT::rectangular_hitbox &tHitbox,
    COMPONENT::collision &mCollision
)
{
    rtype::vec2f movement{mPPos.x - mPos.x, mPPos.y - mPos.y};
    rtype::vec2f entry;
    rtype::vec2f exit;
    float entryTime;
    float exitTime;

    // Check for AABB overlap: wall's proposed position vs player's current position
    // This handles walls moving into stationary players
    bool overlapX = mPos.x < tPPos.x + tHitbox.width && mPos.x + mHitbox.width > tPPos.x;
    bool overlapY = mPos.y < tPPos.y + tHitbox.height && mPos.y + mHitbox.height > tPPos.y;

    if (overlapX && overlapY) {
        // Check if either entity is a trigger (no physical blocking)
        bool isTrigger = registry.getComponent<COMPONENT::trigger>(mId).has_value() ||
                         registry.getComponent<COMPONENT::trigger>(tId).has_value();

        // Check if the moving entity has static_body (cannot be pushed)
        bool isStaticBody = registry.getComponent<COMPONENT::static_body>(mId).has_value();

        // There's an overlap - push the player out of the wall (unless trigger or static)
        // Calculate penetration depths from each side
        float leftPen = (tPPos.x + tHitbox.width) - mPos.x;    // wall's right edge to player's left
        float rightPen = (mPos.x + mHitbox.width) - tPPos.x;   // player's right edge to wall's left
        float topPen = (tPPos.y + tHitbox.height) - mPos.y;    // wall's bottom to player's top
        float bottomPen = (mPos.y + mHitbox.height) - tPPos.y; // player's bottom to wall's top

        float minPenX = std::min(leftPen, rightPen);
        float minPenY = std::min(topPen, bottomPen);

        // For trigger entities, only publish event without affecting physics
        // Don't set toi or collision direction - allow full pass-through
        if (isTrigger) {
            registry.getLetterBox().publish<rtype::engine::event::collision>({mId, tId});
            // Only set entityId for scripts to detect collision, but keep toi=1 for no physics response
            registry.updateComponent<COMPONENT::collision>(mId,
                [tId](COMPONENT::collision &col) {
                    col.entityId = tId;
                    // Keep toi = 1 and x/y = 0 so physics doesn't cancel movement
                    return true;
                });
            return true;
        }

        // For static bodies, publish event but don't push - entity cannot be moved
        if (isStaticBody) {
            registry.getLetterBox().publish<rtype::engine::event::collision>({mId, tId});
            registry.updateComponent<COMPONENT::collision>(mId,
                [tId](COMPONENT::collision &col) {
                    col.entityId = tId;
                    return true;
                });
            return true;
        }

        // Push player out in the direction of minimum penetration
        if (minPenX < minPenY) {
            // Push horizontally
            float pushX = (leftPen < rightPen) ? leftPen : -rightPen;
            float newX = mPos.x + pushX;
            // Update both position and proposed_position to ensure push persists
            registry.updateComponent<COMPONENT::position>(mId,
                [newX](COMPONENT::position &pos) {
                    pos.x = newX;
                    return true;
                });
            registry.updateComponent<COMPONENT::proposed_position>(mId,
                [newX](COMPONENT::proposed_position &ppos) {
                    ppos.x = newX;
                    return true;
                });
            registry.updateComponent<COMPONENT::collision>(mId,
                [leftPen, rightPen, tId](COMPONENT::collision &col) {
                    col.entityId = tId;
                    col.x = (leftPen < rightPen) ? 1.0f : -1.0f;
                    col.y = 0.0f;
                    col.toi = 0.0f;
                    return true;
                });
        } else {
            // Push vertically
            float pushY = (topPen < bottomPen) ? topPen : -bottomPen;
            float newY = mPos.y + pushY;
            // Update both position and proposed_position to ensure push persists
            registry.updateComponent<COMPONENT::position>(mId,
                [newY](COMPONENT::position &pos) {
                    pos.y = newY;
                    return true;
                });
            registry.updateComponent<COMPONENT::proposed_position>(mId,
                [newY](COMPONENT::proposed_position &ppos) {
                    ppos.y = newY;
                    return true;
                });
            registry.updateComponent<COMPONENT::collision>(mId,
                [topPen, bottomPen, tId](COMPONENT::collision &col) {
                    col.entityId = tId;
                    col.x = 0.0f;
                    col.y = (topPen < bottomPen) ? 1.0f : -1.0f;
                    col.toi = 0.0f;
                    return true;
                });
        }
        mCollision.toi = 0.0f;
        return true;
    }

    // Original sweep-based collision for moving player
    if (movement.x == 0.0f && movement.y == 0.0f)
        return false;

    // Check if the moving entity has static_body (cannot be pushed) - skip physics response
    bool isStaticBodySweep = registry.getComponent<COMPONENT::static_body>(mId).has_value();
    bool isTriggerSweep = registry.getComponent<COMPONENT::trigger>(mId).has_value() ||
                          registry.getComponent<COMPONENT::trigger>(tId).has_value();

    // Use target's proposed position for sweep check
    COMPONENT::position targetPos{tPPos.x, tPPos.y};
    compute_entry_exit(movement, mPos, mHitbox, targetPos, tHitbox, entry, exit);
    entryTime = std::max(entry.x, entry.y);
    exitTime  = std::min(exit.x,  exit.y);
    if (entryTime > exitTime || entryTime < 0.0f || entryTime > 1.0f)
        return false;
    // Check overlap
    if (!overlap(mPos, mHitbox, targetPos, tHitbox, entry))
        return false;

    // For static bodies or triggers, only publish event, don't set collision physics data
    if (isStaticBodySweep || isTriggerSweep) {
        registry.getLetterBox().publish<rtype::engine::event::collision>({mId, tId});
        registry.updateComponent<COMPONENT::collision>(mId,
            [tId](COMPONENT::collision &col) {
                col.entityId = tId;
                // Keep toi = 1 and x/y = 0 so physics doesn't affect this entity
                return true;
            });
        return true;
    }

    // Set collisions
    if (entryTime < mCollision.toi) {
        registry.getLetterBox().publish<rtype::engine::event::collision>({mId, tId});
        registry.updateComponent<COMPONENT::collision>(mId,
            [entryTime, tId](COMPONENT::collision &mCollision)
            {
                mCollision.entityId = tId;
                mCollision.toi = entryTime;
                return true;
            }
        ); // Set Time Of Impact (toi) and target entity ID
        // Set collision direction
        if (entry.x > entry.y) {
            registry.updateComponent<COMPONENT::collision>(mId,
                [movement](COMPONENT::collision &mCollision)
                {
                    mCollision.x = (movement.x > 0) ? -1.0f : 1.0f;
                    mCollision.y = 0.0f;
                    return true;
                }
            );
        } else {
            registry.updateComponent<COMPONENT::collision>(mId,
                [movement](COMPONENT::collision &mCollision)
                {
                    mCollision.x = 0.0f;
                    mCollision.y = (movement.y > 0) ? -1.0f : 1.0f;
                    return true;
                }
            );
        }
        return true;
    }
    return false;
}

/**
 * @brief Checks if a target layer matches any layer in a mask.
 *
 * @param tLayer Target layer containing layer IDs.
 * @param mMask Mask containing allowed layer IDs.
 * @return true if at least one layer ID matches, false otherwise.
 */
static bool layers_mask_match(const COMPONENT::layer &tLayer, const COMPONENT::mask &mMask)
{
    for (const unsigned int &tLayerId: tLayer.layerIds)
        if (std::find(mMask.layerIds.begin(), mMask.layerIds.end(), tLayerId) != mMask.layerIds.end())
            return true;
    return false;
}

void rtype::engine::system::collision_system(const float &,
    rtype::engine::Registry &registry,
    const rtype::utils::hybrid_array<COMPONENT::position> &poss,
    const rtype::utils::hybrid_array<COMPONENT::proposed_position> &pPoss,
    const rtype::utils::hybrid_array<COMPONENT::rectangular_hitbox> &hbs,
    const rtype::utils::hybrid_array<COMPONENT::layer> &layers,
    const rtype::utils::hybrid_array<COMPONENT::mask> &masks,
    rtype::utils::hybrid_array<COMPONENT::collision> &cols)
{
    for (auto &&[mI, mPos, mPPos, mHitbox, mMask, mCol] : rtype::IndexedZipper(poss, pPoss, hbs, masks, cols)) {
        // Reset main entity collisions
        if (mCol.x != 0 || mCol.y != 0 || mCol.toi != 1 || mCol.entityId != 0) {
            registry.updateComponent<COMPONENT::collision>(mI,
                [](COMPONENT::collision &mCol)
                {
                    mCol.entityId = 0;
                    mCol.x = 0;
                    mCol.y = 0;
                    mCol.toi = 1;
                    return true;
                }
            );
        }
        for (auto &&[tI, tPPos, tHitbox, tLayer] : rtype::IndexedZipper(pPoss, hbs, layers)) {
            // Check if target layer is present in mask
            if (tI != mI && layers_mask_match(tLayer, mMask))
            {
                handle_collisions_sweep(registry, mI, tI, mPos, mPPos, mHitbox, tPPos, tHitbox, mCol);
            }
        }
    }
}

/**
 * @brief Handles circle-circle collision detection and response.
 *
 * @param registry Registry containing components.
 * @param mId ID of the moving object.
 * @param tId ID of the target object.
 * @param mPos Current position of the moving object (center of circle).
 * @param mPPos Proposed position of the moving object.
 * @param mRadius Radius of the moving object's hitbox.
 * @param tPPos Proposed position of the target object.
 * @param tRadius Radius of the target object's hitbox.
 * @param mCollision Collision component of the moving object to update.
 */
static void handle_circular_collision(rtype::engine::Registry &registry,
    const size_t &mId,
    const size_t &tId,
    const COMPONENT::position &mPos,
    const COMPONENT::proposed_position &mPPos,
    const unsigned int mRadius,
    const COMPONENT::proposed_position &tPPos,
    const unsigned int tRadius,
    COMPONENT::collision &mCollision
)
{
    // Calculate centers (position is top-left, so center = pos + radius)
    float mCenterX = mPPos.x + mRadius;
    float mCenterY = mPPos.y + mRadius;
    float tCenterX = tPPos.x + tRadius;
    float tCenterY = tPPos.y + tRadius;

    // Calculate distance between centers
    float dx = tCenterX - mCenterX;
    float dy = tCenterY - mCenterY;
    float distSquared = dx * dx + dy * dy;
    float minDist = static_cast<float>(mRadius + tRadius);
    float minDistSquared = minDist * minDist;

    // Check if circles are overlapping at proposed positions
    if (distSquared < minDistSquared) {
        // Check if either entity is a trigger or static body
        bool isTrigger = registry.getComponent<COMPONENT::trigger>(mId).has_value() ||
                         registry.getComponent<COMPONENT::trigger>(tId).has_value();
        bool isStaticBody = registry.getComponent<COMPONENT::static_body>(mId).has_value();

        // For triggers or static bodies, only publish event without physics response
        if (isTrigger || isStaticBody) {
            registry.getLetterBox().publish<rtype::engine::event::collision>({mId, tId});
            registry.updateComponent<COMPONENT::collision>(mId,
                [tId](COMPONENT::collision &col) {
                    col.entityId = tId;
                    return true;
                });
            return;
        }

        // Collision detected - calculate collision normal
        float dist = std::sqrt(distSquared);
        float nx = (dist > 0.0001f) ? dx / dist : 1.0f;
        float ny = (dist > 0.0001f) ? dy / dist : 0.0f;

        // Calculate penetration depth
        float penetration = minDist - dist;

        // Calculate time of impact (approximate)
        float movementX = mPPos.x - mPos.x;
        float movementY = mPPos.y - mPos.y;
        float movementLen = std::sqrt(movementX * movementX + movementY * movementY);
        float toi = (movementLen > 0.0001f) ? std::max(0.0f, 1.0f - (penetration / movementLen)) : 0.0f;

        if (toi < mCollision.toi) {
            registry.getLetterBox().publish<rtype::engine::event::collision>({mId, tId});
            // Update collision component with collision info
            registry.updateComponent<COMPONENT::collision>(mId,
                [nx, ny, toi](COMPONENT::collision &col) {
                    col.x = -nx;  // Normal points away from target
                    col.y = -ny;
                    col.toi = toi;
                    return true;
                }
            );

            // Push entity out of collision
            float pushX = -nx * penetration * 0.5f;
            float pushY = -ny * penetration * 0.5f;
            float newX = mPos.x + (mPPos.x - mPos.x) * toi + pushX;
            float newY = mPos.y + (mPPos.y - mPos.y) * toi + pushY;

            registry.updateComponent<COMPONENT::proposed_position>(mId,
                [newX, newY](COMPONENT::proposed_position &ppos) {
                    ppos.x = newX;
                    ppos.y = newY;
                    return true;
                }
            );
        }
    }
}

void rtype::engine::system::circular_collision_system(const float &,
    rtype::engine::Registry &registry,
    const rtype::utils::hybrid_array<COMPONENT::position> &poss,
    const rtype::utils::hybrid_array<COMPONENT::proposed_position> &pPoss,
    const rtype::utils::hybrid_array<COMPONENT::circular_hitbox> &hbs,
    const rtype::utils::hybrid_array<COMPONENT::layer> &layers,
    const rtype::utils::hybrid_array<COMPONENT::mask> &masks,
    rtype::utils::hybrid_array<COMPONENT::collision> &cols)
{
    for (auto &&[mI, mPos, mPPos, mHitbox, mMask, mCol] : rtype::IndexedZipper(poss, pPoss, hbs, masks, cols)) {
        // Reset collision component
        if (mCol.x != 0 || mCol.y != 0 || mCol.toi != 1) {
            registry.updateComponent<COMPONENT::collision>(mI,
                [](COMPONENT::collision &col) {
                    col.x = 0;
                    col.y = 0;
                    col.toi = 1;
                    return true;
                }
            );
        }

        // Check against all other circular entities
        for (auto &&[tI, tPPos, tHitbox, tLayer] : rtype::IndexedZipper(pPoss, hbs, layers)) {
            if (tI != mI && layers_mask_match(tLayer, mMask)) {
                handle_circular_collision(registry, mI, tI, mPos, mPPos, mHitbox.radius,
                    tPPos, tHitbox.radius, mCol);
            }
        }
    }
}
