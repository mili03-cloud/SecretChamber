# oserveroserver

## Table of Contents

1. [Introduction](#introduction)
2. [Project Overview](#project-overview)
3. [Features](#features)
4. [How it Works](#how-it-works)
5. [Architecture](#architecture)
    *   [Frontend Architecture](#frontend-architecture)
    *   [Backend Architecture](#backend-architecture)
    *   [Database Schema](#database-schema)
6. [Getting Started](#getting-started)
    *   [Prerequisites](#prerequisites)
    *   [Installation](#installation)
    *   [Running the Application](#running-the-application)
7. [Frontend Documentation](#frontend-documentation)
    *   [HTML Structure](#html-structure)
    *   [CSS Styling](#css-styling)
    *   [JavaScript Logic (`app.js`)](#javascript-logic-appjs)
        *   [Global Variables](#global-variables)
        *   [Functions](#functions)
8. [Backend Documentation](#backend-documentation)
    *   [Overview](#overview)
    *   [Dependencies](#dependencies)
    *   [Data Structures](#data-structures)
    *   [Global Variables](#global-variables-backend)
    *   [Client Management Functions](#client-management-functions)
    *   [Database Functions](#database-functions)
    *   [Messaging Functions](#messaging-functions)
    *   [WebSocket Callback Handlers](#websocket-callback-handlers)
    *   [Main WebSocket Callback](#main-websocket-callback)
    *   [Main Function](#main-function)
9. [API Reference](#api-reference)
    *   [WebSocket Protocol](#websocket-protocol)
10. [Architectural Diagrams](#architectural-diagrams)
    *   [Client-Server Architecture Diagram](#client-server-architecture-diagram)
    *   [Database Schema Diagram](#database-schema-diagram)
11. [Conclusion](#conclusion)

## Introduction

Welcome to the comprehensive documentation for oserveroserver, a real-time chat application. This document provides a detailed overview of the project, its architecture, and its implementation. It is intended to be a complete guide for developers, maintainers, and anyone interested in understanding the inner workings of this application.

## Project Overview

oserveroserver is a WebSocket-based chat application with a C backend and a single-page HTML/JS/CSS frontend. The application allows users to join a chat room as either a "reader" or a "writer". Writers can send messages to the chat room, while readers can only view the messages. The backend is built using libwebsockets, sqlite3, and pthreads, providing a high-performance, multi-threaded, and persistent chat server.

## Features

*   **Real-time Messaging:** Messages are broadcast to all connected clients in real-time using WebSockets.
*   **User Roles:** Users can join as either a "reader" or a "writer", with different permissions.
*   **Persistent Chat History:** The chat history is stored in a SQLite database, allowing users to view past messages.
*   **Multi-threaded Backend:** The C backend uses pthreads to handle multiple clients concurrently.
*   **Single-Page Frontend:** The frontend is a clean and simple single-page application built with HTML, CSS, and JavaScript.
*   **Downloadable Chat History:** Users can download the chat history as a text file.

## How it Works

The application consists of a C backend and an HTML/JS/CSS frontend. The frontend communicates with the backend over a WebSocket connection. When a user joins the chat, they are prompted to enter a username and select a role. The frontend then establishes a WebSocket connection with the backend and sends the user's username and role. The backend adds the user to a list of connected clients and sends them the chat history. When a writer sends a message, the backend broadcasts it to all connected clients. The backend also stores the message in a SQLite database.

## Architecture

### Frontend Architecture

The frontend is a single-page application built with HTML, CSS, and JavaScript. It consists of three files:

*   `index.html`: The main HTML file, which contains the structure of the chat interface.
*   `style.css`: The stylesheet, which defines the appearance of the chat interface.
*   `app.js`: The JavaScript file, which contains the logic for the chat interface.

The frontend uses WebSockets to communicate with the backend. It sends messages to the backend to set the username and role, and to send chat messages. It receives messages from the backend to update the chat history and the list of connected users.

### Backend Architecture

The backend is a C application that uses libwebsockets to create a WebSocket server. It also uses sqlite3 to store the chat history and pthreads to handle multiple clients concurrently. The backend consists of two files:

*   `server.c`: The main C file, which contains the logic for the WebSocket server.
*   `server.h`: The header file, which contains the declarations for the functions in `server.c`.

The backend maintains a list of connected clients and their roles. When a client connects, the backend adds them to the list. When a client disconnects, the backend removes them from the list. When a client sends a message, the backend broadcasts it to all other clients. The backend also stores the message in a SQLite database.

### Database Schema

The chat history is stored in a SQLite database. The database consists of a single table, `messages`, with the following schema:

| Column   | Type    | Description                                         |
| :------- | :------ | :-------------------------------------------------- |
| `id`     | INTEGER | The primary key for the message.                    |
| `username` | TEXT    | The username of the user who sent the message.      |
| `message`  | TEXT    | The content of the message.                         |
| `ts`     | DATETIME| The timestamp of when the message was sent.         |

## Getting Started

### Prerequisites

To run the application, you will need the following:

*   A C compiler (e.g., GCC)
*   The `libwebsockets` library
*   The `sqlite3` library
*   The `pkg-config` utility

### Installation

To install the required libraries on a Debian-based system, you can use the following command:

```bash
sudo apt-get install build-essential libwebsockets-dev libsqlite3-dev pkg-config
```

### Running the Application

To run the application, you will need to compile and run the backend server, and then open the `index.html` file in a web browser.

#### Compiling the Backend

To compile the backend, navigate to the `oserveroserver` directory and run the following command:

```bash
gcc -o server server.c $(pkg-config --cflags --libs libwebsockets sqlite3) -lpthread
```

#### Running the Backend

To run the backend, execute the following command in the `oserveroserver` directory:

```bash
./server
```

The server will start on port 8080.

## Frontend Documentation

### HTML Structure

The `index.html` file contains the structure of the chat interface. It consists of the following elements:

*   A modal for joining the chat, which contains a username input, a role select, and a join button.
*   A chat container, which displays the chat messages.
*   An input group, which contains a textarea for typing messages and a send button.
*   A download button, which allows users to download the chat history.
*   A status bar, which displays the connection status and the number of connected users.

### CSS Styling

The `style.css` file contains the styling for the chat interface. It uses a dark, "library" theme with a custom font from Google Fonts.

### JavaScript Logic (`app.js`)

The `app.js` file contains the logic for the chat interface. It handles the following:

*   Establishing a WebSocket connection with the backend.
*   Sending and receiving messages over the WebSocket connection.
*   Updating the chat interface with new messages and user information.
*   Handling user input and events.

#### Global Variables

The `app.js` file uses the following global variables:

*   `chat`: A reference to the chat container element.
*   `input`: A reference to the message input element.
*   `sendBtn`: A reference to the send button element.
*   `downloadBtn`: A reference to the download button element.
*   `statusDot`: A reference to the status dot element.
*   `statusText`: A reference to the status text element.
*   `len`: A reference to the character count element.
*   `countsDiv`: A reference to the user counts element.
*   `joinModal`: A reference to the join modal element.
*   `usernameField`: A reference to the username input element.
*   `roleSelect`: A reference to the role select element.
*   `joinBtn`: A reference to the join button element.
*   `waitingMsg`: A reference to the waiting message element.
*   `socket`: The WebSocket object.
*   `username`: The username of the current user.
*   `role`: The role of the current user.
*   `serverUrl`: The URL of the WebSocket server.
*   `messageLog`: An array of chat messages.
*   `currentRoomStatus`: An object that stores the current status of the chat room.

#### Functions

The `app.js` file contains the following functions:

*   `formatTimestamp()`: Formats the current time as a string.
*   `appendMessage(msg)`: Appends a message to the chat container.
*   `updateEntryState()`: Updates the state of the join modal based on the current room status.
*   `updateRoomStatus(readers, writers)`: Updates the room status and calls `updateEntryState()`.
*   `connect()`: Establishes a WebSocket connection with the backend.
*   `updateInputState()`: Updates the state of the message input and send button based on the user's role and connection status.

## Backend Documentation

### Overview

The backend is a C application that uses libwebsockets to create a WebSocket server. It also uses sqlite3 to store the chat history and pthreads to handle multiple clients concurrently. The backend is responsible for the following:

*   Managing WebSocket connections.
*   Handling user authentication and authorization.
*   Broadcasting messages to clients.
*   Storing and retrieving chat history from a SQLite database.

### Dependencies

The backend has the following dependencies:

*   `libwebsockets`: A lightweight C library for creating WebSocket servers and clients.
*   `sqlite3`: A C library for embedding a SQL database engine.
*   `pthreads`: A POSIX standard for threads.

### Data Structures

The backend uses the following data structures:

*   `struct client`: A struct that represents a connected client. It contains the following fields:
    *   `wsi`: A pointer to the WebSocket instance.
    *   `username`: The username of the client.
    *   `role`: The role of the client ("READER" or "WRITER").
    *   `next`: A pointer to the next client in the linked list.

### Global Variables

The backend uses the following global variables:

*   `clients_head`: A pointer to the head of the linked list of connected clients.
*   `clients_mutex`: A mutex for protecting the linked list of clients.
*   `history_lock`: A read-write lock for protecting the chat history.
*   `db`: A pointer to the SQLite database connection.
*   `insert_stmt`: A pointer to the prepared statement for inserting messages into the database.
*   `select_stmt`: A pointer to the prepared statement for selecting messages from the database.

### Client Management Functions

*   `add_client(struct lws *wsi)`: Adds a new client to the linked list of clients.
*   `remove_client(struct lws *wsi)`: Removes a client from the linked list of clients.
*   `find_client(struct lws *wsi)`: Finds a client in the linked list of clients by their WebSocket instance.
*   `count_roles(int *readers, int *writers)`: Counts the number of readers and writers.
*   `collect_wsis(int *out_count)`: Collects the WebSocket instances of all connected clients into an array.

### Database Functions

*   `init_db(const char *filename)`: Initializes the SQLite database.
*   `close_db()`: Closes the SQLite database.
*   `db_insert_message(const char *username, const char *message)`: Inserts a message into the database.
*   `db_get_history_snapshot(int limit)`: Gets the chat history from the database.

### Messaging Functions

*   `broadcast_text(const char *message)`: Broadcasts a text message to all connected clients.
*   `send_to_client(struct client *c, const char *msg)`: Sends a text message to a specific client.
*   `broadcast_counts()`: Broadcasts the number of readers and writers to all connected clients.

### WebSocket Callback Handlers

*   `handle_connect(struct lws *wsi)`: Handles a new WebSocket connection.
*   `handle_receive(struct lws *wsi, void *in, size_t len)`: Handles a message received from a client.
*   `handle_close(struct lws *wsi)`: Handles a WebSocket connection closure.

### Main WebSocket Callback

*   `ws_callback(struct lws *wsi, enum lws_callback_reasons reason, void *user, void *in, size_t len)`: The main WebSocket callback function.

### Main Function

*   `main(int argc, char **argv)`: The main function of the application.

## API Reference

### WebSocket Protocol

The WebSocket protocol is simple and text-based. The client can send the following messages to the server:

*   `username:<username>`: Sets the username for the client.
*   `role:<role>`: Sets the role for the client ("reader" or "writer").
*   `get_history`: Requests the chat history.
*   `<message>`: Sends a chat message.

The server can send the following messages to the client:

*   `ROLE_CONFIRMED:<role>`: Confirms that the client's role has been set.
*   `ROLE_DENIED:<reason>`: Denies the client's role request.
*   `SYSTEM_COUNTS:<readers>:<writers>`: Sends the number of readers and writers to the client.
*   `<username>: <message>`: A chat message.

## Architectural Diagrams

### Client-Server Architecture Diagram

```
+-----------------+      +-------------------+      +-----------------+
|     Client 1    |      |                   |      |     Client 2    |
| (Web Browser)   |      |                   |      | (Web Browser)   |
+-----------------+      |   WebSocket Server  |      +-----------------+
        ^                |      (oserver)      |                ^
        |                |                   |                |
        v                +-------------------+                v
+-----------------+              |                +-----------------+
|     Client 3    |              |                |     Client 4    |
| (Web Browser)   |              v                | (Web Browser)   |
+-----------------+      +-------------------+      +-----------------+
                       |      SQLite       |
                       |     Database      |
                       +-------------------+
```

### Database Schema Diagram

```
+------------------+
|     messages     |
+------------------+
| id (INTEGER)     |
| username (TEXT)  |
| message (TEXT)   |
| ts (DATETIME)    |
+------------------+
```

## Conclusion

oserveroserver is a simple but powerful chat application that demonstrates the use of WebSockets, C, and SQLite. It is a good starting point for building more complex real-time applications.
