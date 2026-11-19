# IDE202 Notes – Module 9: Dynamic Memory Allocation

## Module 9: Dynamic Memory Allocation

### 9.1 Stack and heap

Automatic local objects commonly have automatic storage duration and are
often implemented using a stack. Dynamically allocated objects have
allocated storage duration and are commonly managed in a heap region.

The C language specifies storage duration and allocation behaviour; the
exact physical memory layout is implementation-dependent.

### 9.2 Why dynamic allocation?

Dynamic allocation lets a program request memory while it runs, for
example when the required number of records is not known in advance.

Include `<stdlib.h>`.

### 9.3 `malloc`

Allocates a block of memory of the requested size. The contents are
indeterminate.

``` c
int *numbers = malloc(5 * sizeof *numbers);
if (numbers == NULL) {
    return 1;
}
```

### 9.4 `calloc`

Allocates space for an array of elements and initializes all bytes to
zero.

``` c
int *numbers = calloc(5, sizeof *numbers);
if (numbers == NULL) {
    return 1;
}
```

### 9.5 `realloc`

Changes the size of a previously allocated block. Use a temporary
pointer so the original allocation is not lost if resizing fails.

``` c
int *temp = realloc(numbers, 10 * sizeof *numbers);
if (temp != NULL) {
    numbers = temp;
} else {
    /* numbers is still valid and can still be freed */
}
```

### 9.6 `free`

Releases dynamically allocated memory.

``` c
free(numbers);
numbers = NULL;
```

Only pass a valid allocated pointer (or `NULL`) to `free`, and do not
use the released memory afterward.

### 9.7 Complete example

``` c
#include <stdio.h>
#include <stdlib.h>

int main(void) {
    int count = 3;
    int *values = malloc((size_t)count * sizeof *values);

    if (values == NULL) {
        printf("Allocation failed\n");
        return 1;
    }

    for (int i = 0; i < count; i++) {
        values[i] = (i + 1) * 10;
    }

    for (int i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }

    free(values);
    values = NULL;
    return 0;
}
```

### 9.8 Common memory problems

-   **Memory leak:** allocated memory is not released.
-   **Use-after-free:** using memory after it has been freed.
-   **Double free:** freeing the same allocation more than once.
-   **Buffer overflow:** writing outside a buffer's capacity.
-   **Allocation failure:** allocation returns `NULL`.

### Viva questions

1.  **What is dynamic memory allocation?** Requesting and releasing
    memory during program execution.
2.  **Which header provides `malloc` and `free`?** `<stdlib.h>`.
3.  **Difference between `malloc` and `calloc`?** `malloc` allocates a
    block with indeterminate contents; `calloc` allocates an array and
    zeroes its bytes.
4.  **What does `realloc` do?** Resizes a previously allocated block.
5.  **What does `free` do?** Releases dynamically allocated storage.
6.  **What is a memory leak?** Allocated memory that is no longer
    properly reachable or released.
7.  **Why check for `NULL` after allocation?** Allocation can fail.
8.  **Why use a temporary pointer with `realloc`?** To retain the
    original allocation if resizing fails.

------------------------------------------------------------------------
