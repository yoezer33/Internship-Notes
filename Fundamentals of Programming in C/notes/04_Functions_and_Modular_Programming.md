# IDE202 Notes – Module 4: Functions and Modular Programming

## Module 4: Functions and Modular Programming

### 4.1 What is a function?

A function is a named block of code that performs a particular task.
Functions divide a program into smaller, reusable units.

Benefits: - Reuse code. - Reduce repetition. - Make programs easier to
test and debug. - Improve readability and organization.

### 4.2 Three important parts

1.  **Declaration/prototype:** tells the compiler the function name,
    return type, and parameter types.
2.  **Definition:** contains the function body.
3.  **Call:** executes the function.

``` c
#include <stdio.h>

int add(int a, int b);   // prototype

int main(void) {
    int result = add(4, 6);  // function call
    printf("%d\n", result);
    return 0;
}

int add(int a, int b) {      // definition
    return a + b;
}
```

### 4.3 Parameters and arguments

-   A **parameter** is a variable listed in a function definition or
    declaration.
-   An **argument** is the value or expression supplied when the
    function is called.

In `add(4, 6)`, `4` and `6` are arguments; `a` and `b` are parameters.

### 4.4 Four common function forms

**No parameters, no return value:**

``` c
void greet(void) {
    printf("Hello\n");
}
```

**Parameters, no return value:**

``` c
void displaySum(int a, int b) {
    printf("%d\n", a + b);
}
```

**No parameters, returns a value:**

``` c
int getNumber(void) {
    return 10;
}
```

**Parameters and returns a value:**

``` c
int multiply(int a, int b) {
    return a * b;
}
```

### 4.5 Pass by value

C passes function arguments by value. The function receives a copy, so
changing a normal parameter does not change the caller's original
variable.

``` c
void change(int x) {
    x = 100;
}
```

To let a function modify the caller's object, pass its address using a
pointer.

### 4.6 Scope and lifetime

-   **Local variable:** declared inside a block or function; its scope
    is limited to that region.
-   **Global variable:** declared outside functions; accessible
    according to its linkage and scope.
-   **Block scope:** name is visible from its declaration to the end of
    the block.
-   **Lifetime:** the period during program execution when an object
    exists.

### 4.7 Recursion

Recursion occurs when a function calls itself.

A recursive function needs: - A **base case** that stops recursion. - A
**recursive case** that moves toward the base case.

``` c
int factorial(int n) {
    if (n <= 1) {
        return 1;
    }
    return n * factorial(n - 1);
}
```

For `factorial(4)`: `4 * 3 * 2 * 1 = 24`.

### Viva questions

1.  **What is a function?** A named block of code that performs a
    specific task.
2.  **Why use functions?** Reuse, modularity, readability, and easier
    testing.
3.  **What is a function prototype?** A declaration describing the
    function's interface.
4.  **Difference between a parameter and an argument?** Parameter
    appears in the function interface; argument is supplied at the call.
5.  **What does `void` mean?** In a return type, it means the function
    returns no value; in `(void)`, it means no parameters.
6.  **Does C use pass by reference?** C passes arguments by value;
    pointers can be used to modify caller-owned objects.
7.  **What is recursion?** A function calling itself.
8.  **Why is a base case necessary?** It stops recursive calls from
    continuing indefinitely.

------------------------------------------------------------------------
