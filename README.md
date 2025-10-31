# Oserveroserver - Detailed Documentation

This document provides a comprehensive overview of the `oserveroserver` chat application, including its architecture, backend and frontend code, and setup instructions.

## High-Level Overview

The `oserveroserver` chat application is a client-server application that allows users to communicate in a chat room. The application consists of a C backend and an HTML/JavaScript frontend.

### Client-Server Architecture

The application follows a standard client-server model. The C backend acts as the server, and the HTML/JavaScript frontend acts as the client. The client and server communicate over a websocket connection.

### WebSocket-Based Communication

The use of websockets allows for real-time, bidirectional communication between the client and the server. The server can push messages to the client without the client having to poll for new data.

### SQLite Database

The server uses an SQLite database to store the chat history. This allows the server to send the chat history to new clients when they join the chat room.

## Project Structure

```
oserveroserver/
├── index.html
└── server.c
```

- `index.html`: The frontend of the application, containing the HTML, CSS, and JavaScript for the chat client.
- `server.c`: The backend of the application, containing the C code for the websocket server.

## Dependencies

The backend has the following dependencies:

- `libwebsockets`: A lightweight C library for websocket clients and servers.
- `sqlite3`: A C library for the SQLite database engine.
- `pthreads`: A POSIX threads library for multithreading.

## C Backend (`server.c`)

The backend is a single C file that implements a websocket server using the `libwebsockets` library. It also uses `sqlite3` for message persistence and `pthreads` for thread safety.

### Data Structures

#### `struct client`

This structure represents a connected client.

- `struct lws *wsi`: A pointer to the `libwebsockets` websocket instance.
- `char username[MAX_NAME_LEN]`: The client's username.
- `char role[MAX_ROLE_LEN]`: The client's role, which can be "READER", "WRITER", or "NONE".
- `struct client *next`: A pointer to the next client in a linked list.

### Functions

#### `add_client(struct lws *wsi)`

- **Purpose**: Adds a new client to the linked list of connected clients.
- **Parameters**:
  - `wsi`: The websocket instance of the new client.
- **Details**: This function is called when a new client establishes a websocket connection. It allocates memory for a new `client` struct, initializes it with default values ("Anonymous" username and "NONE" role), and adds it to the head of the `clients_head` linked list. The operation is protected by a mutex to ensure thread safety.

#### `remove_client(struct lws *wsi)`

- **Purpose**: Removes a client from the linked list.
- **Parameters**:
  - `wsi`: The websocket instance of the client to be removed.
- **Details**: This function is called when a client disconnects. It iterates through the linked list to find the client with the matching `wsi` and removes it, freeing the allocated memory. This operation is also protected by a mutex.

#### `find_client(struct lws *wsi)`

- **Purpose**: Finds a client in the linked list.
- **Parameters**:
  - `wsi`: The websocket instance of the client to find.
- **Returns**: A pointer to the `client` struct if found, otherwise `NULL`.
- **Details**: This function is used to retrieve a client's data when a message is received. It iterates through the linked list and returns a pointer to the matching `client` struct. The operation is protected by a mutex.

#### `count_roles(int *readers, int *writers)`

- **Purpose**: Counts the number of connected clients with "READER" and "WRITER" roles.
- **Parameters**:
  - `readers`: A pointer to an integer where the count of readers will be stored.
  - `writers`: A pointer to an integer where the count of writers will be stored.
- **Details**: This function iterates through the linked list of clients and increments the `readers` and `writers` counters based on the `role` of each client. The operation is protected by a mutex.

#### `collect_wsis(int *out_count)`

- **Purpose**: Collects all active websocket instances.
- **Parameters**:
  - `out_count`: A pointer to an integer where the number of collected `wsi`s will be stored.
- **Returns**: A dynamically allocated array of `lws` pointers.
- **Details**: This function is used to get a list of all connected clients for broadcasting messages. It first counts the number of clients, then allocates an array of `lws` pointers, and finally populates the array with the `wsi` of each client. The operation is protected by a mutex. The caller is responsible for freeing the returned array.

#### `init_db(const char *filename)`

- **Purpose**: Initializes the SQLite database.
- **Parameters**:
  - `filename`: The path to the SQLite database file.
- **Returns**: `0` on success, `-1` on failure.
- **Details**: This function opens the SQLite database file, sets the journal mode to WAL for better concurrency, creates the `messages` table if it doesn't exist, and prepares the `insert_stmt` and `select_stmt` for later use. It also clears the `messages` table on startup.

#### `close_db()`

- **Purpose**: Closes the SQLite database.
- **Details**: This function finalizes the prepared SQL statements and closes the database connection. It's called when the server is shutting down.

#### `db_insert_message(const char *username, const char *message)`

- **Purpose**: Inserts a message into the database.
- **Parameters**:
  - `username`: The username of the sender.
  - `message`: The message content.
- **Returns**: `0` on success, `-1` on failure.
- **Details**: This function binds the `username` and `message` to the prepared `insert_stmt` and executes it.

#### `db_get_history_snapshot(int limit)`

- **Purpose**: Retrieves the most recent messages from the database.
- **Parameters**:
  - `limit`: The maximum number of messages to retrieve.
- **Returns**: A dynamically allocated string containing the message history, or `NULL` on failure.
- **Details**: This function executes the prepared `select_stmt` to get the last `limit` messages from the database. It then formats these messages into a single string, with each message on a new line. The caller is responsible for freeing the returned string.

#### `broadcast_counts()`

- **Purpose**: Broadcasts the current number of readers and writers to all clients.
- **Details**: This function calls `count_roles` to get the current counts, formats them into a "SYSTEM_COUNTS:readers:writers" string, and then calls `broadcast_text` to send this string to all clients.

