# IDE202 Notes – Module 2: Problem Solving, Algorithms, and Flowcharts

## Module 2: Problem Solving, Algorithms, and Flowcharts

### 2.1 Problem-solving process

1.  Understand the problem.
2.  Identify inputs and expected outputs.
3.  Identify constraints and special cases.
4.  Design an algorithm.
5.  Represent it using pseudocode or a flowchart.
6.  Implement the solution.
7.  Compile and test.
8.  Debug and improve it.

### 2.2 Algorithm

An algorithm is a finite, ordered set of clear steps for solving a
problem.

A good algorithm should have: - Clearly defined inputs and outputs. -
Unambiguous steps. - A finite stopping point. - Steps that can be
carried out. - Correct results for valid inputs.

### 2.3 Pseudocode

Pseudocode describes an algorithm in structured, human-readable language
without requiring exact programming syntax.

Example -- add two numbers:

``` text
START
  INPUT a, b
  sum = a + b
  OUTPUT sum
STOP
```

### 2.4 Flowchart symbols

-   Oval: start or end.
-   Rectangle: process or calculation.
-   Parallelogram: input or output.
-   Diamond: decision.
-   Arrow: direction of flow.

### 2.5 Dry run / tracing

A dry run means manually following code and recording how variables
change.

Example:

``` c
int total = 0;
for (int i = 1; i <= 3; i++) {
    total += i;
}
```

  Iteration     `i`   `total` after addition
  ----------- ----- ------------------------
  1               1                        1
  2               2                        3
  3               3                        6

Final value: `total = 6`.

### Viva questions

1.  **What is an algorithm?** A finite sequence of clear steps to solve
    a problem.
2.  **What is pseudocode?** A language-independent description of an
    algorithm.
3.  **What is a flowchart?** A graphical representation of an algorithm.
4.  **What is a dry run?** Manually tracing a program to understand
    variable changes and output.
5.  **Why identify edge cases?** To make sure the solution handles
    unusual but valid inputs.

------------------------------------------------------------------------
