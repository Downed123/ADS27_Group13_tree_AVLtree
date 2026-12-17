#ifndef NODE_H
#define NODE_H

struct Node {
    int key;
    int value;

    Node* left {nullptr};
    Node* right {nullptr};
    Node* parent {nullptr};

    virtual ~Node() = default;
};

#endif