# IDE202 Notes – Module 1: Introduction to C and Program Structure

## Module 1: Introduction to C and Program Structure

### 1.1 What is C?

C is a general-purpose, procedural programming language. It is commonly
used for operating systems, embedded software, compilers, and programs
where low-level memory control is useful.

**Why learn C?** - It teaches how data is represented and manipulated. -
It introduces pointers and memory management. - It provides a foundation
for understanding data structures. - It helps explain how software
interacts with computer hardware.

### 1.2 Compiler and execution process

A compiler translates source code into a form the computer can execute.

Typical stages: 1. **Preprocessing:** handles directives such as
`#include` and macros. 2. **Compilation:** translates C source into
assembly or an intermediate form. 3. **Assembly:** creates object code.
4. **Linking:** combines object files and required libraries into an
executable. 5. **Execution:** the operating system runs the executable.

Example compile command using GCC:

``` bash
gcc main.c -o main
```

Run on Windows:

``` powershell
.\main.exe
```

Run on Linux/macOS:

``` bash
./main
```

### 1.3 Basic structure of a C program

``` c
#include <stdio.h>

int main(void) {
    printf("Hello, world!\n");
    return 0;
}
```

-   `#include <stdio.h>` makes standard input/output declarations
    available.
-   `main` is the program's entry-point function.
-   `{ }` enclose a block.
-   `printf` displays formatted output.
-   `return 0` conventionally indicates successful completion.

### 1.4 Comments

Comments explain code and are ignored by the compiler.

``` c
// Single-line comment

/*
   Multi-line comment
*/
```

### 1.5 Tokens and identifiers

Tokens are the smallest meaningful elements in a C program: keywords,
identifiers, constants, string literals, and operators.

An **identifier** is a name given to a variable, function, or other
program element.

Rules: - May contain letters, digits, and underscores. - Cannot begin
with a digit. - Cannot be a C keyword. - C is case-sensitive (`total`
and `Total` are different).

### 1.6 Variables and constants

A variable is a named memory location whose value can change.

``` c
int age = 20;
age = 21;
```

A constant is a value intended not to change during the relevant part of
a program.

``` c
const double PI = 3.14159;
```

### 1.7 Common data types

  Type       Typical use                   Example
  ---------- ----------------------------- ----------------------
  `char`     character / small integer     `'A'`
  `int`      whole numbers                 `25`
  `float`    decimal values                `3.5f`
  `double`   more precise decimal values   `3.14159`
  `void`     no value / no return value    `void display(void)`

Exact sizes depend on the implementation. Use `sizeof(type)` to check
sizes on your system.

### 1.8 Input and output

``` c
#include <stdio.h>

int main(void) {
    int age;

    printf("Enter age: ");
    scanf("%d", &age);

    printf("Age = %d\n", age);
    return 0;
}
```

Common format specifiers: - `%d` -- `int` - `%f` -- `float` when used
with `printf` - `%lf` -- `double` with `scanf` - `%c` -- character -
`%s` -- character string - `%zu` -- `size_t`, often used for `sizeof`

`scanf` usually needs the address of a variable, hence `&age`. For a
character array used as a string, the array name is passed without `&`.

### 1.9 Operators

-   Arithmetic: `+ - * / %`
-   Relational: `== != < > <= >=`
-   Logical: `&& || !`
-   Assignment: `= += -= *= /=`
-   Increment/decrement: `++ --`
-   Address and dereference: `& *`
-   Conditional operator: `condition ? value1 : value2`

Integer division discards the fractional part: `7 / 2` evaluates to `3`
when both operands are integers.

### 1.10 Type conversion

**Implicit conversion** happens automatically according to C's
conversion rules.

**Explicit conversion** uses a cast:

``` c
int total = 5, count = 2;
double average = (double) total / count;
```

Without the cast, integer division would produce `2`.

### Viva questions

1.  **What is C?** A general-purpose procedural programming language.
2.  **What is a compiler?** A program that translates source code into
    another form, typically machine code or object code.
3.  **What is the purpose of `main`?** It is the entry point where
    execution of a hosted C program begins.
4.  **Why include `stdio.h`?** It declares standard input/output
    functions such as `printf` and `scanf`.
5.  **What is the difference between a variable and a constant?** A
    variable can be changed; a constant-qualified object is not
    modifiable through that identifier.
6.  **What does `sizeof` do?** It gives the size in bytes of a type or
    object.
7.  **What is the difference between `=` and `==`?** Assignment versus
    equality comparison.
8.  **Why use `(double)` in an average calculation?** To make the
    division use floating-point arithmetic.

------------------------------------------------------------------------
