# TCP Echo Server/Client in C

A minimal multithreaded TCP echo server and a matching client written in C using POSIX sockets. The server spawns one thread per connected client and echoes back whatever message it receives. Built as a learning project for low-level socket programming and the `pthread` API.

## Components

| File | Role |
|------|------|
| `server.c` | Multithreaded TCP echo server |
| `client.c` | Interactive TCP echo client |

## How It Works

- The **server** binds to port `8000` on all interfaces (`INADDR_ANY`), listens for incoming TCP connections, and spawns a dedicated `pthread` for each accepted client. Each thread reads from the client socket in a loop and sends the same payload back.
- The **client** connects to `127.0.0.1:8000`, reads a line from stdin, sends it to the server, and prints the echoed reply.

## Protocol

| Property | Value |
|----------|-------|
| Transport | TCP (`SOCK_STREAM`) |
| Network | IPv4 (`AF_INET`) |
| Port | `8000` |
| Server bind | `INADDR_ANY` |
| Client target | `127.0.0.1` |
| Receive buffer | 1 024 bytes |

## Build (POSIX / Linux / WSL)

```sh
gcc -o server server.c -lpthread
gcc -o client client.c
```

> Requires a POSIX-compatible environment (Linux, macOS, or WSL on Windows).

## Usage

Start the server in one terminal:

```sh
./server
# Server is listening on port 8000...
```

Connect with the client in another terminal:

```sh
./client
# Enter a message to send: hello
# Server echoed: hello
```

Multiple clients can connect simultaneously — each gets its own thread.

## Concurrency Model

- One `pthread` per accepted client (`pthread_create` → `handle_client`)
- Listen backlog: `10` (`MAX_CLIENTS`)
- Client state is passed via a heap-allocated `client_data` struct; the thread frees it on exit

## License

MIT
