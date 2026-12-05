# ft_irc

A lightweight IRC server written in **C++98**, implementing core IRC protocol functionality using non-blocking I/O and socket programming.

## Features

- TCP-based client connections
- Multiple clients handled simultaneously using `poll()`
- IRC message parsing and command dispatching
- Client registration (`PASS`, `NICK`, `USER`)
- Channel management and communication
- Private messaging
- Connection handling and error management
- IRC protocol responses and numeric replies

## Requirements

- C++ compiler
- Make
- Unix-like operating system

## Build

Clone the repository:

```bash
git clone <repository-url>
cd ft_irc
```

Compile the server:

```bash
make
```

## Usage

Start the server by providing a port and a server password:

```bash
./ircserv <port> <password>
```

Example:

```bash
./ircserv 3334 secret
```

Connect using an IRC client such as **HexChat**, **irssi**, or **WeeChat**.

Use the server address `127.0.0.1`, the configured port, and the server password to connect.

## Project Structure

```text
ft_irc/
├── includes/    # Header files
├── src/         # Source files
├── Makefile
└── README.md
```

## Protocol References

- [RFC 1459 – Internet Relay Chat Protocol](https://www.rfc-editor.org/rfc/rfc1459)
- [RFC 2812 – IRC Client Protocol](https://www.rfc-editor.org/rfc/rfc2812)

## About

This project is part of the 42 Network curriculum. Its goal is to build an IRC server while exploring TCP sockets, network communication, event-driven programming, and the IRC protocol.