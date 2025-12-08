/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Main
*/

#ifndef MAIN_HPP_
#define MAIN_HPP_

#include "GameEngine.hpp"

typedef struct args_s {
    rtype::engine::GameEngine::EngineType type;
    std::string configFilePath;
    std::string serverIP;
    unsigned short port;
} args_t;

#endif /* !MAIN_HPP_ */
