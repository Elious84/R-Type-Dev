/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** utl_script
*/

#ifndef UTL_SCRIPT_HPP_
#define UTL_SCRIPT_HPP_

#include <string>

namespace rtype::engine::component {
    /**
     * @brief Script component
     * 
     */
    struct script {
        /**
         * @brief script file path
         * 
         */
        std::string filePath;
    };
}

#endif /* !UTL_SCRIPT_HPP_ */
