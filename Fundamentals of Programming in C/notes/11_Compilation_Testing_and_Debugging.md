# IDE202 Notes – Module 11: Compilation, Testing, and Debugging

## Module 11: Compilation, Testing, and Debugging

### 11.1 Compile-time errors

Errors detected during translation, such as syntax errors, undeclared
identifiers, or incompatible declarations.

### 11.2 Runtime errors

Problems that occur while the program runs, such as invalid memory
access or division by zero for integer operands.

### 11.3 Logical errors

The program runs but produces an incorrect result because the algorithm
or logic is wrong.

### 11.4 Debugging

Debugging is the process of identifying, understanding, and correcting
defects.

Useful techniques: - Read compiler warnings. - Reproduce the problem. -
Use small test cases. - Print intermediate values. - Trace variables. -
Use a debugger. - Test boundary cases after fixing the issue.

### 11.5 GCC warnings

A useful development command is:

``` bash
gcc -Wall -Wextra -Wpedantic -g main.c -o main
```

Warnings help reveal suspicious code. `-g` includes debugging
information.

### 11.6 GDB basics

Typical commands: - `gdb ./main` -- start GDB with an executable. -
`break main` -- set a breakpoint at `main`. - `run` -- run the
program. - `next` -- execute the next source line without stepping into
a function. - `step` -- step into a function. - `print variable` --
inspect a variable. - `continue` -- continue execution. - `backtrace` --
show the call stack. - `quit` -- exit GDB.

### 11.7 Testing

-   Normal cases: typical expected inputs.
-   Boundary cases: minimum, maximum, empty, or edge values.
-   Invalid cases: inputs outside the permitted range.
-   Regression tests: rerun earlier tests after making a change.

### Viva questions

1.  **What is debugging?** Finding and correcting defects in a program.
2.  **Difference between syntax and logical errors?** Syntax errors
    violate language rules; logical errors produce incorrect behaviour
    despite successful compilation.
3.  **What is a breakpoint?** A location where a debugger pauses
    execution.
4.  **What does `-g` do?** Adds debugging information to the executable.
5.  **Why test boundary values?** Errors often occur at limits and edge
    conditions.
6.  **What is regression testing?** Retesting existing behaviour after a
    change.

------------------------------------------------------------------------

# PART II -- DATA STRUCTURES AND ALGORITHMS
