/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** phx_colisions
*/

#include "../include/phx_colisions.hpp"

static void check_colision(COMPONENT::position &mPos,
    COMPONENT::rectangular_hitbox &mHitbox,
    COMPONENT::colision &mColision,
    COMPONENT::position &tPos,
    COMPONENT::rectangular_hitbox &tHitbox
)
{
    (void)mHitbox;
    (void)tHitbox;
    // mPos.x : mPos.y -> l top corner
    // mPos.x + mHitbox.width : mPos.y -> r top corner
    // mPos.x : mPos.y + mHitbox.height -> l bottom corner
    // mPos.x + mHitbox.width : mPos.y + mHitbox.height -> r bottom corner

    // if (mPos.x <= tPos.x && mPos.y )
    // (tPos.y >= mPos.y && tPos.y <= mPos.y)
    // (tPos.x >= mPos.x && tPos.x <= mPos.x)

    if (((tPos.y >= mPos.y && tPos.y <= mPos.y) && (tPos.x >= mPos.x && tPos.x <= mPos.x)) ||
    ((mPos.y >= tPos.y && mPos.y <= tPos.y) && (mPos.x >= tPos.x && mPos.x <= tPos.x))) {
        std::cout << "colision" << std::endl;
        mColision.xPlus = true;
    }
}

void rtype::engine::system::colision_system(rtype::engine::Registry &,
    rtype::engine::sparse_array<COMPONENT::position> &poss,
    rtype::engine::sparse_array<COMPONENT::rectangular_hitbox> &hbs,
    rtype::engine::sparse_array<COMPONENT::layer> &layers,
    rtype::engine::sparse_array<COMPONENT::mask> &masks,
    rtype::engine::sparse_array<COMPONENT::colision> &cols)
{
    for (auto &&tuple : containers::indexed_zipper(poss, hbs, masks, cols)) {
        size_t &mI = std::get<0>(tuple);
        COMPONENT::position &mPos = std::get<1>(tuple);
        COMPONENT::rectangular_hitbox &mHitbox = std::get<2>(tuple);
        COMPONENT::mask &mMask = std::get<3>(tuple);
        COMPONENT::colision &mCol = std::get<4>(tuple);

        // std::cout << "handling: " << mI << std::endl;

        for (auto &&[tI, tPos, tHitbox, tLayer] : containers::indexed_zipper(poss, hbs, layers)) {
            // Check if target layer is present in mask
            // std::cout << tI << std::endl;

            if (tI != mI &&
                std::find(mMask.layerIds.begin(), mMask.layerIds.end(), tLayer.layerId) != mMask.layerIds.end())
            {
                check_colision(mPos, mHitbox, mCol, tPos, tHitbox);
            }
        }
    }
        //     for (auto &&[pos2, hb2, layer2] : containers::zipper(poss, hbs, layers)) {
        // }
}
