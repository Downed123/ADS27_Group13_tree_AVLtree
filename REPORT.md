# AVL Trees
**Group members**: Samuele Bonecher, Kevin Alexander Vargas Castro, Gabriel Poenariu

## Introduction

AVL Trees were originally introduced by Soviet mathematicians Georgy M. Adelson-Velsky and Evgenii M. Landis in their paper "[An algorithm for the organization of information](/papers/AED2-10-avl-paper.pdf)", published in Russian in 1962 and later translated into English by Myron J. Ricci in the same year.
The AVL tree was the first self-balancing binary search tree data structure.

The name "AVL Trees" is not the original name for the algorithm and was popularized by Caxton C. Foster's 1965 ACM paper ["Information Storage and Retrieval Using AVL Trees"](/papers/Information_storage_and_retrieval_using_AVL_Trees_1965.pdf), where AVL is simply an initialism for the original authors' surnames (**A**delson-**V**elsky **L**andis).

## Why it was needed

In standard binary search trees, the ability to maintain a dynamic ordered dictionary comes down mostly to luck: once a root is chosen, nothing stops the tree from quickly becoming unbalanced as new keys are added.
The AVL algorithm solves this problem and keeps lookup, insertion, and deletion operations fast even in the worst case, without requiring manual rebuilding of the tree.

## Historical context

Both authors were already established Soviet mathematicians at the time of publication, with Adelson-Velsky working at the Institute for Theoretical and Experimental Physics (ITEP).

Since both authors were trained as pure mathematicians and structured high-level languages with native pointer records did not yet exist in 1962, the original paper did not include a pseudocode implementation.

The authors presented the structure in formal mathematical and graph-theoretic notation.

The earliest code implementation we were able to find was Donald Knuth's, written in [MIX assembly language](https://en.wikipedia.org/wiki/MIX_(abstract_machine)) for his book [*The Art of Computer Programming, Vol. 3* (1973)](/papers/Knuth-Balanced-Trees.pdf).

### Hardware limitations

The AVL algorithm's design was directly shaped by the hardware realities of early-1960s mainframes, such as the M-2 and the M-20.
The impact can be seen in various design choices, such as requiring only 2 bits per node to record the balance state (instead of storing the full subtree height or size) due to the scarcity of fast memory, and favoring a linked-node representation because shifting large sorted arrays was too expensive.

### Earlier methods

The authors were likely influenced by earlier methods, such as:

- **Unbalanced binary search trees** (1960-1962): independently published by P. F. Windley (1960), A. D. Booth and A. J. T. Colin (1960), and T. N. Hibbard (1962).
- **Sequential tables**.
- **Linked lists**.

## Algorithm reconstruction

The paper considers a situation where information arrives sequentially and must be stored in a computer's memory. Each information element:
- Occupies a group of consecutive memory cells.
- Has an associated numerical value (called "information estimate").
- Must be retrievable by searching for its numerical estimate.

Two operations should remain efficient as the amount of information increases:
- Searching.
- Recording (inserting new information).

A conventional BST does not maintain an efficient structure, as certain sets of information could lead to a highly unbalanced tree. In that situation searching could require examining most of the elements.

### The AVL structure

To solve this problem, the authors propose a structure they call an "admissible tree" (what we now know as an AVL tree).

The structure follows the BST principles:
- Each node is an information element.
- Each node can have a left and right child.
- Elements in the left subtree have smaller estimates than the parent.
- Elements in the right subtree have larger estimates than the parent.

However, an additional restriction is introduced: admissibility. A tree is said to be admissible if, at every node, the difference between the heights of its left and right subtrees does not exceed one in absolute value. This difference is called the balance factor.

The authors specify that to store this balance factor efficiently, each node requires two additional binary indicators to represent whether its left branch is higher (10), its right branch is higher (01), or both have equal height (00).

The algorithm does not need to store complete subtree heights at every node.

### Mathematical proof

The paper proves that the proposed balancing condition guarantees logarithmic tree height.

$N_n$ is defined as the minimum number of nodes in an admissible tree whose height is $n$. To construct the smallest admissible tree of height $n$, one subtree needs to have height $n-1$, while the other must have a height of at least $n-2$.
Therefore, $N_n$ satisfies the following recurrence:

