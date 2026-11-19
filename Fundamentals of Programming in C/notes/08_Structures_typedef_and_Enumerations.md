# IDE202 Notes – Module 8: Structures, `typedef`, and Enumerations

## Module 8: Structures, `typedef`, and Enumerations

### 8.1 What is a structure?

A structure (`struct`) groups related members, which may have different
data types, under one type.

``` c
struct Student {
    int id;
    char name[50];
    float mark;
};
```

### 8.2 Declaring and using a structure

``` c
struct Student student1;

student1.id = 101;
student1.mark = 85.5f;
```

Use the dot operator `.` to access a member through a structure object.

### 8.3 Initialization

``` c
struct Student student2 = {102, "Pema", 90.0f};
```

### 8.4 Pointer to a structure

Use the arrow operator `->` to access a member through a pointer.

``` c
struct Student *p = &student2;
printf("%d\n", p->id);
```

`p->id` is equivalent to `(*p).id`.

### 8.5 `typedef`

`typedef` creates an alias for a type.

``` c
typedef struct {
    int id;
    char name[50];
} Student;

Student s1;
```

### 8.6 Structure versus array

  Structure                          Array
  ---------------------------------- -------------------------------
  Members may have different types   Elements have one common type
  Access members by name             Access elements by index
  Represents a record/entity         Represents a sequence

### 8.7 Enumeration

An `enum` defines named integer constants.

``` c
enum Status {
    PENDING,
    APPROVED,
    COLLECTED
};
```

By default, the first enumerator is zero and subsequent values increase
by one.

### Viva questions

1.  **What is a structure?** A user-defined type grouping related
    members.
2.  **Why use structures?** To represent records containing different
    kinds of related data.
3.  **What does the dot operator do?** Accesses a member through a
    structure object.
4.  **What does `->` do?** Accesses a member through a pointer to a
    structure.
5.  **What is `typedef`?** It creates a type alias.
6.  **Difference between array and structure?** Array elements share a
    type; structure members can have different types.
7.  **What is an enum?** A type containing named integer constants.

------------------------------------------------------------------------
