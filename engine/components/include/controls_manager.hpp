/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Controls Manager - Global controls saving/loading
*/

#ifndef CONTROLS_MANAGER_HPP_
#define CONTROLS_MANAGER_HPP_

#include <string>

namespace rtype {
    namespace engine {

        /**
         * @brief Global controls manager for saving/loading controls
         */
        class ControlsManager {
        public:
            /**
             * @brief Set the controls file path
             */
            static void setControlsFilePath(const std::string& path);

            /**
             * @brief Save current key bindings to controls file
             */
            static void saveControls();

        private:
            static std::string _controlsFilePath;
        };

    } // namespace engine
} // namespace rtype

#endif /* !CONTROLS_MANAGER_HPP_ */