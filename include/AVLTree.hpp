#ifndef AVL_TREE_H
#define AVL_TREE_H

#include "SearchTree.hpp"
#include "AVLNode.hpp"

class AVLTree : public SearchTree
{
public:
    void insert(int key, int val, TreeMetrics &m) override;

    bool find(int key, int &out, TreeMetrics &m) const override;

    void inorder(int *out_buf, size_t cap) const override;

    void clear() noexcept override;

    AVLTree();

    ~AVLTree() override;

private:
    void insertRecursive(Node *&subRoot, int key, int val, bool &taller, TreeMetrics &m, size_t depth);

    // Restores AVL balance when one subtree becomes too tall
    void leftBalanceI(Node *&subRoot, TreeMetrics &m);
    void rightBalanceI(Node *&subRoot, TreeMetrics &m);

    void rightRotate(Node *&subRoot, TreeMetrics &m);
    void leftRotate(Node *&subRoot, TreeMetrics &m);

    void inorderRecursive(Node *subRoot, int *out_buf, size_t cap, size_t &index) const;

    void clearRecursive(Node *subRoot) noexcept;
};

#endif