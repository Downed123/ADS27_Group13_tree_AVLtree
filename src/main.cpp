#include <cassert>
#include <iostream>
#include "../include/AVLNode.hpp"
#include "../include/AVLTree.hpp"
#include "../metrics/ADS_metrics.hpp"

using namespace std;

int main()
{
    AVLTree tree;
    TreeMetrics metrics{};

    // 1. Test insertion & metrics
    cout << "--- Insertion Test ---\n";
    metrics.reset();

    tree.insert(30, 300, metrics);
    tree.insert(20, 200, metrics);
    tree.insert(10, 100, metrics);
    tree.insert(40, 400, metrics);
    tree.insert(50, 500, metrics);
    tree.insert(25, 250, metrics);
    tree.insert(35, 350, metrics);

    cout << "  Status:          Completed (7 keys inserted)\n";
    metrics.print();

    assert(metrics.node_allocs == 7);
    assert(metrics.rotations == 4);
    assert(metrics.key_compares == 26);
    assert(metrics.max_depth == 3);
    assert(metrics.peak_aux_bytes == 0);
    assert(metrics.elapsed_us >= 0.0);

    // 1b. Test duplicate insertion
    cout << "\n--- Duplicate Insertion Test ---\n";
    metrics.reset();

    tree.insert(25, 999, metrics);

    cout << "  Duplicate Key:   25 (ignored)\n";
    metrics.print();

    assert(metrics.node_allocs == 0);
    assert(metrics.rotations == 0);
    assert(metrics.key_compares == 5);
    assert(metrics.max_depth == 2);
    assert(metrics.peak_aux_bytes == 0);

    // 2. Test find & metrics
    cout << "\n--- Find Test ---\n";
    metrics.reset();

    int value = 0;

    cout << "  Key 25:          ";
    if (tree.find(25, value, metrics))
        cout << "Found (value = " << value << ")\n";
    else
        cout << "Not found\n";

    assert(value == 250);

    cout << "  Key 99:          ";
    if (tree.find(99, value, metrics))
        cout << "Found (value = " << value << ")\n";
    else
        cout << "Not found\n";

    metrics.print();

    assert(metrics.key_compares == 11);
    assert(metrics.rotations == 0);
    assert(metrics.node_allocs == 0);
    assert(metrics.max_depth == 2);
    assert(metrics.peak_aux_bytes == 0);
    assert(metrics.elapsed_us >= 0.0);

    // 3. Test inorder traversal
    cout << "\n--- Inorder Test ---\n";

    int buffer[10];
    tree.inorder(buffer, 10);

    cout << "  Inorder (7):     ";
    for (int i = 0; i < 7; i++)
        cout << buffer[i] << (i < 6 ? " " : "\n");

    // 4. Test buffer capacity
    cout << "\n--- Buffer Capacity Test ---\n";

    int smallBuffer[3];
    tree.inorder(smallBuffer, 3);

    cout << "  First 3 Keys:    ";
    for (int i = 0; i < 3; i++)
        cout << smallBuffer[i] << (i < 2 ? " " : "\n");

    // 5. Test clear & find on empty tree
    cout << "\n--- Clear Test ---\n";

    tree.clear();
    metrics.reset();

    cout << "  Tree Cleared:    Yes\n";
    cout << "  Key 30 Lookup:   " << (!tree.find(30, value, metrics) ? "Not found (empty)\n" : "Found\n");
    metrics.print();

    assert(metrics.key_compares == 0);
    assert(metrics.max_depth == 0);
    assert(metrics.rotations == 0);
    assert(metrics.node_allocs == 0);

    // 6. Test repeated clear
    cout << "\n--- Repeated Clear Test ---\n";

    tree.clear();
    cout << "  Status:          Completed safely\n";

    return 0;
}