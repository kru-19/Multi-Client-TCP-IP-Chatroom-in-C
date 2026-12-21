# Multi-Client TCP/IP Chatroom in C

## Overview

A multi-client chat application developed in C using TCP socket programming and POSIX threads (pthreads).

The application allows multiple clients to connect to a central server and communicate with each other in real time. The server handles multiple client connections concurrently using a separate thread for each connected client.

## Features

- Multiple clients can connect to the server simultaneously.
- Real-time group messaging.
- Unique username for each client.
- Notifications when a user joins or leaves the chat.
- Display currently connected users.
- Built-in help command.
- Graceful client disconnection.
- Thread-safe access to shared client information using mutexes.

## Technologies Used

- **Programming Language:** C
- **Networking:** TCP Socket Programming
- **Concurrency:** POSIX Threads (pthreads)
- **Synchronization:** Mutex Locks
- **Operating System:** Linux
- **System Calls:** `socket()`, `bind()`, `listen()`, `accept()`, `connect()`, `send()`, `recv()`, `close()`

## Project Architecture

The application follows a client-server architecture.

### Server

- Creates a TCP socket and binds it to port `6333`.
- Listens for incoming client connections.
- Accepts multiple client connections.
- Creates a separate thread to handle each client.
- Receives messages and broadcasts them to connected clients.
- Maintains a shared list of connected clients.
- Uses a mutex to protect shared client information.

### Client

- Establishes a TCP connection with the server.
- Allows the user to enter a username.
- Uses two threads:
  - Main thread: Reads user input and sends messages to the server.
  - Receiver thread: Receives and displays messages from the server.
- Supports chat commands.

## Supported Commands

| Command | Description |
|---|---|
| `/users` | Displays currently connected users |
| `/help` | Displays available commands |
| `/quit` | Leaves the chat |

## Compilation

Clone the repository:

```bash
git clone <repository-url>
cd tcp_ip_chatroom
```

Compile the server:

```bash
gcc server.c -o server -pthread
```

Compile the client:

```bash
gcc client.c -o client -pthread
```

## Execution

**1. Start the server**

Open a terminal and execute:

```bash
./server
```

**2. Connect the first client**

Open another terminal:

```bash
./client
```

**3. Connect additional clients**

Open more terminals and execute:

```bash
./client
```

Enter different usernames and start chatting.

## Concepts Learned

This project provided practical experience with:

- TCP client-server communication.
- Socket creation, binding, listening and accepting connections.
- Concurrent client handling using pthreads.
- Inter-thread synchronization using mutex locks.
- Shared resource management.
- Message broadcasting.
- Graceful client disconnection.
- Basic network application design.

## Future Enhancements

- Private messaging between users.
- User authentication and registration.
- Improved terminal interface.
- Message history.
- Better handling of TCP message framing and partial reads/writes.

## Author

Developed as a hands-on Linux systems programming and networking project.
