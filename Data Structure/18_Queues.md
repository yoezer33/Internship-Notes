# IDE202 Notes – Module 18: Queues

## Module 18: Queues

### 18.1 Definition

A queue is a linear ADT that follows **FIFO**: First In, First Out.

The first item inserted is the first item removed.

### 18.2 Main operations

-   `enqueue`: insert at the rear.
-   `dequeue`: remove from the front.
-   `front`/`peek`: inspect the front item.
-   `isEmpty`: check whether the queue is empty.

### 18.3 Types

-   Simple queue.
-   Circular queue.
-   Priority queue.
-   Deque (double-ended queue).

### 18.4 Circular queue

A circular queue reuses array positions by wrapping indexes around using
modulo arithmetic.

For capacity `N`, advancing an index can use:

``` c
index = (index + 1) % N;
```

This avoids wasting positions at the beginning of a simple array queue
after removals.

### 18.5 Applications

-   Scheduling tasks.
-   Printer queues.
-   Handling requests.
-   Breadth-first search.
-   Waiting-line simulations.

### 18.6 Stack versus queue

  Stack                  Queue
  ---------------------- ---------------------------------
  LIFO                   FIFO
  Insert/remove at top   Insert at rear, remove at front
  Push and pop           Enqueue and dequeue

### Viva questions

1.  **What is a queue?** A linear ADT that follows FIFO.
2.  **What does FIFO mean?** First In, First Out.
3.  **What is enqueue?** Inserting an item at the rear.
4.  **What is dequeue?** Removing an item from the front.
5.  **What is a circular queue?** A queue that wraps around to reuse
    array positions.
6.  **What is a deque?** A double-ended queue that supports insertion
    and removal at both ends.
7.  **Give one queue application.** Scheduling or request handling.

------------------------------------------------------------------------
