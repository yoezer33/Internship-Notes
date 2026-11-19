# IDE202 Notes – Module 15: Sorting Algorithms

## Module 15: Sorting Algorithms

Sorting arranges values in an order, such as ascending or descending.

### 15.1 Bubble sort

Repeatedly compares adjacent elements and swaps them if they are in the
wrong order.

``` c
void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
        }
    }
}
```

Typical time complexity: `O(n²)`. Space complexity: `O(1)`.

### 15.2 Selection sort

Finds the smallest remaining element and places it at the next position.

Typical time: `O(n²)`. Auxiliary space: `O(1)`.

### 15.3 Insertion sort

Builds a sorted portion by inserting each new element into its correct
position.

Typical worst-case time: `O(n²)`. Best case for already sorted input:
`O(n)`. Auxiliary space: `O(1)`.

### 15.4 Merge sort

Divides the array into halves, sorts each half, then merges them.

Typical time: `O(n log n)`. It generally requires `O(n)` additional
memory for arrays.

### 15.5 Quick sort

Partitions elements around a pivot and recursively sorts the partitions.

Average time: `O(n log n)`; worst case: `O(n²)` for poor partitions.
Space depends on recursion depth and implementation.

### Viva questions

1.  **What is sorting?** Arranging data in a defined order.
2.  **How does bubble sort work?** It compares adjacent elements and
    swaps out-of-order pairs.
3.  **What is a pivot in quick sort?** A selected value used to
    partition the data.
4.  **Which sorting algorithm uses merging?** Merge sort.
5.  **Why might insertion sort be useful for small arrays?** It is
    simple and performs well on small or nearly sorted data.
6.  **What is the typical time complexity of bubble sort?** `O(n²)`.

------------------------------------------------------------------------
