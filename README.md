# oserver: A WebSocket-Based Chat Application

**oserver** is a real-time chat application that utilizes a C-based backend and a simple, intuitive frontend. The application is designed to be a learning tool for those interested in C programming, WebSocket communication, and multi-threaded application development. It is built with a focus on modularity, extensibility, and detailed documentation.

This document serves as a comprehensive guide to the **oserver** project, providing a deep dive into its architecture, a function-by-function breakdown of the C backend, and a step-by-step guide to getting the application up and running.

## Table of Contents

1.  [Project Overview](#project-overview)
2.  [Architecture](#architecture)
    *   [Backend](#backend)
    *   [Frontend](#frontend)
    *   [Database](#database)
    *   [WebSocket Protocol](#websocket-protocol)
3.  [Getting Started](#getting-started)
    *   [Prerequisites](#prerequisites)
    *   [Installation](#installation)
    *   [Compilation](#compilation)
    *   [Running the Server](#running-the-server)
4.  [Backend API Reference](#backend-api-reference)
    *   [`database.c`](#databasec)
        *   [`init_db`](#init_db)
        *   [`close_db`](#close_db)
        *   [`db_insert_message`](#db_insert_message)
        *   [`db_get_history_snapshot`](#db_get_history_snapshot)
    *   [`client.c`](#clientc)
        *   [`add_client`](#add_client)
        *   [`remove_client`](#remove_client)
        *   [`find_client`](#find_client)
        *   [`count_roles`](#count_roles)
        *   [`collect_wsis`](#collect_wsis)
    *   [`websocket.c`](#websocketc)
        *   [`ws_callback`](#ws_callback)
        *   [`broadcast_text`](#broadcast_text)
        *   [`send_to_client`](#send_to_client)
    *   [`server.c`](#serverc)
        *   [`main`](#main)
5.  [Frontend Overview](#frontend-overview)
6.  [Contributing](#contributing)
7.  [License](#license)

## Project Overview

The **oserver** project is a real-time chat application that allows multiple users to communicate with each other in a shared chatroom. The application is designed to be simple and easy to use, with a focus on providing a solid foundation for further development.

The project is divided into two main components: a C-based backend and a frontend built with HTML, CSS, and JavaScript. The backend is responsible for handling WebSocket connections, managing user sessions, and storing chat history in a SQLite database. The frontend provides a simple user interface for sending and receiving messages.

The application supports two user roles: "WRITER" and "READER". A "WRITER" can send messages to the chatroom, while a "READER" can only view the chat history and receive new messages. This role-based access control system is designed to provide a simple yet effective way to manage user permissions.

## Architecture

The **oserver** project is built on a client-server architecture, with a C-based backend and a web-based frontend. The backend and frontend communicate with each other using the WebSocket protocol, which allows for real-time, bidirectional communication between the client and the server.

### Backend

The backend is written in C and is responsible for handling WebSocket connections, managing user sessions, and storing chat history in a SQLite database. The backend is built on top of the following libraries:

*   **libwebsockets**: A lightweight, portable, and easy-to-use library for creating WebSocket servers and clients.
*   **sqlite3**: A small, fast, and reliable SQL database engine.
*   **pthreads**: A library for creating and managing threads, which is used to handle multiple client connections concurrently.

The backend is designed to be modular and extensible, with the codebase divided into the following modules:

*   **`database.c`**: This module is responsible for all interactions with the SQLite database, including initializing the database, inserting new messages, and retrieving chat history.
*   **`client.c`**: This module is responsible for managing client connections, including adding new clients, removing disconnected clients, and finding clients by their WebSocket instance.
*   **`websocket.c`**: This module contains the core WebSocket logic, including the WebSocket callback function, which is responsible for handling all incoming messages from clients.
*   **`server.c`**: This is the main entry point of the application, which is responsible for initializing the server, creating the WebSocket context, and running the main event loop.

### Frontend

The frontend is a simple, single-page web application built with HTML, CSS, and JavaScript. The frontend is responsible for establishing a WebSocket connection with the backend, sending and receiving messages, and displaying the chat history to the user.

The frontend is designed to be simple and easy to use, with a clean and intuitive user interface. The user interface consists of a chat window, where the user can view the chat history, and a text input field, where the user can type and send new messages.

### Database

The application uses a SQLite database to store the chat history. The database schema consists of a single table, `messages`, which has the following columns:

*   `id`: An integer primary key that uniquely identifies each message.
*   `username`: The username of the user who sent the message.
*   `message`: The content of the message.
*   `ts`: The timestamp of when the message was sent.

The database is initialized when the server starts up, and the `messages` table is created if it does not already exist. The chat history is retrieved from the database when a new user joins the chatroom, and new messages are inserted into the database as they are sent.

### WebSocket Protocol

The backend and frontend communicate with each other using a simple, text-based WebSocket protocol. The protocol consists of the following message types:

*   **`username:<username>`**: Sent by the client to set the user's username.
*   **`role:<role>`**: Sent by the client to set the user's role. The role can be either "WRITER" or "READER".
*   **`get_history`**: Sent by the client to request the chat history.
*   **`<message>`**: Sent by the client to send a new message to the chatroom.
*   **`ROLE_CONFIRMED:<role>`**: Sent by the server to confirm that the user's role has been set.
*   **`ROLE_DENIED:<reason>`**: Sent by the server to deny the user's role request.
*   **`SYSTEM_COUNTS:<readers>:<writers>`**: Sent by the server to broadcast the number of readers and writers in the chatroom.
*   **`<username>: <message> (<timestamp>)`**: Sent by the server to broadcast a new message to all clients.

## Design Decisions

This section provides a detailed explanation of the design decisions made during the development of the **oserver** application.

### Modularity

The C backend of the **oserver** application is designed to be modular and extensible. The codebase is divided into several modules, each of which is responsible for a specific aspect of the application's functionality. This modular design makes the codebase easier to understand, maintain, and extend.

The following modules are used in the backend:

*   **`database.c`**: This module encapsulates all interactions with the SQLite database. By isolating the database logic in a separate module, we can easily switch to a different database system in the future without having to modify the rest of the application.
*   **`client.c`**: This module is responsible for managing client connections. It provides a simple API for adding, removing, and finding clients, which helps to simplify the core application logic.
*   **`websocket.c`**: This module contains the core WebSocket logic, including the WebSocket callback function. By separating the WebSocket logic from the rest of the application, we can easily modify the WebSocket protocol or switch to a different WebSocket library in the future.
*   **`server.c`**: This is the main entry point of the application, which is responsible for initializing the server, creating the WebSocket context, and running the main event loop. This module is kept as simple as possible, with most of the application's logic delegated to the other modules.

### Threading Model

The **oserver** application uses a multi-threaded architecture to handle multiple client connections concurrently. The `pthreads` library is used to create and manage threads.

The application uses a simple threading model, with a single thread dedicated to the main event loop of the `libwebsockets` library. This thread is responsible for handling all incoming and outgoing WebSocket messages.

To ensure thread safety, the application uses mutexes to protect shared data structures. The `clients_mutex` is used to protect the `clients_head` linked list, which stores the list of connected clients. The `history_lock` is used to protect the SQLite database, which is accessed by multiple threads.

### Database Schema

The application uses a simple SQLite database to store the chat history. The database schema consists of a single table, `messages`, which has the following columns:

*   `id`: An integer primary key that uniquely identifies each message.
*   `username`: The username of the user who sent the message.
*   `message`: The content of the message.
*   `ts`: The timestamp of when the message was sent.

This simple schema is sufficient for the current needs of the application. However, it could be extended in the future to support additional features, such as private messaging or user authentication.

### WebSocket Protocol

The backend and frontend communicate with each other using a simple, text-based WebSocket protocol. The protocol is designed to be simple and easy to parse, with each message consisting of a command and a payload.

The following commands are supported by the protocol:

*   **`username:<username>`**: Sets the username of the client.
*   **`role:<role>`**: Sets the role of the client.
*   **`get_history`**: Requests the chat history.
*   **`<message>`**: Sends a new message to the chatroom.

This simple protocol is sufficient for the current needs of the application. However, it could be extended in the future to support additional features, such as sending and receiving binary data or implementing a more advanced command-line interface.

## Troubleshooting

This section provides solutions to common problems that you may encounter when setting up and running the **oserver** application.

### Compilation Errors

If you encounter compilation errors, please ensure that you have installed all the required dependencies, as listed in the "Prerequisites" section.

If you are still unable to compile the application, please check the following:

*   **`pkg-config` is not installed**: If `pkg-config` is not installed, you will need to manually specify the include and library paths for the `libwebsockets` and `sqlite3` libraries.
*   **`libwebsockets` is not installed in a standard location**: If `libwebsockets` is not installed in a standard location, you will need to add the path to the `libwebsockets.pc` file to the `PKG_CONFIG_PATH` environment variable.

### Connection Errors

If you are unable to connect to the server, please check the following:

*   **The server is running**: Make sure that the server is running and that you have started it on the correct port.
*   **The firewall is not blocking the connection**: If you are running a firewall, make sure that it is not blocking the connection to the server.
*   **The WebSocket URL is correct**: Make sure that you are using the correct WebSocket URL to connect to the server. The default URL is `ws://localhost:8080`.

### Other Issues

If you encounter any other issues, please feel free to open an issue on the project's GitHub page. Please provide as much detail as possible, including the steps to reproduce the issue, the expected behavior, and the actual behavior.

## Future Improvements

This section suggests potential enhancements that could be made to the **oserver** application in the future.

### User Authentication

The current version of the application does not support user authentication. This means that any user can connect to the server and send messages. In the future, we could add a user authentication system to the application, which would require users to log in before they can connect to the chatroom.

### Private Messaging

The current version of the application only supports a single, public chatroom. In the future, we could add support for private messaging, which would allow users to send private messages to each other.

### Rich Media Support

The current version of the application only supports text-based messages. In the future, we could add support for rich media, such as images, videos, and audio files.

### Scalability

The current version of the application is designed to run on a single server. In the future, we could improve the scalability of the application by using a distributed architecture, such as a microservices-based architecture.

### Cross-Platform Client

The current version of the application only provides a web-based client. In the future, we could create a cross-platform client for the application, which would allow users to connect to the chatroom from their desktop or mobile devices.

### `database.c` - A Deeper Dive

This module is responsible for all interactions with the SQLite database. Let's take a closer look at the code.

#### `init_db`

```c
int init_db(const char *filename);
```

**Line-by-Line Explanation:**

1.  **`int rc = sqlite3_open(filename, &db);`**: This line opens the SQLite database file specified by the `filename` parameter. The `sqlite3_open` function returns an integer result code, which is stored in the `rc` variable.
2.  **`if (rc != SQLITE_OK)`**: This line checks if the database was opened successfully. If the result code is not `SQLITE_OK`, it means that an error occurred.
3.  **`fprintf(stderr, "Cannot open sqlite db '%s': %s\n", filename, sqlite3_errmsg(db));`**: This line prints an error message to the standard error stream, indicating that the database could not be opened. The `sqlite3_errmsg` function is used to get a string description of the error.
4.  **`return -1;`**: This line returns `-1` to indicate that the function has failed.
5.  **`char *errmsg = NULL;`**: This line declares a character pointer `errmsg` which will be used to store any error messages from `sqlite3_exec`.
6.  **`rc = sqlite3_exec(db, "PRAGMA journal_mode=WAL;", NULL, NULL, &errmsg);`**: This line enables the Write-Ahead Logging (WAL) mode for the database. WAL mode is generally faster and provides better concurrency than the default rollback journal.
7.  **`if (rc != SQLITE_OK)`**: This line checks if the `PRAGMA` command was executed successfully.
8.  **`fprintf(stderr, "Warning: failed to set WAL mode: %s\n", errmsg ? errmsg : "unknown");`**: This line prints a warning message if the WAL mode could not be set.
9.  **`sqlite3_free(errmsg);`**: This line frees the memory allocated for the error message.
10. **`const char *create_sql = ...`**: This line defines the SQL statement for creating the `messages` table.
11. **`rc = sqlite3_exec(db, create_sql, NULL, NULL, &errmsg);`**: This line executes the `CREATE TABLE` statement.
12. **`if (rc != SQLITE_OK)`**: This line checks if the table was created successfully.
13. **`fprintf(stderr, "Failed to create table: %s\n", errmsg ? errmsg : "unknown");`**: This line prints an error message if the table could not be created.
14. **`sqlite3_free(errmsg);`**: This line frees the memory allocated for the error message.
15. **`sqlite3_close(db);`**: This line closes the database connection.
16. **`db = NULL;`**: This line sets the `db` pointer to `NULL` to indicate that the connection is closed.
17. **`return -1;`**: This line returns `-1` to indicate that the function has failed.
18. **`rc = sqlite3_exec(db, "DELETE FROM messages;", NULL, NULL, &errmsg);`**: This line deletes all existing messages from the `messages` table. This is done to ensure that the chat history is not persisted between server restarts.
19. **`if (rc != SQLITE_OK)`**: This line checks if the `DELETE` command was executed successfully.
20. **`fprintf(stderr, "Failed to clear table: %s\n", errmsg ? errmsg : "unknown");`**: This line prints a warning message if the table could not be cleared.
21. **`sqlite3_free(errmsg);`**: This line frees the memory allocated for the error message.
22. **`const char *insert_sql = "INSERT INTO messages (username, message) VALUES (?, ?);";`**: This line defines the SQL statement for inserting a new message into the `messages` table.
23. **`rc = sqlite3_prepare_v2(db, insert_sql, -1, &insert_stmt, NULL);`**: This line prepares the `INSERT` statement for later use. The `sqlite3_prepare_v2` function compiles the SQL statement into a byte-code program that can be executed by the SQLite engine.
24. **`if (rc != SQLITE_OK)`**: This line checks if the statement was prepared successfully.
25. **`fprintf(stderr, "Failed to prepare insert stmt: %s\n", sqlite3_errmsg(db));`**: This line prints an error message if the statement could not be prepared.
26. **`sqlite3_close(db);`**: This line closes the database connection.
27. **`db = NULL;`**: This line sets the `db` pointer to `NULL` to indicate that the connection is closed.
28. **`return -1;`**: This line returns `-1` to indicate that the function has failed.
29. **`const char *select_sql = ...`**: This line defines the SQL statement for selecting the most recent messages from the `messages` table.
30. **`rc = sqlite3_prepare_v2(db, select_sql, -1, &select_stmt, NULL);`**: This line prepares the `SELECT` statement for later use.
31. **`if (rc != SQLITE_OK)`**: This line checks if the statement was prepared successfully.
32. **`fprintf(stderr, "Failed to prepare select stmt: %s\n", sqlite3_errmsg(db));`**: This line prints an error message if the statement could not be prepared.
33. **`sqlite3_finalize(insert_stmt);`**: This line finalizes the `INSERT` statement, which frees the resources allocated by `sqlite3_prepare_v2`.
34. **`insert_stmt = NULL;`**: This line sets the `insert_stmt` pointer to `NULL`.
35. **`sqlite3_close(db);`**: This line closes the database connection.
36. **`db = NULL;`**: This line sets the `db` pointer to `NULL`.
37. **`return -1;`**: This line returns `-1` to indicate that the function has failed.
38. **`return 0;`**: This line returns `0` to indicate that the function has succeeded.

### `client.c` - A Deeper Dive

This module is responsible for managing client connections.

#### `add_client`

```c
void add_client(struct lws *wsi);
```

**Line-by-Line Explanation:**

1.  **`struct client *c = calloc(1, sizeof(struct client));`**: This line allocates memory for a new `client` struct. The `calloc` function is used to ensure that the memory is initialized to zero.
2.  **`if (!c) return;`**: This line checks if the memory was allocated successfully. If not, the function returns without doing anything.
3.  **`c->wsi = wsi;`**: This line sets the `wsi` member of the new `client` struct to the WebSocket instance of the new client.
4.  **`snprintf(c->username, MAX_NAME_LEN, "Anonymous");`**: This line sets the `username` of the new client to "Anonymous".
5.  **`snprintf(c->role, MAX_ROLE_LEN, "NONE");`**: This line sets the `role` of the new client to "NONE".
6.  **`pthread_mutex_lock(&clients_mutex);`**: This line locks the `clients_mutex` to protect the `clients_head` linked list from concurrent access.
7.  **`c->next = clients_head;`**: This line sets the `next` pointer of the new `client` struct to the current head of the linked list.
8.  **`clients_head = c;`**: This line sets the `clients_head` to the new `client` struct, effectively adding the new client to the beginning of the list.
9.  **`pthread_mutex_unlock(&clients_mutex);`**: This line unlocks the `clients_mutex`.

#### `remove_client`

```c
void remove_client(struct lws *wsi);
```

**Line-by-Line Explanation:**

1.  **`pthread_mutex_lock(&clients_mutex);`**: This line locks the `clients_mutex`.
2.  **`struct client **p = &clients_head;`**: This line declares a pointer to a pointer `p` and initializes it with the address of the `clients_head`. This is done so that we can modify the `clients_head` if the client to be removed is the first one in the list.
3.  **`while (*p)`**: This line iterates through the linked list of clients.
4.  **`if ((*p)->wsi == wsi)`**: This line checks if the `wsi` of the current client matches the `wsi` of the client to be removed.
5.  **`struct client *tofree = *p;`**: This line creates a temporary pointer `tofree` to the client to be removed.
6.  **`*p = tofree->next;`**: This line removes the client from the linked list by setting the `next` pointer of the previous client to the `next` pointer of the client to be removed.
7.  **`free(tofree);`**: This line frees the memory allocated for the `client` struct.
8.  **`break;`**: This line breaks out of the `while` loop, since the client has been found and removed.
9.  **`p = &(*p)->next;`**: This line advances the pointer `p` to the next client in the list.
10. **`pthread_mutex_unlock(&clients_mutex);`**: This line unlocks the `clients_mutex`.

### `websocket.c` - A Deeper Dive

This module is responsible for the core WebSocket logic.

#### `ws_callback`

```c
int ws_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);
```

**Line-by-Line Explanation:**

1.  **`switch (reason)`**: This `switch` statement handles the different WebSocket callback reasons.
2.  **`case LWS_CALLBACK_ESTABLISHED:`**: This case is executed when a new client connects to the server.
3.  **`add_client(wsi);`**: This line calls the `add_client` function to add the new client to the list of connected clients.
4.  **`break;`**: This line breaks out of the `switch` statement.
5.  **`case LWS_CALLBACK_RECEIVE:`**: This case is executed when a message is received from a client.
6.  **`char *msg = malloc(len + 1);`**: This line allocates memory for a new string to store the received message.
7.  **`if (!msg) break;`**: This line checks if the memory was allocated successfully.
8.  **`memcpy(msg, in, len);`**: This line copies the received message into the `msg` string.
9.  **`msg[len] = '\0';`**: This line adds a null terminator to the end of the `msg` string.
10. **`struct client *c = find_client(wsi);`**: This line finds the `client` struct of the client that sent the message.
11. **`if (!c) { free(msg); break; }`**: This line checks if the client was found. If not, it frees the `msg` string and breaks out of the `switch` statement.
12. **`if (strncmp(msg, "username:", 9) == 0)`**: This line checks if the message is a "username" command.
13. **`char *uname = msg + 9;`**: This line gets a pointer to the username in the message.
14. **`while (*uname == ' ' || *uname == '\t') uname++;`**: This line skips any leading whitespace in the username.
15. **`snprintf(c->username, MAX_NAME_LEN, "%s", uname);`**: This line sets the username of the client.
16. **`else if (strncmp(msg, "role:", 5) == 0)`**: This line checks if the message is a "role" command.
17. **`else if (strncmp(msg, "get_history", 11) == 0)`**: This line checks if the message is a "get_history" command.
18. **`else`**: This `else` block is executed if the message is a chat message.
19. **`free(msg);`**: This line frees the `msg` string.
20. **`break;`**: This line breaks out of the `switch` statement.
21. **`case LWS_CALLBACK_CLOSED:`**: This case is executed when a client disconnects from the server.
22. **`remove_client(wsi);`**: This line calls the `remove_client` function to remove the client from the list of connected clients.
23. **`broadcast_counts();`**: This line broadcasts the updated client counts to all connected clients.
24. **`break;`**: This line breaks out of the `switch` statement.
25. **`default: break;`**: This is the default case for the `switch` statement.

#### `broadcast_text`

```c
void broadcast_text(const char *message);
```

**Line-by-Line Explanation:**

1.  **`if (!message) return;`**: This line checks if the message is `NULL`. If it is, the function returns without doing anything.
2.  **`size_t msg_len = strlen(message);`**: This line gets the length of the message.
3.  **`unsigned char *buf = malloc(LWS_PRE + msg_len);`**: This line allocates memory for a buffer to store the message. The `LWS_PRE` constant is used to add some padding to the beginning of the buffer, which is required by `libwebsockets`.
4.  **`if (!buf) return;`**: This line checks if the memory was allocated successfully.
5.  **`memcpy(buf + LWS_PRE, message, msg_len);`**: This line copies the message into the buffer.
6.  **`int count = 0;`**: This line declares an integer `count` which will be used to store the number of connected clients.
7.  **`struct lws **wsis = collect_wsis(&count);`**: This line calls the `collect_wsis` function to get an array of all the connected WebSocket instances.
8.  **`for (int i = 0; i < count; i++)`**: This `for` loop iterates through the array of WebSocket instances.
9.  **`struct lws *wsi = wsis[i];`**: This line gets the WebSocket instance of the current client.
10. **`if (wsi)`**: This line checks if the WebSocket instance is not `NULL`.
11. **`lws_write(wsi, buf + LWS_PRE, msg_len, LWS_WRITE_TEXT);`**: This line sends the message to the client.
12. **`free(wsis);`**: This line frees the memory allocated for the array of WebSocket instances.
13. **`free(buf);`**: This line frees the memory allocated for the message buffer.

## Frontend Overview - A Deeper Dive

The frontend is a simple, single-page web application built with HTML, CSS, and JavaScript.

### `index.html`

The `index.html` file contains the basic structure of the web page. It includes a chat window, a text input field for sending messages, and buttons for setting the username and role.

**Code Explanation:**

1.  **`<!DOCTYPE html>`**: This line declares the document type to be HTML5.
2.  **`<html lang="en">`**: This is the root element of the HTML page.
3.  **`<head>`**: This section contains the metadata of the web page, such as the title and the character set.
4.  **`<title>oserver</title>`**: This line sets the title of the web page.
5.  **`<meta charset="UTF-8">`**: This line specifies the character encoding for the web page.
6.  **`<body>`**: This section contains the content of the web page.
7.  **`<h1>oserver</h1>`**: This line displays the main heading of the web page.
8.  **`<div id="chat-window">`**: This `div` element is the container for the chat messages.
9.  **`<div id="chat-messages">`**: This `div` element is where the chat messages will be displayed.
10. **`<input type="text" id="message-input" placeholder="Type your message here...">`**: This is the text input field for sending messages.
11. **`<button id="send-button">Send</button>`**: This is the button for sending messages.
12. **`<input type="text" id="username-input" placeholder="Enter your username">`**: This is the text input field for setting the username.
13. **`<button id="set-username-button">Set Username</button>`**: This is the button for setting the username.
14. **`<select id="role-select">`**: This is the dropdown menu for selecting the role.
15. **`<option value="READER">READER</option>`**: This is an option in the dropdown menu.
16. **`<option value="WRITER">WRITER</option>`**: This is an option in the dropdown menu.
17. **`<button id="set-role-button">Set Role</button>`**: This is the button for setting the role.
18. **`<script src="app.js"></script>`**: This line includes the `app.js` file, which contains the JavaScript code for the application.

### `app.js`

The `app.js` file contains the JavaScript code for the application. It is responsible for establishing a WebSocket connection with the backend, sending and receiving messages, and updating the chat window.

**Code Explanation:**

1.  **`const chatMessages = document.getElementById('chat-messages');`**: This line gets a reference to the `chat-messages` div.
2.  **`const messageInput = document.getElementById('message-input');`**: This line gets a reference to the `message-input` text field.
3.  **`const sendButton = document.getElementById('send-button');`**: This line gets a reference to the `send-button`.
4.  **`const usernameInput = document.getElementById('username-input');`**: This line gets a reference to the `username-input` text field.
5.  **`const setUsernameButton = document.getElementById('set-username-button');`**: This line gets a reference to the `set-username-button`.
6.  **`const roleSelect = document.getElementById('role-select');`**: This line gets a reference to the `role-select` dropdown menu.
7.  **`const setRoleButton = document.getElementById('set-role-button');`**: This line gets a reference to the `set-role-button`.
8.  **`const socket = new WebSocket('ws://localhost:8080');`**: This line creates a new WebSocket connection to the server.
9.  **`socket.onopen = () => { ... };`**: This is the event handler for the `open` event of the WebSocket. It is executed when the connection is established.
10. **`socket.onmessage = (event) => { ... };`**: This is the event handler for the `message` event of the WebSocket. It is executed when a message is received from the server.
11. **`socket.onclose = () => { ... };`**: This is the event handler for the `close` event of the WebSocket. It is executed when the connection is closed.
12. **`sendButton.onclick = () => { ... };`**: This is the event handler for the `click` event of the `send-button`. It is executed when the button is clicked.
13. **`setUsernameButton.onclick = () => { ... };`**: This is the event handler for the `click` event of the `set-username-button`. It is executed when the button is clicked.
14. **`setRoleButton.onclick = () => { ... };`**: This is the event handler for the `click` event of the `set-role-button`. It is executed when the button is clicked.
