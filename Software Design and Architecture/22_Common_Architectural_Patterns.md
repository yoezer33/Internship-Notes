# IDE202 Notes – Module 22: Common Architectural Patterns

## Module 22: Common Architectural Patterns

### 22.1 Model--View--Controller (MVC)

MVC separates: - **Model:** application data and domain rules. -
**View:** user interface. - **Controller:** handles input and
coordinates between model and view.

### 22.2 Client--server architecture

A client requests services or data from a server. A browser or mobile
application may act as the client; an API server handles requests and
accesses data.

### 22.3 Monolithic architecture

An application is deployed as one main unit. It can be straightforward
to develop and deploy initially, but parts may become tightly coupled if
boundaries are not maintained.

### 22.4 Microservices

An application is split into independently deployable services, often
organized around business capabilities. This can support independent
scaling and deployment but adds operational complexity, network
communication, and distributed-data challenges.

### 22.5 Choosing an architecture

Consider system size, team skills, deployment needs, scaling,
reliability, maintainability, security, and operational capacity. A more
complex architecture is not automatically better.

### Viva questions

1.  **What is MVC?** An architectural pattern separating model, view,
    and controller responsibilities.
2.  **What is the model?** The data and domain logic.
3.  **What is the view?** The user-facing presentation.
4.  **What is the controller?** The component coordinating user input
    and application actions.
5.  **What is client--server architecture?** Clients request services
    from servers.
6.  **What is a monolith?** An application delivered as one main
    deployable unit.
7.  **What are microservices?** Independently deployable services
    organized around capabilities.
8.  **Are microservices always better?** No; they introduce additional
    distributed-system complexity.

------------------------------------------------------------------------

# PART IV -- UML AND SYSTEM MODELLING
