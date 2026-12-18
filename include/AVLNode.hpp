#ifndef AVLNODE_H
#define AVLNODE_H

#include "Node.hpp"
#include <cstdint>

/*
The original paper represents the balance factor using 2 bits.
Although uint8_t occupies 8 bits, only 2 bits are used to encode
the three possible balance states, leaving the remaining 6 bits unused.
We chose this approach to stay close to the paper's representation
while keeping the implementation simple.
 */
enum class Balance : uint8_t {
    EQUAL        = 0b00,
    LEFT_LONGER  = 0b01,
    RIGHT_LONGER = 0b10
};

struct AVLNode : Node {
    Balance balance {Balance::EQUAL};
};

#endif
