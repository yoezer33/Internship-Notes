# IDE202 Notes – Module 5: Arrays

## Module 5: Arrays

### 5.1 Definition

An array is a fixed-size sequence of elements of the same type stored
contiguously. Its elements are accessed using indexes.

``` c
int marks[5] = {70, 80, 65, 90, 75};
```

C array indexes begin at zero. For five elements, valid indexes are `0`
through `4`.

### 5.2 Declaration and initialization

``` c
int values[4];                 // declaration
int a[4] = {1, 2, 3, 4};      // full initialization
int b[] = {5, 6, 7};          // size inferred
int c[5] = {1, 2};             // remaining elements initialized to zero
```

### 5.3 Traversal

``` c
for (int i = 0; i < 5; i++) {
    printf("%d ", marks[i]);
}
```

### 5.4 Sum and average

``` c
int sum = 0;
for (int i = 0; i < 5; i++) {
    sum += marks[i];
}
double average = (double)sum / 5;
```

### 5.5 Find the largest value

``` c
int largest = marks[0];
for (int i = 1; i < 5; i++) {
    if (marks[i] > largest) {
        largest = marks[i];
    }
}
```

### 5.6 Two-dimensional arrays

A two-dimensional array represents rows and columns.

``` c
int matrix[2][3] = {
    {1, 2, 3},
    {4, 5, 6}
};

for (int row = 0; row < 2; row++) {
    for (int col = 0; col < 3; col++) {
        printf("%d ", matrix[row][col]);
    }
    printf("\n");
}
```

The first index selects a row; the second selects a column.

### 5.7 Array bounds

C does not automatically check whether an index is valid. Accessing
outside an array's bounds causes undefined behaviour.

For an array of length `n`, valid indexes are `0` through `n - 1`.

### 5.8 Arrays and functions

When an array is passed to a function, the parameter is adjusted to a
pointer to its first element. The function does not automatically know
the array's length, so pass the length separately.

``` c
void printArray(const int values[], int length) {
    for (int i = 0; i < length; i++) {
        printf("%d ", values[i]);
    }
}
```

`const` prevents the function from modifying the elements through this
parameter.

### Viva questions

1.  **What is an array?** A sequence of same-type elements accessed by
    index.
2.  **What is the first index?** Zero.
3.  **What is traversal?** Visiting each element.
4.  **Why use loops with arrays?** To process elements systematically.
5.  **What is a 2D array?** An array arranged as rows and columns.
6.  **What is an out-of-bounds access?** Accessing an index outside the
    valid range.
7.  **Does an array parameter carry its length automatically?** No; the
    length is normally passed separately.
8.  **What is the difference between an array and a single variable?**
    An array stores multiple same-type elements; a scalar variable
    stores one value.

------------------------------------------------------------------------
