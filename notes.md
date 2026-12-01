the paper considers a situation where information arrives sequentially and must be stored in a computer's memory.
each information element:
- occupies a group of consecutive memory cells.
- has an associated numerical value (called "information estimate").
- must be retrievable by searching for its numerical estimate.

two operations should remain efficient as the amount of information increases:
- Searching
- Recording (inserting new information)

a conventional BST does not maintain an efficient structure, as certain sets of information could lead to an highly unbalanced tree. In that situation searching could require examining most of the elements.

## Introduction of the AVL structure

to solve this problem, the authors propose a structure they call an "admissible tree" (what we now know as an AVL tree).

the structure follows the BST principles:
- each node is an information element
- each node can have a left and right child
- elements in the left subtree have smaller estimates than the parent
- elements in the right subtree have larger estimate than the parent 

however, an additional restriction is introduced:
admissibility (at every node the difference betwee the maximum lenghts(heights) of the left and right branches must not exceed one).

the authors specify that to store this balance information efficiently, each node requires two additional binary indicators to represent whether its left branch is longer (10), right branch is longer (01), or both are equal lenghts (00)

the algorithm does not need to store complete subtree heights at every node.

### Mathematical proof

the paper proves that the proposed balancing condition guarantees logarithmic tree height.

$N_n$ is defined as the minimum number of nodes in an admissible tree whose maximum branch length is $n$.
they derive the recurrence:
$$
N_n=N_{n-1}+N_{n-2}+1
$$

to construct the smallest admissible tree of height $n$, one subtree needs to have height $n-1$, while the other must have height at least $n-2$.

Consequently, the upper bound is established as:
$$
n < \frac{3}{2}\log_2(N+1)
$$
where:
- $n$ is the maximum branch length
- $N$ is the total number of nodes

the implication is that the tree's height grows logarithmically with the number of sorted elements, making efficient searching possible. 

### Search precedure

the search procedure follows the standard BST approach, but, since the tree's height is logarithmically bounded, the number of comparisons is also logarithmically bounded.

the searching requires at most

$$
O(\log N)
$$

operations.

### Insertion procedure

Adding a new element must not violate the admissibility restriction.

the process consists of the following steps:

1. **search for insert position.** The search algorithm is applied for the value of the new information while recording the sequence of nodes visited along the way. The chain is referred to as *recorded*.
2. **Insert the new element.** If the value does not already exist, we look at the last node in the recorded chain and we insert the new element on the left (if new < current) or right (if new > current) if the current node does not have a child in the picked direction.
3. **Update balance information.** the algorithm updates the binary indicators associated with the nodes along the recorded path.
4. **Identify possible imbalance.** If inserting a new node causes a subtree to become too tall, the admissibility condition may be violated.
5. **Reorganize the tree.**




The review paper explains balancing steps in more detail.

after adding a new item, we need to inspect the tree to see if it is still AVL. 
We start by inspecting the node from which the new node is dependent.
  
This node may have had no subtrees at all (C1), or it may have had a subtree on the opposite side of the new item consisting of only one node (C2).

if we have C1, then the new item will generate an excess, so we will need to inspect the prior node as well.  
Instead, if C2 is obtained, the new item will not change the length of any subtree, hence the potential excess is absorbed, and the process is complete.

if, during the process of examination of the nodes, we happen upon a node with C3 (attempt to lengthen the already longer subtree) a change procedure must be invoked.

The node at which C3 is found is called "critical node", and it is assumed to have 2 subtrees of original length X and X-1.

in the review paper a tag (binary values) is added, of value 20, indicating a rebalancing is required.