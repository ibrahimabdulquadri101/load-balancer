# Simple Load Balancer

A lightweight C++ TCP load balancer that forwards incoming client connections to healthy backend servers using a simple round-robin strategy. It also includes periodic backend health checks and a small command-line status interface.

## Overview

This project implements a minimal reverse proxy/load balancer with the following behavior:

- Accepts incoming TCP connections on a configured load balancer port
- Chooses the next healthy backend server in round-robin order
- Connects to the selected backend and forwards both requests and responses
- Marks unreachable backends as dead and skips them until they recover
- Exposes runtime status with a CLI while the service is running

The application is designed as a small learning project or backend service prototype rather than a full production-grade load balancer.

## Features

- Round-robin backend selection
- Health checking via socket connection attempts to each configured backend
- Automatic removal and re-enablement of unhealthy servers
- Simple configuration-driven backend list
- CLI commands for stats and server state
- CMake-based build setup

## Project Structure

```text
.
├── CMakeLists.txt
├── README.md
├── config/
│   └── server.txt
├── include/
│   ├── Balancer.h
│   ├── CLI.h
│   ├── HealthChecker.h
│   ├── Proxy.h
│   ├── Server.h
│   └── ServerPool.h
├── src/
│   ├── Balancer.cpp
│   ├── CLI.cpp
│   ├── HealthChecker.cpp
│   ├── Proxy.cpp
│   ├── ServerPool.cpp
│   └── main.cpp
└── build/
```

## Requirements

- C++17 compiler
- CMake 3.16 or newer
- POSIX-compatible socket support (works on macOS/Linux)
- Internet or localhost access to configured backend services

## Configuration

Backends are defined in `config/server.txt` using one server per line in the format:

```text
host:port
```

Example:

```text
127.0.0.1:8081
127.0.0.1:8082
127.0.0.1:8083
```

The application currently hardcodes the balancer port to `8080` in `src/main.cpp`.

## Build

From the project root:

```bash
cmake -S . -B build
cmake --build build
```

This creates the executable at:

```bash
./build/simple_load_balancer
```

## Run

Start the load balancer:

```bash
./build/simple_load_balancer
```

The service listens on port `8080` and loads upstream servers from `config/server.txt`.

## CLI Commands

While the application is running, you can send commands through stdin:

- `:stats` — show total server count, alive/dead counts, and per-server request totals
- `:servers` — show each backend and its current state
- `:quit` — shut down the balancer cleanly

Example:

```text
:stats
:servers
:quit
```

## How It Works

1. The balancer reads backend entries from the config file.
2. It binds to a listening socket on port `8080`.
3. For each incoming client connection, it selects the next healthy backend using a round-robin index.
4. It opens a connection to the chosen backend and forwards traffic in both directions.
5. A background health checker periodically attempts connections to each backend and toggles its alive/dead state.
6. The CLI gives visibility into backend health and traffic statistics.

## Notes

This is a small educational implementation and is not intended to replace production load balancers such as NGINX, HAProxy, Envoy, or Traefik. It is useful for understanding the core mechanics of proxying, backend health checks, and request distribution.
