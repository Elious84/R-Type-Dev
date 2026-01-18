/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Global Key Bindings - Shared between UI and Scripts
*/

#ifndef INP_KEY_BINDINGS_HPP_
#define INP_KEY_BINDINGS_HPP_

#include <unordered_map>
#include <string>
#include <raylib.h>

namespace rtype {
    namespace engine {

        /**
         * @brief Global key bindings singleton
         *
         * Stores the current key bindings that can be modified by the UI
         * and read by Lua scripts.
         */
        class KeyBindings {
        public:
            static KeyBindings& getInstance() {
                static KeyBindings instance;
                return instance;
            }

            /**
             * @brief Get the key code for an action
             * @param action Action name (e.g., "up", "down", "left", "right", "fire")
             * @return Key code, or default if not set
             */
            int getKey(const std::string& action) const {
                auto it = _bindings.find(action);
                if (it != _bindings.end()) {
                    return it->second;
                }
                // Return defaults (correct raylib key codes)
                if (action == "up") return KEY_UP;      // 265
                if (action == "down") return KEY_DOWN;  // 264
                if (action == "left") return KEY_LEFT;  // 263
                if (action == "right") return KEY_RIGHT;// 262
                if (action == "fire") return KEY_SPACE; // 32
                return 0;
            }

            /**
             * @brief Set the key code for an action
             * @param action Action name
             * @param keyCode New key code
             */
            void setKey(const std::string& action, int keyCode) {
                _bindings[action] = keyCode;
            }

            /**
             * @brief Reset all bindings to defaults
             */
            void resetToDefaults() {
                _bindings.clear();
                _bindings["up"] = KEY_UP;      // 265
                _bindings["down"] = KEY_DOWN;  // 264
                _bindings["left"] = KEY_LEFT;  // 263
                _bindings["right"] = KEY_RIGHT;// 262
                _bindings["fire"] = KEY_SPACE; // 32
            }

        private:
            KeyBindings() {
                resetToDefaults();
            }

            std::unordered_map<std::string, int> _bindings;
        };

    } // namespace engine
} // namespace rtype

#endif /* !INP_KEY_BINDINGS_HPP_ */
