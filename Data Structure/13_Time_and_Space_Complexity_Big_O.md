# IDE202 Notes – Module 13: Time and Space Complexity; Big-O

## Module 13: Time and Space Complexity; Big-O

### 13.1 What is complexity?

Complexity describes how an algorithm's resource use grows as input size
grows.

-   **Time complexity:** growth in the number of operations.
-   **Space complexity:** growth in memory use.

### 13.2 Big-O notation

Big-O describes an asymptotic upper bound on growth, commonly used to
express worst-case growth.

Common classes: - `O(1)` -- constant. - `O(log n)` -- logarithmic. -
`O(n)` -- linear. - `O(n log n)` -- linearithmic. - `O(n²)` --
quadratic. - `O(2^n)` -- exponential.

### 13.3 Examples

-   Accessing an array element by index: `O(1)`.
-   Traversing an array: `O(n)`.
-   Linear search: `O(n)` worst case.
-   Binary search on sorted data: `O(log n)`.
-   Two nested loops each running `n` times: usually `O(n²)`.

### 13.4 Best, average, and worst cases

-   Best case: most favourable input.
-   Average case: expected behaviour under an input model.
-   Worst case: most costly input of a given size.

### 13.5 Space complexity

Consider both input storage and extra memory used by the algorithm.
State clearly whether the input itself is included when discussing
auxiliary space.

### Viva questions

1.  **What is time complexity?** How an algorithm's operation count
    grows with input size.
2.  **What is space complexity?** How memory requirements grow with
    input size.
3.  **What does O(1) mean?** Constant growth.
4.  **What is O(n)?** Linear growth.
5.  **Why is binary search O(log n)?** Each comparison halves the
    remaining search interval.
6.  **What is the difference between best and worst case?** Most
    favourable versus most costly input of a given size.

------------------------------------------------------------------------
