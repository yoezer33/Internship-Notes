# IDE202 Notes – Module 6: Strings and Character Arrays

## Module 6: Strings and Character Arrays

### 6.1 What is a string in C?

C does not have a built-in string type. A string is represented by a
character array ending with the null character `'\0'`.

``` c
char name[] = "Tandin";
```

The array contains the visible characters plus the terminating null
character.

### 6.2 Null terminator

`'\0'` marks the end of a C string. It is not the same as the character
`'0'`.

``` c
char word[4] = {'C', 'a', 't', '\0'};
```

### 6.3 Reading strings

`scanf("%s", name)` reads a word only until whitespace. It can overflow
a destination array if no width limit is used.

For a line of input, use `fgets`:

``` c
char name[50];

printf("Enter your name: ");
if (fgets(name, sizeof name, stdin) != NULL) {
    printf("%s", name);
}
```

`fgets` may retain the newline if there is room in the array.

### 6.4 Common string functions

Include `<string.h>`.

-   `strlen(s)` -- number of characters before `'\0'`.
-   `strcpy(destination, source)` -- copies a string; destination must
    have enough space.
-   `strcat(destination, source)` -- appends a string; destination must
    have enough space.
-   `strcmp(a, b)` -- compares strings; returns zero if equal, negative
    or positive otherwise.

Example:

``` c
#include <stdio.h>
#include <string.h>

int main(void) {
    char first[30] = "Hello";
    char second[] = " World";

    strcat(first, second);
    printf("%s\n", first);
    printf("Length: %zu\n", strlen(first));
    return 0;
}
```

### 6.5 Comparing strings

Do not compare string contents using `==`. That compares pointer values
in many string expressions, not the characters.

Use:

``` c
if (strcmp(first, second) == 0) {
    printf("Same");
}
```

### 6.6 Common mistakes

-   Forgetting space for the null terminator.
-   Writing beyond the array's capacity.
-   Using `==` to compare string contents.
-   Assuming `%s` reads a full sentence.
-   Calling `strcpy` or `strcat` without enough destination capacity.

### Viva questions

1.  **What is a string in C?** A character sequence terminated by
    `'\0'`.
2.  **What is the null terminator?** The character that marks the end of
    a C string.
3.  **Is `'\0'` the same as `'0'`?** No. `'\0'` has value zero; `'0'` is
    the digit character.
4.  **What does `strlen` return?** The number of characters before the
    null terminator.
5.  **What does `strcmp` do?** Lexicographically compares two strings.
6.  **Why is `fgets` useful?** It can read spaces and limits the number
    of characters read.
7.  **Why can `strcpy` be unsafe?** It does not know the destination
    array's capacity.
8.  **How do you compare two strings?** Use `strcmp` and check whether
    the result is zero.

------------------------------------------------------------------------
