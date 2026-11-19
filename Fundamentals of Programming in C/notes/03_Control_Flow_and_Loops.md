# IDE202 Notes – Module 3: Control Flow and Loops

## Module 3: Control Flow and Loops

### 3.1 Sequential execution

By default, statements execute in order from top to bottom.

### 3.2 Selection statements

**`if`:**

``` c
if (temperature > 30) {
    printf("Warm");
}
```

**`if-else`:**

``` c
if (number % 2 == 0) {
    printf("Even");
} else {
    printf("Odd");
}
```

**`else-if` ladder:**

``` c
if (mark >= 80) {
    printf("A");
} else if (mark >= 60) {
    printf("B");
} else if (mark >= 40) {
    printf("C");
} else {
    printf("Needs improvement");
}
```

**Nested `if`:** an `if` statement inside another `if` statement.

**`switch`:** selects among cases based on an integral or enumeration
expression.

``` c
switch (choice) {
    case 1:
        printf("Add");
        break;
    case 2:
        printf("View");
        break;
    default:
        printf("Invalid choice");
}
```

`break` prevents execution from falling through to the next case. The
`default` case is optional.

### 3.3 Loops

**`for` loop:** useful when the loop structure or number of iterations
is known.

``` c
for (int i = 0; i < 5; i++) {
    printf("%d\n", i);
}
```

**`while` loop:** checks its condition before each iteration.

``` c
int i = 0;
while (i < 5) {
    printf("%d\n", i);
    i++;
}
```

**`do-while` loop:** executes its body at least once, then checks the
condition.

``` c
int i = 0;
do {
    printf("%d\n", i);
    i++;
} while (i < 5);
```

### 3.4 `break`, `continue`, and `return`

-   `break` exits the nearest enclosing loop or `switch`.
-   `continue` skips the rest of the current loop iteration.
-   `return` exits the current function and may return a value.

### 3.5 Common loop errors

-   Forgetting to update the loop variable.
-   Using `<` when `<=` is required, or vice versa.
-   Starting at the wrong index.
-   Accidentally placing a semicolon after a loop header.
-   Creating an infinite loop unintentionally.

### Viva questions

1.  **What is control flow?** The order in which program statements
    execute.
2.  **What are selection statements?** Statements such as `if` and
    `switch` that choose an execution path.
3.  **Name the three main loops in C.** `for`, `while`, and `do-while`.
4.  **Which loop executes at least once?** `do-while`.
5.  **Difference between `break` and `continue`?** `break` exits the
    loop; `continue` skips the current iteration.
6.  **What is an infinite loop?** A loop that does not reach a
    terminating condition.
7.  **What does `%` do?** It gives the remainder for integer operands.
8.  **What is fall-through in a switch?** Execution continuing into
    later cases when a `break` is absent.

------------------------------------------------------------------------
