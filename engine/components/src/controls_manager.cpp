/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Controls Manager Implementation
*/

#include "controls_manager.hpp"
#include "inp_key_bindings.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <raylib.h>

namespace rtype {
    namespace engine {

        std::string ControlsManager::_controlsFilePath = "";

        void ControlsManager::setControlsFilePath(const std::string& path) {
            _controlsFilePath = path;
        }

        std::string getKeyNameForSave(int keyCode) {
            switch (keyCode) {
                case KEY_UP: return "UP";
                case KEY_DOWN: return "DOWN";
                case KEY_LEFT: return "LEFT";
                case KEY_RIGHT: return "RIGHT";
                case KEY_SPACE: return "SPACE";
                case KEY_ENTER: return "ENTER";
                case KEY_ESCAPE: return "ESC";
                case KEY_TAB: return "TAB";
                case KEY_P: return "P";
                case KEY_M: return "M";
                case KEY_A: return "A";
                case KEY_B: return "B";
                case KEY_C: return "C";
                case KEY_D: return "D";
                case KEY_E: return "E";
                case KEY_F: return "F";
                case KEY_G: return "G";
                case KEY_H: return "H";
                case KEY_I: return "I";
                case KEY_J: return "J";
                case KEY_K: return "K";
                case KEY_L: return "L";
                case KEY_N: return "N";
                case KEY_O: return "O";
                case KEY_Q: return "Q";
                case KEY_R: return "R";
                case KEY_S: return "S";
                case KEY_T: return "T";
                case KEY_U: return "U";
                case KEY_V: return "V";
                case KEY_W: return "W";
                case KEY_X: return "X";
                case KEY_Y: return "Y";
                case KEY_Z: return "Z";
                default: return "UNKNOWN";
            }
        }

        void ControlsManager::saveControls() {
            if (_controlsFilePath.empty()) {
                std::cerr << "CONTROLS: No controls file path set, cannot save" << std::endl;
                return;
            }

            auto& keyBindings = KeyBindings::getInstance();

            // Create the controls JSON structure
            nlohmann::json controlsData;
            controlsData["controls"]["pause"]["keyCode"] = keyBindings.getKey("pause");
            controlsData["controls"]["pause"]["key"] = getKeyNameForSave(keyBindings.getKey("pause"));

            controlsData["controls"]["up"]["keyCode"] = keyBindings.getKey("up");
            controlsData["controls"]["up"]["key"] = getKeyNameForSave(keyBindings.getKey("up"));

            controlsData["controls"]["down"]["keyCode"] = keyBindings.getKey("down");
            controlsData["controls"]["down"]["key"] = getKeyNameForSave(keyBindings.getKey("down"));

            controlsData["controls"]["left"]["keyCode"] = keyBindings.getKey("left");
            controlsData["controls"]["left"]["key"] = getKeyNameForSave(keyBindings.getKey("left"));

            controlsData["controls"]["right"]["keyCode"] = keyBindings.getKey("right");
            controlsData["controls"]["right"]["key"] = getKeyNameForSave(keyBindings.getKey("right"));

            controlsData["controls"]["shoot"]["keyCode"] = keyBindings.getKey("fire");
            controlsData["controls"]["shoot"]["key"] = getKeyNameForSave(keyBindings.getKey("fire"));

            // Write to file
            std::ofstream controlsFile(_controlsFilePath);
            if (!controlsFile.is_open()) {
                std::cerr << "CONTROLS: Cannot open controls file for writing: " << _controlsFilePath << std::endl;
                return;
            }

            controlsFile << controlsData.dump(4) << std::endl;
            controlsFile.close();

            std::cout << "CONTROLS: Controls saved to " << _controlsFilePath << std::endl;
        }

    } // namespace engine
} // namespace rtype