# IDE202 Notes – Module 21: Layered Architecture

## Module 21: Layered Architecture

### 21.1 Definition

Layered architecture organizes a system into layers, each with a defined
responsibility. A common web application arrangement is:

1.  Presentation layer.
2.  Application or business-logic layer.
3.  Data-access layer.
4.  Database or persistence layer.

### 21.2 Presentation layer

Responsible for user interaction and displaying information.

Examples: - Login form. - Registration form. - Dashboard. - Buttons,
tables, and validation feedback.

### 21.3 Business/application layer

Contains application rules and coordinates use cases.

Examples: - Checking whether an item can be registered. - Verifying that
a user is authorized to collect an item. - Deciding which status
transition is allowed.

### 21.4 Data-access layer

Responsible for communicating with the database, such as running queries
and mapping results.

### 21.5 Database layer

Stores persistent records such as users, items, locations, and
transactions.

### 21.6 Request flow example

For registering an item: 1. Student fills in a form in the presentation
layer. 2. Frontend sends a request to the backend. 3. Backend validates
the request and applies business rules. 4. Data-access code saves the
record. 5. Database stores it. 6. Backend returns a response. 7.
Frontend displays the result.

### 21.7 Benefits

-   Clear responsibilities.
-   Easier testing and maintenance.
-   Components can be changed with fewer effects on unrelated layers.
-   Supports team collaboration.

### Viva questions

1.  **What is layered architecture?** Organizing a system into layers
    with separate responsibilities.
2.  **What does the presentation layer do?** Handles user interaction
    and display.
3.  **What does the business layer do?** Implements application rules
    and use cases.
4.  **What does the data-access layer do?** Handles database
    communication.
5.  **Why separate layers?** To improve maintainability, testing, and
    separation of concerns.

------------------------------------------------------------------------
