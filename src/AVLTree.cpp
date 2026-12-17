#include "../include/AVLTree.hpp"

AVLTree::AVLTree()
{
    root = nullptr;
}

AVLTree::~AVLTree()
{
    clear();
}

void AVLTree::insert(int key, int val, TreeMetrics &m)
{
    (void)m;
    bool taller = false;

    insertRecursive(root, key, val, taller, m);
}

bool AVLTree::find(int key, int &out, TreeMetrics &m) const
{
    (void)m;
    Node *current = root;

    while (current != nullptr)
    {
        AVLNode *node = static_cast<AVLNode *>(current);

        if (key == node->key)
        {
            out = node->value;
            return true;
        }

        if (key < node->key)
            current = current->left;
        else
            current = current->right;
    }

    return false;
}

void AVLTree::inorder(int *out_buf, size_t cap) const
{
    if (out_buf == nullptr || cap == 0)
        return;

    size_t index = 0;

    inorderRecursive(root, out_buf, cap, index);
}

void AVLTree::clear() noexcept
{
    clearRecursive(root);

    root = nullptr;
}

void AVLTree::insertRecursive(Node *&subRoot, int key, int val, bool &taller, TreeMetrics &m)
{
    (void)m;
    if (subRoot == nullptr)
    {
        AVLNode *newNode = new AVLNode;

        newNode->key = key;
        newNode->value = val;
        newNode->balance = Balance::EQUAL;

        subRoot = newNode;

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
        insertRecursive(current->right, key, val, taller, m);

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
        break;
    }
}

void AVLTree::rightBalanceI(Node *&subRoot)
{
    if (subRoot == nullptr || subRoot->right == nullptr)
        return;

    AVLNode *root = static_cast<AVLNode *>(subRoot);
    AVLNode *right = static_cast<AVLNode *>(root->right);

    switch (right->balance)
    {
    case Balance::RIGHT_LONGER:
        // RR rotation
        root->balance = Balance::EQUAL;
        right->balance = Balance::EQUAL;

        leftRotate(subRoot);
        break;

    case Balance::LEFT_LONGER:
    {
        // RL rotation
        AVLNode *left = static_cast<AVLNode *>(right->left);

        switch (left->balance)
        {
        case Balance::LEFT_LONGER:
            root->balance = Balance::EQUAL;
            right->balance = Balance::RIGHT_LONGER;
            break;

        case Balance::EQUAL:
            root->balance = Balance::EQUAL;
            right->balance = Balance::EQUAL;
            break;

        case Balance::RIGHT_LONGER:
            root->balance = Balance::LEFT_LONGER;
            right->balance = Balance::EQUAL;
            break;
        }

        left->balance = Balance::EQUAL;

        rightRotate(root->right);
        leftRotate(subRoot);
        break;
    }

    case Balance::EQUAL:
        break;
    }
}

void AVLTree::rightRotate(Node *&subRoot)
{
    if (subRoot == nullptr || subRoot->left == nullptr)
        return;

    Node *left = subRoot->left;

    subRoot->left = left->right;
    left->right = subRoot;

    subRoot = left;
}

void AVLTree::leftRotate(Node *&subRoot)
{
    if (subRoot == nullptr || subRoot->right == nullptr)
        return;

    Node *right = subRoot->right;

    subRoot->right = right->left;
    right->left = subRoot;

    subRoot = right;
}

void AVLTree::inorderRecursive(Node *subRoot, int *out_buf, size_t cap, size_t &index) const
{
    if (subRoot == nullptr || index >= cap)
        return;

    // Traverse left subtree
    inorderRecursive(subRoot->left, out_buf, cap, index);

    // Visit current node
    if (index < cap)
    {
        AVLNode *current = static_cast<AVLNode *>(subRoot);
        out_buf[index++] = current->key;
    }

    // Traverse right subtree
    inorderRecursive(subRoot->right, out_buf, cap, index);
}

void AVLTree::clearRecursive(Node *subRoot) noexcept
{
    if (subRoot == nullptr)
        return;

    // Delete left subtree
    clearRecursive(subRoot->left);

    // Delete right subtree
    clearRecursive(subRoot->right);

    // Delete current node
    delete subRoot;
}