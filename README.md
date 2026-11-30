# CppChat

A TCP-based, multi-client chat application written in C++17 using POSIX sockets. A central server accepts connections from multiple clients and relays each message to the other connected clients in real time.

## Table of Contents

- [Introduction](#introduction)
- [Features](#features)
- [Technology Stack](#technology-stack)
- [Architecture](#architecture)
- [Project Structure](#project-structure)
- [Prerequisites](#prerequisites)
- [Installation and Setup](#installation-and-setup)
- [Usage](#usage)
- [Technical Concepts](#technical-concepts)
- [Future Improvements](#future-improvements)
- [Contributing](#contributing)
- [License](#license)

## Introduction

CppChat demonstrates how networked applications communicate over TCP. Clients never talk to each other directly. Every client connects to one central server, which receives each client's messages and forwards them to everyone else. Users can therefore chat without knowing each other's network addresses.

The project is a practical reference for socket programming, client-server design, and handling multiple simultaneous connections in C++.

**How communication works:**

1. The server creates a listening TCP socket on a port.
2. Each client connects to the server's IP address and port.
3. The server accepts the connection and serves that client in its own thread.
4. When a client sends a line of text, the server relays it to all other connected clients.

## Features

- TCP socket-based communication (IPv4)
- Client-server architecture
- Support for multiple clients
- Concurrent client handling (one thread per connected client)
- Real-time message exchange
- Join and leave notices for connected clients
- Graceful server shutdown on `SIGINT` / `SIGTERM`
- Newline-delimited message framing with a 4096-byte line limit

## Technology Stack

| Component | Technology |
|-----------|------------|
| Language | C++17 |
| Platform | Linux / Ubuntu (including WSL) |
| Networking | TCP/IP, POSIX sockets |
| Concurrency | `std::thread`, `std::mutex`, `std::condition_variable` |
| Build system | CMake (3.16+) |
| Compiler | GCC / G++ |

## Architecture

All traffic passes through the server.

```mermaid
flowchart LR
    C1[Client 1] -->|send| S((Chat Server))
    C2[Client 2] -->|send| S
    C3[Client N] -->|send| S
    S -->|relay| D1[Client 1]
    S -->|relay| D2[Client 2]
    S -->|relay| D3[Client N]
```

**Server**
- Creates, binds and listens on a TCP socket, then accepts connections.
- Starts one thread per accepted client to read that client's messages.
- Keeps the set of connected clients in a mutex-protected map and relays each message to every client except the sender.

**Client**
- Connects to the server's host and port.
- The main thread reads lines from the terminal and sends them; a second thread prints everything received from the server.

## Project Structure

```text
cpp-chat/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── include/
│   └── chat/
│       ├── socket_utils.hpp
│       └── server.hpp
├── src/
│   ├── socket_utils.cpp
│   ├── server.cpp
│   ├── server_main.cpp
│   └── client_main.cpp
├── tests/
│   └── test_line_buffer.cpp
└── docs/
    └── protocol.md
```

| Path | Purpose |
|------|---------|
| `CMakeLists.txt` | Builds the `chat_core` library, `chat_server`, `chat_client` and the test |
| `include/chat/socket_utils.hpp` | RAII `Socket` wrapper, `send_all`, listen/connect helpers, `LineBuffer` |
| `include/chat/server.hpp` | `ChatServer` class declaration |
| `src/socket_utils.cpp` | Implementation of the socket helpers and line framing |
| `src/server.cpp` | Accept loop, per-client handler, broadcast, shutdown logic |
| `src/server_main.cpp` | Server entry point and signal handling |
| `src/client_main.cpp` | Client entry point |
| `tests/test_line_buffer.cpp` | Unit tests for message framing and port parsing |
| `docs/protocol.md` | Description of the wire protocol |

## Prerequisites

- Linux, or Windows with WSL running Ubuntu
- GCC/G++ with C++17 support
- CMake 3.16 or newer
- Basic terminal knowledge

```bash
sudo apt update
sudo apt install build-essential cmake git
```

## Installation and Setup

```bash
git clone https://github.com/<your-username>/<your-repo>.git
cd <your-repo>

mkdir build
cd build
cmake ..
cmake --build .
```

This produces `chat_server`, `chat_client` and `test_line_buffer` in the `build/` directory.

Run the tests:

```bash
ctest --output-on-failure
```

## Usage

**1. Start the server**

```bash
./chat_server [port]
```

The default port is `8080`.

**2. Connect clients**

Open a separate terminal for each client:

```bash
./chat_client [host] [port]
```

Defaults are `127.0.0.1` and `8080`. To connect from another machine, pass the server's IP address.

**3. Exchange messages**

Type a message and press Enter. The server relays it to all other clients:

```text
Connected to 127.0.0.1:8080. Type /quit or press Ctrl+D to exit.
Welcome! You are Client 1. Type a message and press Enter.
* Client 2 joined
[Client 2] hi there
```

**4. Disconnect**

Type `/quit` or press `Ctrl+D` in a client. Other clients are notified that it left. Stop the server with `Ctrl+C`; it closes all connections and exits cleanly.

## Technical Concepts

**TCP sockets.** TCP provides a reliable, ordered, connection-oriented byte stream. A socket is the OS handle a program uses to access it.

**IPv4 addressing.** An endpoint is an IPv4 address plus a port (for example `127.0.0.1:8080`). The loopback address `127.0.0.1` refers to the local machine; the server listens on all interfaces (`0.0.0.0`).

**Socket creation.** `socket(AF_INET, SOCK_STREAM, 0)` creates an IPv4 TCP socket and returns a file descriptor. The project wraps it in an RAII `Socket` class so descriptors are always closed.

**Server-side calls.**
- `bind()` associates the socket with a local address and port.
- `listen()` marks the socket as passive and queues incoming connection requests.
- `accept()` returns a new socket dedicated to a connecting client.

**Client-side call.**
- `connect()` opens a connection to the server (after resolving the host with `getaddrinfo`).

**Data transfer.**
- `send()` writes bytes; `send_all()` loops until the whole buffer is written.
- `recv()` reads bytes and returns 0 when the peer closes the connection.
- TCP preserves no message boundaries, so messages are newline-terminated and reassembled by `LineBuffer`.

**Concurrent client handling.** The server's main thread accepts connections, and each client gets its own handler thread. A mutex protects the shared client table. The accept loop uses `poll()` with a timeout so shutdown requests are noticed promptly.

## Future Improvements

The following are not currently implemented:

- Private (direct) messaging
- User authentication and nicknames
- Message history
- Encrypted communication (TLS)
- IPv6 support
- GUI client
- Integration tests and a thread pool or `epoll`-based server for larger numbers of clients

## Contributing

1. Fork the repository.
2. Create a feature branch: `git checkout -b feature/your-feature`
3. Make your changes, following the existing code style.
4. Confirm the project builds and `ctest` passes.
5. Commit with a clear message and push the branch.
6. Open a pull request describing the change and its motivation.

For larger changes, please open an issue first to discuss the approach.

## License

This project is intended to be released under the MIT License. Add a `LICENSE` file containing the text below to the repository root; until that file exists, the repository is not formally licensed.

```text
MIT License

Copyright (c) <2026> <Ayush Garg>

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```
