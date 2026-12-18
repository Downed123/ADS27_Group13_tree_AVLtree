
#include <iostream>
#include "../include/AVLNode.hpp"
#include "../include/AVLTree.hpp"
#include "../metrics/ADS_metrics.hpp"

using namespace std;

int main()
{
    AVLTree tree;
    TreeMetrics metrics{};

    // 1. Test insertion
    cout << "=== INSERTION TEST ===" << endl;

    tree.insert(30, 300, metrics);
    tree.insert(20, 200, metrics);
    tree.insert(10, 100, metrics);
    tree.insert(40, 400, metrics);
    tree.insert(50, 500, metrics);
    tree.insert(25, 250, metrics);
    tree.insert(35, 350, metrics);

    cout << "Insertion completed." << endl;

    // 2. Test find
    cout << "\n=== FIND TEST ===" << endl;

    int value;

    if (tree.find(25, value, metrics))
        cout << "Key 25 found. Value: " << value << endl;
    else
        cout << "Key 25 not found." << endl;

    if (tree.find(99, value, metrics))
        cout << "Key 99 found. Value: " << value << endl;
    else
        cout << "Key 99 not found." << endl;

    // 3. Test inorder traversal
    cout << "\n=== INORDER TEST ===" << endl;

    int buffer[10];

    tree.inorder(buffer, 10);

    cout << "Inorder traversal: ";

    for (int i = 0; i < 7; i++)
        cout << buffer[i] << " ";

    cout << endl;

    // 4. Test buffer capacity
    cout << "\n=== BUFFER CAPACITY TEST ===" << endl;

    int smallBuffer[3];

    tree.inorder(smallBuffer, 3);

    cout << "First 3 keys: ";

    for (int i = 0; i < 3; i++)
        cout << smallBuffer[i] << " ";

    cout << endl;

    // 5. Test clear
    cout << "\n=== CLEAR TEST ===" << endl;

    tree.clear();

    cout << "Tree cleared." << endl;

    // Verify tree is empty
    if (!tree.find(30, value, metrics))
        cout << "Tree is empty." << endl;

    // 6. Test repeated clear
    cout << "\n=== REPEATED CLEAR TEST ===" << endl;

    tree.clear();

    cout << "Repeated clear completed safely." << endl;

    cout << "\nAll tests completed." << endl;

    return 0;
}
