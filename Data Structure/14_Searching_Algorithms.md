# IDE202 Notes – Module 14: Searching Algorithms

## Module 14: Searching Algorithms

### 14.1 Linear search

Checks elements one by one until the target is found or the sequence
ends.

``` c
int linearSearch(const int a[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (a[i] == target) {
            return i;
        }
    }
    return -1;
}
```

-   Works on sorted or unsorted arrays.
-   Worst-case time: `O(n)`.
-   Returns the index, or `-1` if not found.

### 14.2 Binary search

Binary search repeatedly halves the search interval. The array must be
sorted according to the comparison being used.

``` c
int binarySearch(const int a[], int n, int target) {
    int low = 0;
    int high = n - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (a[mid] == target) {
            return mid;
        } else if (a[mid] < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}
```

-   Requires sorted data.
-   Worst-case time: `O(log n)`.
-   Iterative auxiliary space: `O(1)`.

### 14.3 Comparison

  -----------------------------------------------------------------------
  Linear search                       Binary search
  ----------------------------------- -----------------------------------
  Does not require sorted data        Requires sorted data

  Checks sequentially                 Halves search range

  Worst case `O(n)`                   Worst case `O(log n)`

  Simple for small or unsorted data   Efficient for suitable sorted data
  -----------------------------------------------------------------------

### Viva questions

1.  **What is searching?** Finding whether a target exists and locating
    it.
2.  **What is linear search?** Checking each element in sequence.
3.  **What is binary search?** Repeatedly halving a sorted search range.
4.  **Can binary search be used on an unsorted array?** Not correctly in
    its standard form.
5.  **What is the worst-case complexity of linear search?** `O(n)`.
6.  **What is the worst-case complexity of binary search?** `O(log n)`.

------------------------------------------------------------------------
