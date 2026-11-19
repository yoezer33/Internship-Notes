# IDE202 Notes – Module 19: Trees and Binary Search Trees

## Module 19: Trees and Binary Search Trees

### 19.1 What is a tree?

A tree is a non-linear, hierarchical data structure made of nodes
connected by edges.

### 19.2 Basic terminology

-   Root: top node.
-   Parent: node with children.
-   Child: node connected below a parent.
-   Leaf: node with no children.
-   Sibling: nodes sharing a parent.
-   Edge: connection between two nodes.
-   Subtree: a node and its descendants.
-   Depth: number of edges from the root to a node.
-   Height: length of the longest downward path from a node to a leaf
    (definitions may vary by convention).

### 19.3 Binary tree

A binary tree is a tree in which each node has at most two children,
commonly called left and right.

``` c
struct Node {
    int data;
    struct Node *left;
    struct Node *right;
};
```

### 19.4 Binary Search Tree (BST)

A BST is a binary tree ordered so that values in the left subtree are
smaller than the node and values in the right subtree are larger, under
the chosen duplicate-value policy.

Search, insertion, and deletion take `O(h)`, where `h` is tree height. A
balanced tree has height `O(log n)`; a badly skewed tree can have height
`O(n)`.

### 19.5 Tree traversals

-   Preorder: Root, Left, Right.
-   Inorder: Left, Root, Right.
-   Postorder: Left, Right, Root.
-   Level-order: visit nodes level by level, usually using a queue.

For a BST, inorder traversal produces values in sorted order when the
BST ordering rules are followed.

### Viva questions

1.  **What is a tree?** A hierarchical non-linear data structure.
2.  **What is the root?** The top node.
3.  **What is a leaf?** A node with no children.
4.  **What is a binary tree?** A tree where each node has at most two
    children.
5.  **What is a BST?** A binary tree organized by an ordering rule for
    values.
6.  **What is inorder traversal?** Left, Root, Right.
7.  **Which traversal gives sorted values for a BST?** Inorder.
8.  **What determines BST operation performance?** The tree height and
    shape.

------------------------------------------------------------------------

# PART III -- SOFTWARE DESIGN AND ARCHITECTURE
