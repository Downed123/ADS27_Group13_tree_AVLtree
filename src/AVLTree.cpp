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
    // Tracks whether insertion increased the height of the current subtree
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
    // Base case: create a new node when an empty subtree is reached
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

    AVLNode *current = static_cast<AVLNode *>(subRoot);

    if (key == current->key)
    {
        taller = false;
        return;
    }

    if (key < current->key)
    {
        // Recursively insert into the left subtree
        insertRecursive(current->left, key, val, taller, m);

        // Update the balance factor based on the change in left subtree height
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
        // Recursively insert into the right subtree
        insertRecursive(current->right, key, val, taller, m);

        // Update the balance factor based on the change in right subtree height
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

// Handles a left-heavy imbalance using either
// a single right rotation (LL case) or a double left-right rotation (LR case)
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

        // Determine the new balance factors of the two outer nodes
        // based on the middle node's current balance factor.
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

// Handles a right-heavy imbalance using either
// a single left rotation (RR case) or a double right-left rotation (RL case)
void AVLTree::rightBalanceI(Node *&subRoot)
{
    if (subRoot == nullptr || subRoot->right == nullptr)
        return;

    AVLNode *root = static_cast<AVLNode *>(subRoot);
    AVLNode *right = static_cast<AVLNode *>(root->right);

    switch (right->balance)
    {
    case Balance::RIGHT_LONGER:
        root->balance = Balance::EQUAL;
        right->balance = Balance::EQUAL;

        leftRotate(subRoot);
        break;

    case Balance::LEFT_LONGER:
    {
        AVLNode *left = static_cast<AVLNode *>(right->left);

        // Determine the new balance factors of the two outer nodes
        // based on the middle node's current balance factor.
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

// Performs a right rotation, making the left child the new subtree root
void AVLTree::rightRotate(Node *&subRoot)
{
    if (subRoot == nullptr || subRoot->left == nullptr)
        return;

    Node *left = subRoot->left;

    subRoot->left = left->right;
    left->right = subRoot;

    subRoot = left;
}

// Performs a left rotation, making the right child the new subtree root.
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

    inorderRecursive(subRoot->left, out_buf, cap, index);

    if (index < cap)
    {
        AVLNode *current = static_cast<AVLNode *>(subRoot);
        out_buf[index++] = current->key;
    }

    inorderRecursive(subRoot->right, out_buf, cap, index);
}

void AVLTree::clearRecursive(Node *subRoot) noexcept
{
    if (subRoot == nullptr)
        return;

    clearRecursive(subRoot->left);

    clearRecursive(subRoot->right);

    delete subRoot;
}