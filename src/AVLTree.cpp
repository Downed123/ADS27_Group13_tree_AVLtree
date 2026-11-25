#include "AVLTree.hpp"

AVLTree::AVLTree() {
    root = nullptr;
}

AVLTree::~AVLTree() {
    clear();
}

void AVLTree::insert(int key, int val, TreeMetrics& m) {
    // TODO: Implement insertion
}

bool AVLTree::find(int key, int& out, TreeMetrics& m) const {
    // TODO: Implement search
    return false;
}

void AVLTree::inorder(int* out_buf, size_t cap) const {
    // TODO: Implement inorder traversal
}

void AVLTree::clear() noexcept {
    // TODO: Implement node deletion
}