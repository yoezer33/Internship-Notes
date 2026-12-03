# C exercises (IDE202, E08)

| File | Topic |
|---|---|
| 01_pointers.c | swap through pointers, pointer arithmetic, two-pointer reversal, pointer to pointer |
| 02_dynamic_memory.c | malloc, realloc, calloc, free; heap strings; array of structures |
| 03_file_handling.c | text and binary file I/O, append mode, missing-file error handling |
| 04_bug_hunt.c | debugging exercise with deliberate bugs |

## Compile and run

```
gcc -Wall -Wextra -std=c11 -g -fsanitize=address,undefined 01_pointers.c -o 01_pointers
./01_pointers
```

`bash run_all.sh` does this for all four files and writes `c_runlog.txt`.

## About 04_bug_hunt.c

The file contains two deliberate bugs:
- Bug A (line 8): loop runs to `i <= 5` on a 5-element array, a heap-buffer-overflow. AddressSanitizer stops the program here.
- Bug B (line 16): reads memory after `free`. GCC reports this at compile time (`-Wuse-after-free`), but the program never reaches it at run time because Bug A stops it first.

This file is the only one expected to produce a warning or sanitizer error.