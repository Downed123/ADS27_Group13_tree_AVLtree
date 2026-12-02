#ifndef AVLNODE_H
#define AVLNODE_H

#include "Node.hpp"
#include <cstdint>

enum class Balance : uint8_t {
    EQUAL        = 0b00,
    LEFT_LONGER  = 0b01,
    RIGHT_LONGER = 0b10
};

struct AVLNode : Node {
    Balance balance {Balance::EQUAL};
};

#endif
