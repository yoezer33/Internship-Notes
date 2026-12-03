# DSA evidence (IDE202, E06)

Six C programs covering linked list, stack, queue, binary search tree, searching, sorting, hash table, heap, graph and stack applications.

| File | Topic | Tests |
|---|---|---|
| ds_evidence.c | linked list, stack, queue, BST, linear and binary search | 38 |
| 02_sorting.c | bubble, selection, insertion, merge, quick sort with comparison counts | 41 |
| 03_hash_table.c | chaining, collisions, resizing | 21 |
| 04_heap.c | min-heap, heap sort, priority queue | 12 |
| 05_graph.c | BFS, DFS, shortest path, connected components | 11 |
| 06_stack_applications.c | bracket matching, infix to postfix, postfix evaluation | 22 |
| **Total** | | **145** |

`test_util.h` is a small shared test harness (CHECK macro and summary) included by files 02 to 06. Keep it in the same folder.

## Compile and run

```
gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 02_sorting.c -o 02_sorting
./02_sorting
```

Repeat for each file. Sanitizers need Linux, macOS or WSL (they are not supported by MinGW on Windows).

`run_log.txt` holds the compile commands and full output of one run of all six programs.