#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "SearchTree.hpp"

class AVLTree : public SearchTree {
public:
    void insert(int key, int val, TreeMetrics& m) override;

    bool find(int key, int& out, TreeMetrics& m) const override;

    void inorder(int* out_buf, size_t cap) const override;

    void clear() noexcept override;

    ~AVLTree() override;
};

#endif