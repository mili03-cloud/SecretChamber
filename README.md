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

## Getting Started

This section provides a step-by-step guide to getting the **oserver** application up and running on your local machine.

### Prerequisites

Before you can compile and run the **oserver** application, you will need to have the following software installed on your system:

*   **`gcc`**: The GNU Compiler Collection, which is used to compile the C code.
*   **`pkg-config`**: A helper tool used to find the compilation flags for libraries.
*   **`libwebsockets-dev`**: The development files for the `libwebsockets` library.
*   **`libsqlite3-dev`**: The development files for the `sqlite3` library.
*   **`libpthread-stubs0-dev`**: The development files for the `pthreads` library.

You can install these packages on a Debian-based Linux distribution (such as Ubuntu) by running the following command:

```bash
sudo apt-get update
sudo apt-get install -y gcc pkg-config libwebsockets-dev libsqlite3-dev libpthread-stubs0-dev
```

### Installation

To get started, you will need to clone the **oserver** repository to your local machine. You can do this by running the following command:

```bash
git clone <repository-url>
```

Once you have cloned the repository, you can navigate to the project directory:

```bash
cd oserver
```

### Compilation

To compile the **oserver** application, you can use the `gcc` compiler. The following command will compile the C code and create an executable file named `server`:

```bash
gcc -o oserveroserver/server oserveroserver/server.c oserveroserver/database.c oserveroserver/client.c oserveroserver/websocket.c $(pkg-config --cflags --libs libwebsockets sqlite3) -lpthread
```

This command compiles all the C source files and links them with the `libwebsockets`, `sqlite3`, and `pthreads` libraries. The `pkg-config` tool is used to automatically find the correct compilation flags for the `libwebsockets` and `sqlite3` libraries.

### Running the Server

Once you have compiled the application, you can run the server by executing the `server` executable:

```bash
./oserveroserver/server
```

By default, the server will start on port `8080` and use a SQLite database file named `chat_history.sqlite`. You can specify a different database file by passing the file path as a command-line argument:

```bash
./oserveroserver/server /path/to/your/database.sqlite
```

Once the server is running, you can open the `index.html` file in your web browser to connect to the chatroom.

## Backend API Reference

This section provides a detailed, function-by-function breakdown of the C backend, covering the purpose, parameters, and return values of each function.

### `database.c`

This module is responsible for all interactions with the SQLite database.

#### `init_db`

```c
int init_db(const char *filename);
```

**Purpose:** This function initializes the SQLite database. It opens the database file, creates the `messages` table if it does not already exist, and prepares the `insert_stmt` and `select_stmt` for later use.

**Parameters:**

*   `filename`: The path to the SQLite database file.

**Return Value:**

*   `0` on success.
*   `-1` on failure.

#### `close_db`

```c
void close_db(void);
```

**Purpose:** This function closes the SQLite database connection and finalizes the prepared statements.

**Parameters:**

*   None.

**Return Value:**

*   None.

### `server.c`

This is the main entry point of the application.

#### `main`

```c
int main(int argc, char **argv);
```

**Purpose:** This is the main function of the application, which is responsible for initializing the server, creating the WebSocket context, and running the main event loop.

**Parameters:**

*   `argc`: The number of command-line arguments.
*   `argv`: An array of command-line arguments.

**Return Value:**

*   `0` on success.
*   `1` on failure.

## Frontend Overview

The frontend is a simple, single-page web application built with HTML, CSS, and JavaScript. The frontend is responsible for establishing a WebSocket connection with the backend, sending and receiving messages, and displaying the chat history to the user.

The frontend is designed to be simple and easy to use, with a clean and intuitive user interface. The user interface consists of a chat window, where the user can view the chat history, and a text input field, where the user can type and send new messages.

## Contributing

Contributions to the **oserver** project are welcome! If you would like to contribute to the project, please feel free to fork the repository, make your changes, and submit a pull request.

## License

The **oserver** project is licensed under the MIT License. See the `LICENSE` file for more information.

#### `db_insert_message`

```c
int db_insert_message(const char *username, const char *message);
```

**Purpose:** This function inserts a new message into the `messages` table.

**Parameters:**

*   `username`: The username of the user who sent the message.
*   `message`: The content of the message.

**Return Value:**

*   `0` on success.
*   `-1` on failure.

#### `db_get_history_snapshot`

```c
char *db_get_history_snapshot(int limit);
```

**Purpose:** This function retrieves the most recent messages from the `messages` table.

**Parameters:**

*   `limit`: The maximum number of messages to retrieve.

**Return Value:**

*   A dynamically allocated string containing the chat history, with each message on a new line.
*   `NULL` on failure.

### `client.c`

This module is responsible for managing client connections.

#### `add_client`

```c
void add_client(struct lws *wsi);
```

**Purpose:** This function adds a new client to the list of connected clients.

**Parameters:**

*   `wsi`: The WebSocket instance of the new client.

**Return Value:**

*   None.

#### `remove_client`

```c
void remove_client(struct lws *wsi);
```

**Purpose:** This function removes a client from the list of connected clients.

**Parameters:**

*   `wsi`: The WebSocket instance of the client to remove.

**Return Value:**

*   None.

#### `find_client`

```c
struct client* find_client(struct lws *wsi);
```

**Purpose:** This function finds a client in the list of connected clients by their WebSocket instance.

**Parameters:**

*   `wsi`: The WebSocket instance of the client to find.

**Return Value:**

*   A pointer to the `client` struct of the found client.
*   `NULL` if the client is not found.

#### `count_roles`

```c
void count_roles(int *readers, int *writers);
```

**Purpose:** This function counts the number of connected clients with the "READER" and "WRITER" roles.

**Parameters:**

*   `readers`: A pointer to an integer where the number of readers will be stored.
*   `writers`: A pointer to an integer where the number of writers will be stored.

**Return Value:**

*   None.

#### `collect_wsis`

```c
struct lws **collect_wsis(int *out_count);
```

**Purpose:** This function collects the WebSocket instances of all connected clients into a dynamically allocated array.

**Parameters:**

*   `out_count`: A pointer to an integer where the number of collected WebSocket instances will be stored.

**Return Value:**

*   A dynamically allocated array of `lws` pointers.
*   `NULL` if there are no connected clients.

### `websocket.c`

This module contains the core WebSocket logic.

#### `ws_callback`

```c
int ws_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len);
```

**Purpose:** This is the main WebSocket callback function, which is responsible for handling all incoming messages from clients.

**Parameters:**

*   `wsi`: The WebSocket instance of the client that sent the message.
*   `reason`: The reason for the callback.
*   `user`: A pointer to user-defined data.
*   `in`: A pointer to the incoming data.
*   `len`: The length of the incoming data.

**Return Value:**

*   `0` on success.
*   A negative value on failure.

#### `broadcast_text`

```c
void broadcast_text(const char *message);
```

**Purpose:** This function broadcasts a text message to all connected clients.

**Parameters:**

*   `message`: The message to broadcast.

**Return Value:**

*   None.

#### `send_to_client`

```c
static void send_to_client(struct client *c, const char *msg);
```

**Purpose:** This function sends a text message to a single client.

**Parameters:**

*   `c`: A pointer to the `client` struct of the client to send the message to.
*   `msg`: The message to send.

**Return Value:**

*   None.
