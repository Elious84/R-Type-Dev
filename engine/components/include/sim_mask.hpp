/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_mask
*/

#ifndef PHX_MASK_HPP_
#define PHX_MASK_HPP_

#include <list>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Mask component
             *
             */
            struct mask {
                /**
                 * @brief list of layer ids
                 *
                 */
                std::list<unsigned int> layerIds;
            };
        }
    }
}

#endif /* !PHX_MASK_HPP_ */
