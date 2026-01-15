/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Utils
*/

#include "Registry.hpp"

uint32_t rtype::engine::Registry::getGlobalVersion() const {
    return this->_globalCompVersion;
}

rtype::engine::LetterBox &rtype::engine::Registry::getLetterBox() {
    return this->_letterBox;
}
