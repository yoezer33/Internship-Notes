# IDE202 Notes – Module 26: UML Sequence Diagram

## Module 26: UML Sequence Diagram

### 26.1 Purpose

A sequence diagram shows how actors and system objects exchange messages
in time order for a particular scenario.

### 26.2 Main elements

-   Actor: external role interacting with the system.
-   Participant/object: system element taking part.
-   Lifeline: dashed vertical line showing a participant's existence in
    the interaction.
-   Message: communication between participants.
-   Activation: period during which a participant is performing an
    action.
-   Return message: response from a call.

### 26.3 Example: registering an item

Participants: 1. Student. 2. Frontend. 3. Backend API. 4. Database.

Sequence: 1. Student submits item details. 2. Frontend sends a
registration request. 3. Backend validates the request. 4. Backend asks
the database to save the item. 5. Database confirms the save. 6. Backend
returns the result. 7. Frontend displays confirmation.

### Viva questions

1.  **What does a sequence diagram show?** Messages exchanged between
    participants in time order.
2.  **What is a lifeline?** The vertical line representing a participant
    over time.
3.  **What is a message?** A communication or call between participants.
4.  **Why use a sequence diagram?** To explain the flow of a use case
    and the order of interactions.
5.  **How is a sequence diagram different from a class diagram?**
    Sequence diagrams show interactions over time; class diagrams show
    static structure.

------------------------------------------------------------------------

# PART V -- WEB APIs AND REST
