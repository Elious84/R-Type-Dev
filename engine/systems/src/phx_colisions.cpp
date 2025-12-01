/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** phx_colisions
*/

#include "../include/phx_colisions.hpp"

/**
 * @brief Determines if and from witch side the main entity (m) colides with the target entity (t).
 *
 * Uses AABB collision detection based on center differences and overlap
 * on each axis. Assumes axis-aligned rectangles (no rotation).
 *
 * @param mPos main entity position.
 * @param mHitbox main entity hitbox.
 * @param mColision main entity colision component.
 * @param tPos target entity position.
 * @param tHitbox target entity hitbox.
 */
static void check_colision(COMPONENT::position &mPos,
    COMPONENT::rectangular_hitbox &mHitbox,
    COMPONENT::colision &mColision,
    COMPONENT::position &tPos,
    COMPONENT::rectangular_hitbox &tHitbox
)
{
    // Calculate hitbox center
    float mCenterX = mPos.x + mHitbox.width * 0.5f;
    float mCenterY = mPos.y + mHitbox.height * 0.5f;
    float tCenterX = tPos.x + tHitbox.width * 0.5f;
    float tCenterY = tPos.y + tHitbox.height * 0.5f;

    // Calculate difference between centers
    float dx = mCenterX - tCenterX;
    float dy = mCenterY - tCenterY;

    // Calcuate combined half width of m and t
    float cHalfWidth  = (mHitbox.width + tHitbox.width) * 0.5f;
    float cHalfHeight = (mHitbox.height + tHitbox.height) * 0.5f;

    // Calcuate overlap
    float overlapX = cHalfWidth  - std::abs(dx);
    float overlapY = cHalfHeight - std::abs(dy);

    // Return if no colision detected
    if (overlapX <= 0 || overlapY <= 0)
        return;

    // Check colision side
    if (overlapX < overlapY) {
        if (dx > 0)
            mColision.xMinus = true;
        else
            mColision.xPlus = true;
    } else {
        if (dy > 0)
            mColision.yMinus = true;
        else
            mColision.yPlus = true;
    }
}

bool layers_mask_match(COMPONENT::layer &tLayer, COMPONENT::mask &mMask)
{
    for (const unsigned int &tLayerId: tLayer.layerIds)
        if (std::find(mMask.layerIds.begin(), mMask.layerIds.end(), tLayerId) != mMask.layerIds.end())
            return true;
    return false;
}

void rtype::engine::system::colision_system(const float &,
    rtype::engine::Registry &,
    rtype::engine::sparse_array<COMPONENT::position> &poss,
    rtype::engine::sparse_array<COMPONENT::rectangular_hitbox> &hbs,
    rtype::engine::sparse_array<COMPONENT::layer> &layers,
    rtype::engine::sparse_array<COMPONENT::mask> &masks,
    rtype::engine::sparse_array<COMPONENT::colision> &cols)
{
    for (auto &&tuple : rtype::IndexedZipper(poss, hbs, masks, cols)) {
        size_t &mI = std::get<0>(tuple);
        COMPONENT::position &mPos = std::get<1>(tuple);
        COMPONENT::rectangular_hitbox &mHitbox = std::get<2>(tuple);
        COMPONENT::mask &mMask = std::get<3>(tuple);
        COMPONENT::colision &mCol = std::get<4>(tuple);

        // Reset main entity colisions
        mCol.xMinus = false;
        mCol.xPlus = false;
        mCol.yMinus = false;
        mCol.yPlus = false;

        for (auto &&[tI, tPos, tHitbox, tLayer] : rtype::IndexedZipper(poss, hbs, layers)) {
            // Check if target layer is present in mask
            if (tI != mI && layers_mask_match(tLayer, mMask))
            {
                check_colision(mPos, mHitbox, mCol, tPos, tHitbox);
            }
        }
    }
}
