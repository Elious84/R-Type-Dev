/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Text Components
**
** ECS ARCHITECTURE NOTES:
** =======================
** Text components now use FontHandle instead of storing Font directly.
** This allows font sharing across all text entities.
*/

#ifndef GRAPH_TEXT_HPP_
#define GRAPH_TEXT_HPP_

#include <raylib.h>
#include <string>
#include "ResourceHandles.hpp"

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Text renderer component
             *
             * Uses FontHandle to reference fonts in ResourceManager.
             * If fontHandle is invalid, the render system should use
             * ResourceManager::getDefaultFont().
             */
            struct text_renderer {
                std::string text;                    ///< Text to display
                resource::FontHandle fontHandle{};   ///< Handle to font (0 = use default)
                int fontSize{20};                    ///< Font size
                Color color{WHITE};                  ///< Text color
                float spacing{1.0f};                 ///< Character spacing

                /**
                 * @brief Default constructor
                 */
                text_renderer() = default;

                /**
                 * @brief Constructor with text only (uses default font)
                 * @param txt Text to display
                 * @param size Font size
                 * @param col Text color
                 */
                text_renderer(const std::string& txt, int size = 20, Color col = WHITE)
                    : text(txt), fontSize(size), color(col) {}

                /**
                 * @brief Constructor with custom font
                 * @param txt Text to display
                 * @param font Font handle from ResourceManager
                 * @param size Font size
                 * @param col Text color
                 */
                text_renderer(const std::string& txt, resource::FontHandle font,
                             int size = 20, Color col = WHITE)
                    : text(txt), fontHandle(font), fontSize(size), color(col) {}

                // Default copy/move are fine - pure data
                text_renderer(const text_renderer&) = default;
                text_renderer& operator=(const text_renderer&) = default;
                text_renderer(text_renderer&&) = default;
                text_renderer& operator=(text_renderer&&) = default;
                ~text_renderer() = default;
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_TEXT_HPP_ */
