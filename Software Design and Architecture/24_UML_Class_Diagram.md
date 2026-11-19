# IDE202 Notes – Module 24: UML Class Diagram

## Module 24: UML Class Diagram

### 24.1 Purpose

A class diagram describes classes, their attributes, operations, and
relationships.

### 24.2 Class notation

A class is commonly drawn as a rectangle divided into: 1. Class name. 2.
Attributes. 3. Operations/methods.

Example:

``` text
+---------------------------+
|          Student          |
+---------------------------+
| - studentId: int          |
| - name: String            |
+---------------------------+
| + registerItem(): void    |
| + viewItems(): void       |
+---------------------------+
```

### 24.3 Visibility

-   `+` public.
-   `-` private.
-   `#` protected.
-   `~` package visibility.

### 24.4 Relationships

-   Association: a general connection between classes.
-   Aggregation: a whole--part relationship where parts can exist
    independently.
-   Composition: stronger ownership; the part's lifecycle is tied to the
    whole in the model.
-   Generalization/inheritance: one class specializes another.
-   Dependency: one element uses or depends on another.

### 24.5 Multiplicity

Multiplicity describes how many objects may participate: - `1`: exactly
one. - `0..1`: zero or one. - `*` or `0..*`: zero or many. - `1..*`: one
or many.

### Viva questions

1.  **What does a class diagram show?** Classes, attributes, methods,
    and relationships.
2.  **What is an attribute?** Data belonging to a class.
3.  **What is an operation?** Behaviour or a method provided by a class.
4.  **What does `+` mean?** Public visibility.
5.  **What does `-` mean?** Private visibility.
6.  **What is multiplicity?** The number of objects that can participate
    in a relationship.
7.  **Difference between aggregation and composition?** Composition
    represents stronger lifecycle ownership than aggregation.

------------------------------------------------------------------------
