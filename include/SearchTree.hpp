#ifndef SEARCH_TREE_H
#define SEARCH_TREE_H

#include "Node.hpp"
#include "../metrics/ADS_metrics.hpp"

using heritage::TreeMetrics;

// Abstract base class defining the common interface for search tree
class SearchTree {
protected:
    Node* root {nullptr};
    
public:
    virtual void insert(int key, int val, TreeMetrics& m) = 0;

    virtual bool find(int key, int& out, TreeMetrics& m) const = 0;

    virtual void inorder(int* out_buf, size_t cap) const = 0;

    virtual void clear() noexcept = 0;

    virtual ~SearchTree() = default;
};

#endif