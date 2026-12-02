#include "AVLTree.hpp"

AVLTree::AVLTree()
{
}

AVLTree::~AVLTree()
{
    clear();
}

void AVLTree::insert(int key, int val, TreeMetrics &m)
{
    bool taller = false;

    insertRecursive(root, key, val, taller, m);
}

bool AVLTree::find(int key, int &out, TreeMetrics &m) const
{
    // TODO: Implement search
    return false;
}

void AVLTree::inorder(int *out_buf, size_t cap) const
{
    // TODO: Implement inorder traversal
}

void AVLTree::clear() noexcept
{
    // TODO: Implement node deletion
}

void AVLTree::insertRecursive(Node *&subRoot, int key, int val, bool &taller, TreeMetrics &m)
{
    // Insertion position found
    if (subRoot == nullptr)
    {
        subRoot = new AVLNode;

        subRoot->key = key;
        subRoot->value = val;

        taller = true;
        return;
    }

    // Access the AVL-specific node
    AVLNode *current = static_cast<AVLNode *>(subRoot);

    if (key == current->key)
    {
        taller = false;
        return;
    }

    if (key < current->key)
    {

        // Insert into left subtree
        insertRecursive(current->left, key, val, taller, m);

        if (taller)
        {
            switch (current->balance)
            {

            case Balance::LEFT_LONGER:
                leftBalanceI(subRoot);
                taller = false;
                break;

            case Balance::EQUAL:
                current->balance = Balance::LEFT_LONGER;
                taller = true;
                break;

            case Balance::RIGHT_LONGER:
                current->balance = Balance::EQUAL;
                taller = false;
                break;
            }
        }
    }
    else
    {

        // Insert into right subtree
        insertRecursive(
            current->right, key, val, taller, m);

        if (taller)
        {
            switch (current->balance)
            {

            case Balance::LEFT_LONGER:
                current->balance = Balance::EQUAL;
                taller = false;
                break;

            case Balance::EQUAL:
                current->balance = Balance::RIGHT_LONGER;
                taller = true;
                break;

            case Balance::RIGHT_LONGER:
                rightBalanceI(subRoot);
                taller = false;
                break;
            }
        }
    }
}

void AVLTree::leftBalanceI(Node *&subRoot)
{
    if (subRoot == nullptr || subRoot->left == nullptr)
        return;

    AVLNode *root = static_cast<AVLNode *>(subRoot);
    AVLNode *left = static_cast<AVLNode *>(root->left);

    switch (left->balance)
    {
    case Balance::LEFT_LONGER:
        root->balance = Balance::EQUAL;
        left->balance = Balance::EQUAL;

        rightRotate(subRoot);
        break;

    case Balance::RIGHT_LONGER:
    {
        AVLNode *right = static_cast<AVLNode *>(left->right);

        switch (right->balance)
        {
        case Balance::LEFT_LONGER:
            root->balance = Balance::RIGHT_LONGER;
            left->balance = Balance::EQUAL;
            break;

        case Balance::EQUAL:
            root->balance = Balance::EQUAL;
            left->balance = Balance::EQUAL;
            break;

        case Balance::RIGHT_LONGER:
            root->balance = Balance::EQUAL;
            left->balance = Balance::LEFT_LONGER;
            break;
        }

        right->balance = Balance::EQUAL;

        leftRotate(root->left);
        rightRotate(subRoot);
        break;
    }

    case Balance::EQUAL:
        // Not expected during normal AVL insertion.
        break;
    }
}