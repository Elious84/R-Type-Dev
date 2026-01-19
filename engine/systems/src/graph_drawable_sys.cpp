/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable Rendering System
*/

#include "graph_drawable_sys.hpp"

void rtype::engine::system::drawable_render_system(
    const float &,
    rtype::engine::Registry& registry,
    rtype::utils::hybrid_array<rtype::engine::component::position>& positions,
    rtype::utils::hybrid_array<rtype::engine::component::drawable>& drawables
) {
    // Get layer components for sorting
    auto& layers = registry.getComponents<rtype::engine::component::layer>();

    // Collect drawable entities with their layer for sorting
    struct DrawableItem {
        size_t entityId;
        int layerValue;
    };
    std::vector<DrawableItem> renderQueue;

    for (size_t i = 0; i < positions.size() && i < drawables.size(); i++) {
        auto& pos = positions[i];
        auto& drawable = drawables[i];

        if (pos && drawable) {
            // Get layer value (use first layer ID, or default to high value)
            int layerValue = 1000; // Default: render on top if no layer
            if (i < layers.size() && layers[i]) {
                auto& layerIds = layers[i]->layerIds;
                if (!layerIds.empty()) {
                    layerValue = static_cast<int>(layerIds.front());
                }
            }
            renderQueue.push_back({i, layerValue});
        }
    }

    // Sort by layer (lower layer = drawn first = behind)
    std::sort(renderQueue.begin(), renderQueue.end(),
        [](const DrawableItem& a, const DrawableItem& b) {
            return a.layerValue < b.layerValue;
        });

    // Render in sorted order
    for (const auto& item : renderQueue) {
        auto& pos = positions[item.entityId];
        auto& drawable = drawables[item.entityId];

        if (pos && drawable) {
            DrawRectangle(
                static_cast<int>(pos->x),
                static_cast<int>(pos->y),
                static_cast<int>(drawable->width),
                static_cast<int>(drawable->height),
                drawable->color
            );
        }
    }
}

void rtype::engine::system::position_shape_render_system(
    const float &,
    rtype::engine::Registry&,
    rtype::utils::hybrid_array<rtype::engine::component::position>& positions,
    rtype::utils::hybrid_array<rtype::engine::component::shape_renderer>& shapes
) {
    using ShapeType = rtype::engine::component::shape_renderer::ShapeType;

    for (size_t i = 0; i < positions.size() && i < shapes.size(); i++) {
        auto& pos = positions[i];
        auto& shape = shapes[i];

        if (!pos || !shape) continue;

        switch (shape->type) {
            case ShapeType::RECTANGLE: {
                Rectangle rect = {
                    pos->x,
                    pos->y,
                    shape->size.x,
                    shape->size.y
                };
                if (shape->filled) {
                    DrawRectangleRec(rect, shape->color);
                } else {
                    DrawRectangleLinesEx(rect, shape->thickness, shape->color);
                }
                break;
            }
            case ShapeType::CIRCLE: {
                // Position is top-left corner, so center = pos + radius
                Vector2 center = {pos->x + shape->size.x, pos->y + shape->size.x};
                if (shape->filled) {
                    DrawCircleV(center, shape->size.x, shape->color);
                } else {
                    DrawCircleLinesV(center, shape->size.x, shape->color);
                }
                break;
            }
            case ShapeType::LINE: {
                Vector2 start = {pos->x, pos->y};
                Vector2 end = {pos->x + shape->size.x, pos->y + shape->size.y};
                DrawLineEx(start, end, shape->thickness, shape->color);
                break;
            }
            case ShapeType::TRIANGLE: {
                Vector2 p1 = {pos->x + shape->size.x / 2, pos->y};
                Vector2 p2 = {pos->x, pos->y + shape->size.y};
                Vector2 p3 = {pos->x + shape->size.x, pos->y + shape->size.y};
                if (shape->filled) {
                    DrawTriangle(p1, p3, p2, shape->color);
                } else {
                    DrawTriangleLines(p1, p3, p2, shape->color);
                }
                break;
            }
        }
    }
}
