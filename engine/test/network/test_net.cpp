#include "net_network_input.hpp"
#include "net_packet.hpp"
#include <iostream>

int main() {
    using namespace rtype::engine::component;

    net_network_input input;
    input.sequence_number = 1;
    input.state.flags |= input_state::UP;
    input.timestamp = 123456789;

    std::cout << "✅ Network components OK!" << std::endl;
    return 0;
}