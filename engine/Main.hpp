/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#ifndef MAIN_HPP_
#define MAIN_HPP_

#include "GameEngine.hpp"

struct args_t {
    rtype::engine::GameEngine::EngineMode type;
    std::string configFilePath;
    std::string serverIP;
    unsigned short port;
};

#endif /* !MAIN_HPP_ */
