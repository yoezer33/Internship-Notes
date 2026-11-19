# IDE202 Notes – Module 17: Stacks

## Module 17: Stacks

### 17.1 Definition

A stack is a linear ADT that follows **LIFO**: Last In, First Out.

The last item pushed is the first item popped.

### 17.2 Main operations

-   `push`: insert an item at the top.
-   `pop`: remove and return the top item.
-   `peek`/`top`: inspect the top item without removing it.
-   `isEmpty`: check whether it contains no items.
-   `isFull`: relevant to a fixed-capacity array implementation.

### 17.3 Array implementation concept

Maintain an integer `top`. For an array of capacity `N`, initialize
`top = -1`.

``` c
#define SIZE 5

int stack[SIZE];
int top = -1;

int push(int value) {
    if (top == SIZE - 1) {
        return 0; // overflow
    }
    stack[++top] = value;
    return 1;
}

int pop(int *value) {
    if (top == -1) {
        return 0; // underflow
    }
    *value = stack[top--];
    return 1;
}
```

### 17.4 Overflow and underflow

-   Overflow: attempting to push into a full fixed-size stack.
-   Underflow: attempting to pop from an empty stack.

### 17.5 Applications

-   Function call management.
-   Undo operations.
-   Expression evaluation.
-   Parentheses matching.
-   Backtracking.

### Viva questions

1.  **What is a stack?** A linear ADT that follows LIFO.
2.  **What does LIFO mean?** Last In, First Out.
3.  **What is push?** Adding an item to the top.
4.  **What is pop?** Removing the top item.
5.  **What is peek?** Reading the top item without removing it.
6.  **What is stack overflow?** Trying to add to a full fixed-capacity
    stack.
7.  **What is stack underflow?** Trying to remove from an empty stack.
8.  **Give one application of a stack.** Function calls, undo, or
    expression evaluation.

------------------------------------------------------------------------
