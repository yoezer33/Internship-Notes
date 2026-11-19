# IDE202 Notes – Module 28: Student Luggage Management System

## Module 28: Student Luggage Management System

### 28.1 Problem and purpose

A student luggage-management system helps manage belongings stored in a
hostel or college luggage room. It can record item details, ownership,
storage location, verification, and handover.

### 28.2 Main user roles

-   Student: registers items and views their own records.
-   Operator: receives, verifies, stores, and hands over items.
-   Administrator: manages users, locations, access, and reports.

The exact permissions should be defined by the project's requirements.

### 28.3 Example functional requirements

-   A student can sign in.
-   A student can register an item.
-   The system can store item details and photos.
-   An operator can verify an item's record.
-   An operator can record storage and collection.
-   An administrator can manage locations and view reports.

### 28.4 Example non-functional requirements

-   Usability on mobile devices.
-   Appropriate access control.
-   Reliable data storage.
-   Maintainable code.
-   Clear error messages.
-   Reasonable response time.

### 28.5 Example system flow

**Item registration:** 1. Student signs in. 2. Student enters item
information. 3. Frontend validates required fields. 4. Backend validates
the request and user permissions. 5. Database stores the item record. 6.
System returns a confirmation and, if designed, a QR identifier.

**Item handover:** 1. Operator signs in. 2. Operator scans or searches
for the item's QR identifier. 3. Backend retrieves the corresponding
record. 4. Operator checks the record and applicable ownership
information. 5. Operator records the handover. 6. System updates the
item's status and records the transaction.

A QR code should identify a record or secure reference; it should not
expose private student information directly.

### 28.6 Possible database entities

A possible design may include: - `Student` - `User` - `Role` - `Item` -
`ItemPhoto` - `Location` - `StorageTransaction` - `Handover` -
`Complaint`

The actual schema depends on the final requirements.

### 28.7 Primary and foreign keys

-   Primary key: uniquely identifies a row in a table.
-   Foreign key: references a key in another table and helps enforce
    relationships.

Example: `Item.student_id` may reference `Student.student_id`.

### 28.8 Relationships

Examples: - One student may register many items. - One item may have
multiple photos. - One location may contain many stored items. - One
item may have multiple transaction records over time.

These relationships should be checked against the actual workflow and
business rules.

### 28.9 Validation and authorization

-   Validation checks whether submitted data is acceptable.
-   Authentication establishes who the user is.
-   Authorization checks what that authenticated user is allowed to do.

Never rely only on frontend checks for permissions; the backend must
enforce authorization.

### 28.10 Testing the system

-   Unit testing: test a small function or module.
-   Integration testing: test communication between modules, such as
    frontend and backend or backend and database.
-   System testing: test the complete application.
-   User Acceptance Testing (UAT): check whether the system meets user
    needs and agreed acceptance criteria.

Example test: - Given an authenticated student, - when they submit valid
item details, - then the system should create the item record and return
a successful response.

### Viva questions

1.  **What problem does the system solve?** It organizes the
    registration, storage, verification, and return of student
    belongings.
2.  **Who are the main users?** Students, operators, and administrators.
3.  **What is a QR code used for?** To identify or retrieve the relevant
    item record for verification.
4.  **Why should the QR code not contain private information?** It may
    be viewed or copied by others; sensitive details should remain
    protected by the application.
5.  **What is a primary key?** A field or set of fields that uniquely
    identifies a record.
6.  **What is a foreign key?** A field that references a key in another
    table.
7.  **What is authentication?** Establishing a user's identity.
8.  **What is authorization?** Determining what an authenticated user
    may do.
9.  **What is integration testing?** Testing whether connected
    components work together correctly.
10. **What is UAT?** User Acceptance Testing, which checks whether the
    system meets user needs and acceptance criteria.

------------------------------------------------------------------------
