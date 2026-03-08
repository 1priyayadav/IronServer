# Multithreaded C++ HTTP Web Server

A lightweight, robust, native C++ Web Server demonstrating advanced POSIX socket programming, multi-threading (Thread Pool), and HTTP protocol knowledge.

**Live Demo Hosted on Render:** [https://ironserver.onrender.com](https://ironserver.onrender.com)

## Features
- **POSIX Sockets**: Implements low-level socket programming (`<sys/socket.h>`) targeting Unix/Linux systems.
- **Thread Pool & Request Queue**: Uses the Producer-Consumer pattern (`std::mutex`, `std::condition_variable`) to efficiently reuse worker threads instead of spawning a new thread per request.
- **HTTP Request Parsing**: Extracts HTTP Methods, URIs, and Headers.
- **MIME Type Support**: Serves multiple file types accurately (`.html`, `.css`, `.js`, `.png`, `.jpg`, `.json`, `.txt`).
- **Security Check (Path Traversal)**: Rejects dangerous URI paths containing `..` with an HTTP 400 Bad Request.
- **Directory Defaulting**: Requests mapping to `/` automatically resolve to `/index.html`.
- **System Observability**: Implements file-based thread-safe logging and periodically tracks performance metrics (Requests Served & Active Connections).
- **Graceful Shutdown**: Catches `SIGINT` (Ctrl+C) signals to properly close listening sockets, join worker threads, and ensure no memory leaks occur.

## Project Structure
```text
cpp-web-server/
│
├── src/                    # Source files
│   ├── logger.cpp          # Thread-safe logging execution
│   ├── request_parser.cpp  # HTTP Request structure and safety
│   ├── response_builder.cpp# MIME Types and Response string generation
│   ├── thread_pool.cpp     # Worker thread management
│   └── server.cpp          # Main socket listening & Metrics
│
├── include/                # Header files
├── static/                 # Served HTTP content
│
├── logs/                   # Log file output path
└── Makefile                # G++ compilation rules
```

## Compilation and Execution

**Prerequisites:** 
A Linux environment (or WSL/MSYS2) with `g++` and `make`.

1. **Compile**:
```bash
make
```

2. **Run** (Default Port is 8080):
```bash
./server 8080
```

## Testing and Verification

### 1. Basic Web Browsing
Open a web browser and navigate to:
```
http://localhost:8080/
```
You should see the successful HTML page, and inspecting the Network Tab will verify the appropriate MIME types (`text/css`, `application/javascript`, `image/png`).

### 2. Path Traversal Test (Security Check)
Run the following cURL test:
```bash
curl -v http://localhost:8080/../../etc/passwd
```
**Expected Outcome:** `HTTP/1.1 400 Bad Request`

### 3. Load Testing
To benchmark the Thread Pool's ability to queue and dispatch requests efficiently, use Apache Benchmark (`ab`):
```bash
ab -n 1000 -c 50 http://localhost:8080/
```
_Parameters:_
- `-n 1000` : Total number of requests to perform.
- `-c 50`    : Concurrency (Number of multiple requests to perform at a time).

While running, you can monitor the application's terminal to observe the periodic Performance Metrics logger:
`[2026-03-09 11:30:10] METRICS | Requests served: 1000 | Active connections: 0`

