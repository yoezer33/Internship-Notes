# IDE202 Notes – Module 27: Client, Server, HTTP, and REST

## Module 27: Client, Server, HTTP, and REST

### 27.1 What is an API?

An API (Application Programming Interface) defines how software
components communicate through agreed operations and data formats.

A web API allows a client to communicate with a server over a network,
often using HTTP.

### 27.2 Client and server

-   Client: sends a request, such as a browser or frontend application.
-   Server: receives requests, applies logic, and sends responses.
-   Database: stores persistent data used by the server.

### 27.3 HTTP request and response

A request commonly contains: - Method. - URL/path. - Headers. - Optional
body.

A response commonly contains: - Status code. - Headers. - Optional body.

### 27.4 Common HTTP methods

-   `GET`: retrieve a resource.
-   `POST`: submit data or request creation/action.
-   `PUT`: replace a resource representation.
-   `PATCH`: partially modify a resource.
-   `DELETE`: delete a resource.

### 27.5 Common status codes

-   `200 OK`: request succeeded.
-   `201 Created`: resource created.
-   `204 No Content`: succeeded with no response body.
-   `400 Bad Request`: request is invalid.
-   `401 Unauthorized`: authentication is missing or invalid.
-   `403 Forbidden`: caller is not allowed to perform the action.
-   `404 Not Found`: resource not found.
-   `409 Conflict`: request conflicts with current resource state.
-   `500 Internal Server Error`: unexpected server failure.

### 27.6 What is REST?

REST (Representational State Transfer) is an architectural style for
distributed systems. RESTful APIs commonly use resources identified by
URLs and standard HTTP semantics.

Common REST constraints include: - Client--server separation. -
Stateless requests. - Cacheability. - Uniform interface. - Layered
system. - Optional code-on-demand constraint.

**Stateless** means each request contains the information needed to
understand it; the server does not rely on hidden conversational session
state to interpret the request.

### 27.7 Example endpoints

For an item-management API: - `GET /api/items` -- list items. -
`GET /api/items/15` -- retrieve item 15. - `POST /api/items` -- create
an item. - `PATCH /api/items/15` -- update part of item 15. -
`DELETE /api/items/15` -- delete item 15, if permitted by the
application's rules.

### 27.8 JSON

JSON is a text-based data format commonly used in web APIs.

``` json
{
  "itemId": 15,
  "itemName": "Black suitcase",
  "status": "Stored"
}
```

### Viva questions

1.  **What is an API?** A defined interface through which software
    components communicate.
2.  **What is HTTP?** A protocol used for web communication.
3.  **What is REST?** An architectural style for networked applications.
4.  **What does GET do?** Retrieves a resource.
5.  **What does POST commonly do?** Submits data, often to create a
    resource or trigger an operation.
6.  **What does 404 mean?** The requested resource was not found.
7.  **Difference between 401 and 403?** 401 indicates missing or invalid
    authentication; 403 means the request is understood but access is
    not permitted.
8.  **What is JSON?** A text-based data interchange format.
9.  **What does stateless mean in REST?** Each request carries the
    information needed to process it independently of hidden server-side
    conversational state.

------------------------------------------------------------------------

# PART VI -- APPLYING THE CONCEPTS TO THE CAPSTONE
