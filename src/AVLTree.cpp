#include "AVLTree.hpp"

AVLTree::~AVLTree() {
    clear();
}

void AVLTree::insert(int key, int val, heritage::TreeMetrics& m) {
    // TODO: Implement insertion
}

bool AVLTree::find(int key, int& out, heritage::TreeMetrics& m) const {
    // TODO: Implement search
    return false;
}

void AVLTree::inorder(int* out_buf, size_t cap) const {
    // TODO: Implement inorder traversal
}

void AVLTree::clear() noexcept {
    // TODO: Implement node deletion
}