$$
N_n=N_{n-1}+N_{n-2}+1
$$

consequently, the upper bound is established as:

$$
n < \frac{3}{2}\log_2(N+1)
$$

where:
- $n$ is the height of the tree.
- $N$ is the total number of nodes.

The implication is that the tree's height grows logarithmically with the number of stored elements, making efficient searching possible.

### Search procedure

The search procedure follows the standard BST approach, but, since the tree's height is logarithmically bounded, the number of comparisons is also logarithmically bounded.

Searching requires at most $O(\log N)$ operations.

### Insertion procedure

Adding a new element must not violate the admissibility restriction.

The process consists of the following steps:

1. **Search for insertion position:** The search algorithm is applied to the value of the new information while recording the sequence of nodes visited along the way. The sequence is referred to as *recorded chain*.
2. **Insert the new element:** If the value does not already exist, we look at the last node in the recorded chain and insert the new element as its left or right child, depending on whether the new value is smaller or bigger than that node's value.
3. **Update balance information:** The algorithm updates the binary factors associated with the nodes along the recorded path.
4. **Identify possible imbalance:** If inserting a new node causes a subtree to become too tall, the admissibility condition may be violated.
5. **Reorganize the tree:** If an imbalance is detected, the appropriate rotations are performed.

### Balancing procedure

After inserting a new element, the algorithm examines the nodes in the recorded chain in reverse order, starting from the parent of the inserted node.

Depending on the previous balance factor of the node, three cases are possible:

- **Case 1:** Both subtrees previously had the same height. The insertion increases the height of the current subtree, so the algorithm must continue examining the previous node in the recorded chain.
- **Case 2:** The insertion occurs in the shorter subtree. The two subtrees now have the same height, meaning that the overall height of the current subtree doesn't change. The process is complete.
- **Case 3:** The insertion occurs in the already longer subtree. The difference between the heights of the two subtrees becomes two, violating the admissibility condition. A balancing procedure is required.

The node at which **Case 3** occurs is called the *critical node*.

This process continues until either the height of the current subtree remains unchanged or a critical node is encountered.

### Rotation procedure

When an imbalance occurs, the tree must be reorganized without violating the ordering properties of a BST.

Depending on the direction of the imbalance, either a single or double a rotation is required.

The four rotation cases are the following:

- **Left-left case:** The left subtree of the critical node became too tall, and its left child is also left-heavy. A right rotation is performed.
- **Right-right case:** The right subtree of the critical node became too tall, and its right child is also right-heavy. A left rotation is performed.
- **Left-right case:** A left rotation is performed on the left child, followed by a right rotation on the critical node.
- **Right-left case:** A right rotation is performed on the right child, followed by a left rotation on the critical node.

After the rotations, the height of the reorganized subtree is restored to its height before the insertion.
Therefore, no further balancing is required along the recorded chain.
The balance factors of the affected nodes are also updated.

## Implementation pseudocode

