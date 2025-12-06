/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** sim_layer
*/

#ifndef PHX_LAYER_HPP_
#define PHX_LAYER_HPP_

#include <list>

namespace rtype {
    namespace engine {
        namespace component {
            /**
             * @brief Layer component
             *
             */
            struct layer {
                /**
                 * @brief list of layer Identification numbers
                 *
                 */
                std::list<unsigned int> layerIds;
            };
        }
    }
}

#endif /* !PHX_LAYER_HPP_ */
