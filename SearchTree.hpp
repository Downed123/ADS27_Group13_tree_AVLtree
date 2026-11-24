#ifndef SEARCH_TREE_H
#define SEARCH_TREE_H

#include "ADS_metrics.hpp"

class SearchTree {
public:
    virtual void insert(int key, int val, TreeMetrics& m) = 0;

    virtual void find(int key, int& out, TreeMetrics& m) = 0;

    virtual bool inorder(int* out_buf, size_t cap) = 0;

    virtual void clear() = 0;

    virtual ~SearchTree() = default;
};

#endif