#### `send_to_client(struct client *c, const char *msg)`

- **Purpose**: Sends a message to a specific client.
- **Parameters**:
  - `c`: A pointer to the `client` struct of the recipient.
  - `msg`: The message to send.
- **Details**: This function sends the given message to the client specified by the `c` parameter.

#### `broadcast_text(const char *message)`

- **Purpose**: Broadcasts a message to all connected clients.
- **Parameters**:
  - `message`: The message to broadcast.
- **Details**: This function gets a list of all connected clients using `collect_wsis` and then sends the message to each client.

#### `active_readers()`

- **Purpose**: Returns the number of active readers.
- **Returns**: The number of clients with the "READER" role.

#### `active_writers()`

- **Purpose**: Returns the number of active writers.
- **Returns**: The number of clients with the "WRITER" role.

#### `can_admit_as_reader()`

- **Purpose**: Checks if a new reader can be admitted.
- **Returns**: `1` if a new reader can be admitted, `0` otherwise.
- **Details**: A new reader can be admitted only if there are no active writers.

#### `can_admit_as_writer()`

- **Purpose**: Checks if a new writer can be admitted.
- **Returns**: `1` if a new writer can be admitted, `0` otherwise.
- **Details**: A new writer can be admitted only if there are no active readers or writers.

#### `handle_username_change(struct client *c, const char *msg)`

- **Purpose**: Handles a username change request from a client.
- **Parameters**:
  - `c`: A pointer to the `client` struct of the client who sent the request.
  - `msg`: The message containing the new username.
- **Details**: This function parses the new username from the message and updates the client's `username` field.

#### `handle_role_request(struct client *c, const char *msg)`

- **Purpose**: Handles a role request from a client.
- **Parameters**:
  - `c`: A pointer to the `client` struct of the client who sent the request.
  - `msg`: The message containing the requested role.
- **Details**: This function parses the requested role from the message and, if the role can be admitted, updates the client's `role` field, sends the chat history to the client, confirms the role to the client, and broadcasts a system message to all clients. If the role cannot be admitted, it sends a "ROLE_DENIED" message to the client.

#### `handle_history_request(struct client *c)`

- **Purpose**: Handles a history request from a client.
- **Parameters**:
  - `c`: A pointer to the `client` struct of the client who sent the request.
- **Details**: This function retrieves the chat history from the database and sends it to the client.

#### `handle_chat_message(struct client *c, const char *msg)`

- **Purpose**: Handles a chat message from a client.
- **Parameters**:
  - `c`: A pointer to the `client` struct of the client who sent the message.
  - `msg`: The message content.
- **Details**: This function checks if the client has the "WRITER" role. If so, it formats the message with the client's username and a timestamp, inserts it into the database, and broadcasts it to all clients. If the client does not have the "WRITER" role, it sends an error message to the client.

#### `handle_receive(struct lws *wsi, void *in, size_t len)`

- **Purpose**: Handles a received message from a client.
- **Parameters**:
  - `wsi`: The websocket instance of the client who sent the message.
  - `in`: A pointer to the message data.
  - `len`: The length of the message data.
- **Details**: This function is called when a message is received from a client. It parses the message and calls the appropriate handler function based on the message content.

#### `handle_connection_closed(struct lws *wsi)`

- **Purpose**: Handles a client disconnection.
- **Parameters**:
  - `wsi`: The websocket instance of the client who disconnected.
- **Details**: This function is called when a client disconnects. It removes the client from the linked list and, if the client was a writer, broadcasts a system message to all clients.

#### `ws_callback(...)`

- **Purpose**: The main websocket callback function.
- **Details**: This function is the heart of the websocket server. It handles various events, including:
  - `LWS_CALLBACK_ESTABLISHED`: A new client has connected. Calls `add_client`.
  - `LWS_CALLBACK_RECEIVE`: A message has been received from a client. Calls `handle_receive`.
  - `LWS_CALLBACK_CLOSED`: A client has disconnected. Calls `handle_connection_closed`.

#### `main(int argc, char **argv)`

- **Purpose**: The entry point of the application.
- **Details**: This function initializes the database, sets up the `libwebsockets` context, and enters a loop to service the websocket connections.

## HTML and JavaScript Frontend (`index.html`)

The frontend is a single HTML file with inline CSS and JavaScript. It provides the user interface for the chat application.

### HTML Structure

The HTML is structured as follows:

- A modal for joining the chat, where the user can enter their username and select a role.
- A main chat window with a status bar, a message display area, a text input area, and a send button.
- A "Download Chat" button.
- A character count for the text input area.

### JavaScript Functionality

The JavaScript code handles the following:

- **WebSocket Connection**: It establishes a WebSocket connection to the server and handles the `onopen`, `onmessage`, `onclose`, and `onerror` events.
- **DOM Manipulation**: It dynamically updates the chat window with new messages, updates the status display, and manages the visibility of the join modal.
- **User Interaction**: It handles user input, button clicks, and role selection.
- **Message Formatting**: It formats and displays messages, distinguishing between system messages and user messages.
- **Role-Based UI**: It enables or disables the message input field and send button based on the user's role.
- **Chat History Download**: It allows the user to download the chat history as a text file.

## How to Run

### Prerequisites

- A C compiler (e.g., GCC)
- `libwebsockets` library
- `sqlite3` library
- `pkg-config`

### Compilation

To compile the server, run the following command in the `oserveroserver` directory:

```bash
gcc -o server server.c $(pkg-config --cflags --libs libwebsockets sqlite3) -lpthread
```

### Running the Server

To run the server, execute the following command in the `oserveroserver` directory:

```bash
./server
```

The server will start on port 8080.

### Opening the Client

To open the client, open the `index.html` file in a web browser.
