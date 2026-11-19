# IDE202 Notes – Module 7: Pointers and Memory Addresses

## Module 7: Pointers and Memory Addresses

### 7.1 What is a pointer?

A pointer is a variable that stores the address of an object or
function.

``` c
int number = 25;
int *ptr = &number;
```

-   `number` stores the value `25`.
-   `&number` means the address of `number`.
-   `ptr` stores that address.
-   `*ptr` accesses the object at the stored address (dereferencing).

### 7.2 Address-of and dereference operators

-   `&` obtains an object's address.
-   `*` in a declaration indicates a pointer type.
-   `*` in an expression dereferences a pointer.

``` c
printf("%d\n", *ptr);  // prints 25
*ptr = 40;             // changes number to 40
```

### 7.3 Pointer declaration

``` c
int *p;
char *letter;
double *measurement;
```

A pointer should be initialized before it is dereferenced. A null
pointer represents that it does not currently point to a valid object.

``` c
int *p = NULL;
```

Never dereference `NULL`.

### 7.4 Pointers and functions

Pointers allow a function to access or modify an object owned by its
caller.

``` c
void update(int *value) {
    *value = 99;
}

int main(void) {
    int score = 10;
    update(&score);
    printf("%d\n", score);  // 99
    return 0;
}
```

### 7.5 Pointers and arrays

In many expressions, an array name is converted to a pointer to its
first element.

``` c
int values[] = {10, 20, 30};
int *p = values;

printf("%d\n", *(p + 1));  // 20
```

Pointer arithmetic advances in units of the pointed-to type. `p + 1`
points to the next `int`, not necessarily the next byte.

### 7.6 Pointer risks

-   Uninitialized pointer: contains an indeterminate value.
-   Null pointer dereference: invalid access.
-   Dangling pointer: points to an object whose lifetime has ended.
-   Out-of-bounds pointer arithmetic: moves outside permitted array
    bounds.
-   Memory leak: allocated memory is no longer reachable and was not
    released.

### Viva questions

1.  **What is a pointer?** A variable that stores an address.
2.  **What does `&` do?** Returns the address of an object.
3.  **What does `*` do?** Dereferences a pointer to access the
    pointed-to object.
4.  **What is a null pointer?** A pointer value that is guaranteed not
    to point to an object or function.
5.  **What is pointer arithmetic?** Arithmetic on pointers within the
    permitted bounds of an array object.
6.  **How can a function modify a caller's variable?** Receive a pointer
    to that variable and dereference it.
7.  **What is a dangling pointer?** A pointer that refers to an object
    whose lifetime has ended.
8.  **Why initialize pointers?** To avoid using indeterminate pointer
    values.

------------------------------------------------------------------------
