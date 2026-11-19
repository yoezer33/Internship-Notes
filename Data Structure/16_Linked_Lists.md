# IDE202 Notes – Module 16: Linked Lists

## Module 16: Linked Lists

### 16.1 What is a linked list?

A linked list is a linear data structure made of nodes. Each node stores
data and a link (pointer) to another node.

Unlike an array, nodes do not need to be stored next to each other in
memory.

### 16.2 Singly linked list node

``` c
struct Node {
    int data;
    struct Node *next;
};
```

The `next` pointer refers to the next node. The final node points to
`NULL`.

### 16.3 Head pointer

`head` points to the first node. An empty list has `head == NULL`.

### 16.4 Traversal

``` c
void display(struct Node *head) {
    struct Node *current = head;

    while (current != NULL) {
        printf("%d ", current->data);
        current = current->next;
    }
}
```

### 16.5 Insertion at the beginning

``` c
struct Node *insertFront(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof *newNode);
    if (newNode == NULL) {
        return head;
    }

    newNode->data = value;
    newNode->next = head;
    return newNode;
}
```

The returned pointer becomes the new head. The caller must retain it.

### 16.6 Deletion at the beginning

``` c
struct Node *deleteFront(struct Node *head) {
    if (head == NULL) {
        return NULL;
    }

    struct Node *oldHead = head;
    head = head->next;
    free(oldHead);
    return head;
}
```

### 16.7 Types of linked lists

-   Singly linked: each node points to the next.
-   Doubly linked: each node points to both previous and next.
-   Circular linked: last node links back to the first node (or another
    defined circular arrangement).

### 16.8 Advantages and disadvantages

Advantages: - Can grow or shrink dynamically. - Insertions/deletions at
a known position can avoid shifting many elements. - Does not require
one contiguous block for all nodes.

Disadvantages: - Extra memory for pointers. - No direct constant-time
indexing. - Traversal is sequential. - Pointer handling can introduce
bugs.

### 16.9 Complexity

-   Access/search by position: `O(n)`.
-   Search by value: `O(n)`.
-   Insert at head: `O(1)`.
-   Delete at head: `O(1)`.
-   Insert after a known node: `O(1)` once that node is available.

### Viva questions

1.  **What is a linked list?** A sequence of nodes connected by
    pointers.
2.  **What is a node?** A unit containing data and one or more links.
3.  **What is head?** A pointer to the first node.
4.  **What does NULL mean at the end of a singly linked list?** There is
    no next node.
5.  **How is a linked list different from an array?** Arrays use
    contiguous storage and indexing; linked lists connect separately
    allocated nodes.
6.  **What is a doubly linked list?** A list whose nodes have previous
    and next pointers.
7.  **What is a circular linked list?** A list in which a link connects
    back into the list rather than ending at `NULL`.
8.  **What is a memory leak in a linked list?** A node is allocated but
    becomes unreachable without being freed.

------------------------------------------------------------------------