### Node structure
```
struct Node {
  int key;
  int val;
  bin balance;
  Node left;
  Node right;
}
```
### Search function
```
function find(Node root, int key, ref int out) -> bool
{
    while (root != null)
    {
        if (key == root.key)
        {
            out = root.val;
            return true;
        }

        if (key < root.key)
            root = root.left;
        else
            root = root.right;
    }

    return false;
}
```
### Insert function
```
function insert(ref Node root, int key, int val) {
    bool taller = false;

    insertRecursive(root, key, val, taller);
}

function insertRecursive(ref Node subroot, int key, int val, ref bool taller) {
  if (subroot == null) {
    Node newnode = new Node{
        key = key;
        val = val;
        balance = 00;
        left = null;
        right = null;
    }

    subroot = newnode;

    taller = true;
    return;
  }

  if (key == subroot.key){
    taller = false;
    return;
  }

  if (key < subroot.key){
    insertRecursive(subroot.left, key, val, taller);

    if (taller)
    {
        switch (subroot.balance)
        {

        case 10:
            leftBalanceI(subroot);
            taller = false;
            break;

        case 00:
            subroot.balance = 10;
            taller = true;
            break;

        case 01:
            subroot.balance = 00;
            taller = false;
            break;
        }
    }
  } else {
    insertRecursive(subroot.right, key, val, taller);

    if (taller)
    {
        switch (subroot.balance)
        {

        case 10:
            subroot.balance = 00;
            taller = false;
            break;

        case 00:
            subroot.balance = 01;
            taller = true;
            break;

        case 01:
            rightBalanceI(subroot);
            taller = false;
            break;
        }
    }
  }
}
```
### Balance functions 
```
function leftBalanceI(ref Node subroot)
{
    if (subroot == null or subroot.left == null)
        return;

    Node left = subroot.left;

    switch (left.balance)
    {
    case 10:
        subroot.balance = 00;
        left.balance = 00;

        rightRotate(subroot);
        break;

    case 01:
    {
        Node leftRight = left.right;
        switch (leftRight.balance)
        {
        case 10:
            subroot.balance = 01;
            left.balance = 00;
            break;

        case 00:
            subroot.balance = 00;
            left.balance = 00;
            break;

        case 01:
            subroot.balance = 00;
            left.balance = 10;
            break;
        }

        leftRight.balance = 00;

        leftRotate(subroot.left);
        rightRotate(subroot);
        break;
    }

    case 00:
        break;
    }
}
```

```
function rightBalanceI(ref Node subroot)
{
    if (subroot == null or subroot.right == null)
        return;

    Node right = subroot.right;

    switch (right.balance)
    {
    case 01:
        subroot.balance = 00;
        right.balance = 00;

        leftRotate(subroot);
        break;

    case 10:
    {
        Node rightLeft = right.left;
        switch (rightLeft.balance)
        {
        case 10:
            subroot.balance = 00;
            right.balance = 01;
            break;

        case 00:
            subroot.balance = 00;
            right.balance = 00;
            break;

        case 01:
            subroot.balance = 10;
            right.balance = 00;
            break;
        }

        rightLeft.balance = 00;

        rightRotate(subroot.right);
        leftRotate(subroot);
        break;
    }

    case 00:
        break;
    }
}
```
### Rotation functions
```
function rightRotate(ref Node subroot)
{
    if (subroot == null or subroot.left == null)
        return;

    Node left = subroot.left;

    subroot.left = left.right;
    left.right = subroot;

    subroot = left;
}

function leftRotate(ref Node subroot)
{
    if (subroot == null or subroot.right == null)
        return;

    Node right = subroot.right;

    subroot.right = right.left;
    right.left = subroot;

    subroot = right;
}
```

### Implementation choices

We decided to use recursion to implement the recorded chain mentioned in the original paper.
We also included the taller attribute to check when the balancing function is needed.
The rest of the code follows the original paper as faithfully as possible.

## Time and space complexity

| Operation | Time complexity | Auxiliary space |
|-----------|--------------|------------|
| Search (find) | $O(\log n)$ | $O(1)$ |
| Insertion (insert) | $O(\log n)$ | $O(\log n)$ |
| Inorder traversal (inorder) | $O(n)$ | $O(\log n)$ |
| Clear (clear) | $O(n)$ | $O(\log n)$ |

## Benchmarking results

We tested the AVL tree with the following workloads:
- sorted insertion (2, 4, 6, 8, 10, 12, 14).
- reverse insertion (14, 12, 10, 8, 6, 4, 2).
- randomized insertion (6, 2, 8, 12, 10, 4).
- zigzag insertion (2, 8, 4, 6).

We used even numbers for insertions so we could test both successful and unsuccessful searches using seeded arrays of present and absent keys.

![compares per operation](plot-images/compares_per_op.png)
![height vs bounds](plot-images/height_vs_bounds.png)
![rotations per insert](plot-images/rotations_per_insert.png)
![time per operation](plot-images/time_per_op.png)

As seen in the plots, the algorithm works as expected.

## Legacy

The development of AVL trees helped establish a foundation for the study of more advanced data structures. They influenced multiple families of self-balancing search trees in the following decades, such as red-black trees and their descendants, as well as direct variations like weak and relaxed AVL trees, each exploring different trade-offs between maintaining balance and performing updates. Today, AVL trees remain an important example of how theoretical principles can be translated into practical algorithms.