/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Text Components
*/

#ifndef GRAPH_TEXT_HPP_
#define GRAPH_TEXT_HPP_

#include <raylib.h>
#include <string>

namespace rtype {
    namespace engine {
        namespace component {

            /**
             * @brief Text renderer component
             */
            struct text_renderer {
                std::string text;               ///< Text to display
                int fontSize{20};               ///< Font size
                Color color{WHITE};             ///< Text color
                Font font{GetFontDefault()};    ///< Font to use
                float spacing{1.0f};            ///< Character spacing

                /**
                 * @brief Default constructor
                 */
                text_renderer() = default;

                /**
                 * @brief Constructor with text
                 * @param txt Text to display
                 * @param size Font size
                 * @param col Text color
                 */
                text_renderer(const std::string& txt, int size = 20, Color col = WHITE)
                    : text(txt), fontSize(size), color(col) {}
            };

        } // namespace component
    } // namespace engine
} // namespace rtype

#endif /* !GRAPH_TEXT_HPP_ */
