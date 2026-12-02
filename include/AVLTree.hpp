#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "SearchTree.hpp"
#include "AVLNode.hpp"

class AVLTree : public SearchTree {
public:
    void insert(int key, int val, TreeMetrics& m) override;

    bool find(int key, int& out, TreeMetrics& m) const override;

    void inorder(int* out_buf, size_t cap) const override;

    void clear() noexcept override;

    ~AVLTree() override;

private:
    void insertRecursive(Node*& subRoot, int key, int val, bool& taller, TreeMetrics& m);

    void leftBalanceI(Node*& subRoot);
    void rightBalanceI(Node*& subRoot);
};

#endif