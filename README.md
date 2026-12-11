# CPE-2600 Lab 15: TCP Terminal Chat

**Author: James F. Connelly  
**Course: CPE-2600 Systems Programming  

## Purpose

This project is a two-person terminal chat application written in C for Linux/WSL. A TCP server and client communicate over the local loopback address (`127.0.0.1`) using port `1234`. Either person can send a message without waiting for the other person to speak first.

## Features

- Two-way TCP chat between a server terminal and a client terminal
- Blue (`You>`) text for local messages and light red (`Server>` or `Client>`) text for incoming messages
- Yellow connection and shutdown notices
- `/quit` command to end the chat session
- Separate timestamped chat logs (`server_chat.log` and `client_chat.log`)
- Handling of client/server disconnection

## Files

- `server.c` — opens a listening socket, accepts one client, and runs the chat
- `client.c` — connects to the server and runs the chat
- `Makefile` — builds and cleans both executables
- `.gitignore` — excludes compiled programs, object files, and local logs

## Build

From the project directory in Linux/WSL:

```bash
make
```

This builds the `server` and `client` executables. To remove build products:

```bash
make clean
```

## Run

Open two Linux/WSL terminals in the project directory.

Terminal 1: Start the server

```bash
./server
```

Terminal 2: Start the client

```bash
./client
```

The current version uses a fixed TCP port of `1234` and connects to `127.0.0.1` (the same computer). Start the server first.

Type a message and press Enter to send it. Type `/quit` in either terminal to end the session. The server handles one client connection per run.

## Sample Conversation

Server terminal:

```text
Server listening on port 1234...
Client connected!
You> Hey!
Client> Hello!
You> How is the project going?
Client> Pretty well!
```

Client terminal:

```text
Connected to server!
Server> Hey!
You> Hello!
Server> How is the project going?
You> Pretty well!
```

The colors are applied locally using ANSI escape codes. The actual network messages and log files contain plain text.

## How It Works

1. The server creates a TCP socket using `socket()`, assigns port 1234 with `bind()`, starts listening with `listen()`, and accepts a client with `accept()`.
2. The client creates a socket and connects using `connect()`.
3. Both programs use `poll()` to wait for either keyboard input or socket data.
4. Local messages are transmitted using `send()`; incoming bytes are read using `recv()` and assembled into newline-terminated messages.
5. Messages are displayed with different colors and written to a local timestamped log.
6. When a user enters `/quit` or the peer disconnects, the program closes its socket and log file.

## Chat Logs

Running the programs creates `server_chat.log` and `client_chat.log` in their respective working directories. These are local output files and are excluded from Git by `.gitignore`.
