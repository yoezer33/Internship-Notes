# IDE202 Notes – Module 10: File Handling in C

## Module 10: File Handling in C

### 10.1 What is file handling?

File handling allows a program to store and retrieve information from
files, so data can remain available after the program ends.

### 10.2 File pointer

C uses a `FILE` pointer to work with a stream.

``` c
FILE *file;
```

Include `<stdio.h>`.

### 10.3 Opening a file

``` c
FILE *file = fopen("data.txt", "w");
if (file == NULL) {
    perror("Could not open file");
    return 1;
}
```

Common modes: - `"r"` -- read an existing file. - `"w"` -- write;
creates or truncates a file. - `"a"` -- append; creates if needed. -
`"r+"` -- read and write an existing file. - `"w+"` -- read and write;
creates or truncates. - `"a+"` -- read and append.

Binary modes add `b`, such as `"rb"` or `"wb"`.

### 10.4 Writing

``` c
fprintf(file, "Student ID: %d\n", 101);
```

### 10.5 Reading

``` c
char line[100];
while (fgets(line, sizeof line, file) != NULL) {
    printf("%s", line);
}
```

### 10.6 Closing

``` c
fclose(file);
```

Always close a successfully opened file when finished.

### 10.7 Error handling

Check whether `fopen` returns `NULL`, and check return values from
read/write operations when correctness matters. Use `perror` to print a
system error message.

### Viva questions

1.  **Why use file handling?** To store data persistently.
2.  **What is `FILE *`?** A pointer used to manage a C file stream.
3.  **What does `fopen` do?** Opens a file stream.
4.  **What does mode `w` mean?** Open for writing, creating or
    truncating the file.
5.  **What does mode `a` mean?** Open for appending.
6.  **Why check for `NULL`?** Opening may fail.
7.  **Why use `fclose`?** To close the stream and ensure buffered output
    is handled.
8.  **What does `fgets` do?** Reads a line or a bounded sequence of
    characters from a stream.

------------------------------------------------------------------------
