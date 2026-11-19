# IDE202 Notes – Module 20: Introduction to Software Design and Architecture

## Module 20: Introduction to Software Design and Architecture

### 20.1 Software design

Software design describes how a system will be structured and how its
components will work together to meet requirements.

### 20.2 Software architecture

Software architecture is the high-level organization of a software
system: its major components, responsibilities, relationships, and
important design decisions.

### 20.3 Architecture versus design

  -----------------------------------------------------------------------
  Architecture                        Detailed design
  ----------------------------------- -----------------------------------
  High-level structure                Detailed component and class
                                      behaviour

  Defines major components and        Defines algorithms, methods, and
  boundaries                          data details

  Guides system-wide decisions        Guides implementation decisions
  -----------------------------------------------------------------------

### 20.4 Functional and non-functional requirements

-   Functional requirements describe what the system should do.
-   Non-functional requirements describe quality attributes or
    constraints, such as performance, usability, reliability, security,
    and maintainability.

Example for a luggage-management system: - Functional: a student can
register an item. - Functional: an operator can record item
collection. - Non-functional: only authorized users can view protected
records. - Non-functional: the interface should work on common mobile
screens.

### 20.5 Separation of Concerns (SoC)

Separation of Concerns means dividing a system into parts, each
responsible for a distinct concern.

Benefits: - Easier maintenance. - Less duplication. - Easier testing. -
Reduced coupling. - Clearer responsibilities.

### 20.6 Cohesion and coupling

-   **Cohesion:** how closely related the responsibilities within a
    module are. High cohesion is generally desirable.
-   **Coupling:** how strongly modules depend on one another. Lower
    coupling is generally desirable.

### Viva questions

1.  **What is software architecture?** The high-level structure and
    major design decisions of a software system.
2.  **What is software design?** The plan for how the system's
    components and details will be implemented.
3.  **What is SoC?** Separating distinct responsibilities into different
    parts.
4.  **What is cohesion?** How closely related a module's
    responsibilities are.
5.  **What is coupling?** The degree of dependency between modules.
6.  **What is a functional requirement?** A statement of what the system
    must do.
7.  **What is a non-functional requirement?** A quality attribute or
    constraint on the system.

------------------------------------------------------------------------
