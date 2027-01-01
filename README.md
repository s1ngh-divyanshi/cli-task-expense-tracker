# Task & Expense Tracker (CLI + Web UI)

A lightweight personal productivity tool written in modern C++ (C++17) featuring **two interfaces**—an interactive terminal CLI and a browser-based Web Dashboard powered by a local C++ REST API (`cpp-httplib`). Both modes share the same CSV persistence layer (`tracker_data.csv`).

---

## Features

- **Dual Interface (CLI & Web UI)**: Switch seamlessly between the terminal REPL menu and a responsive web dashboard running at `http://localhost:8080`.
- **Unified Management**: Track daily tasks (with completion statuses) and personal expenses in Indian Rupees (`₹`) in one place.
- **Categorization & Analytics**: Categorize entries (e.g., *Work*, *Food*, *Travel*) with automatic expense totals and visual category breakdown bars in the web UI.
- **REST API Backend**: Single-header `cpp-httplib` server with thread-safe (`std::mutex`) request handling and JSON serialization.
- **Persistent Storage**: Automatically saves state to `tracker_data.csv` using atomic temp-file writes to prevent data corruption.
- **Clean Separation of Concerns**: Decoupled C++ core (`Item`, `Tracker`), CLI (`main.cpp`), HTTP server (`server.cpp`), markup (`web/index.html`), and styles (`web/style.css`).
- **Developer Ready**: Preconfigured with `Makefile` and VS Code tasks/launch configs for building and GDB/LLDB debugging.

---

## Project Structure

```text
cli-tracker/
├── Makefile               # Builds both CLI (bin/tracker) and Web UI (bin/tracker_server)
├── README.md              # Project documentation
├── include/               # Header interfaces (.hpp / .h)
│   ├── Item.hpp           # Entity definitions and CSV serialization contracts
│   ├── Tracker.hpp        # Core business logic, getters, and storage management
│   └── httplib.h          # Single-header C++ HTTP library (cpp-httplib)
├── src/                   # Source implementations (.cpp)
│   ├── Item.cpp           # CSV parsing and serialization logic
│   ├── Tracker.cpp        # Data manipulation, aggregation, and file I/O
│   ├── main.cpp           # Interactive CLI menu loop (REPL)
│   └── server.cpp         # REST API & static file server for the Web UI
└── web/                   # Browser dashboard frontend
    ├── index.html         # Dashboard markup and API fetch logic
    └── style.css          # Theme variables and responsive layout styling
```

---

## Prerequisites

- **C++ Compiler**: `g++` (GCC 9+) or `clang++` (LLVM 10+) with C++17 and POSIX threads (`-pthread`) support
- **Build Tool**: `make` (optional, but recommended)
- **Debugger**: `gdb` (Linux/Windows) or `lldb` (macOS)

---

## Quick Start

### 1. Build Both Binaries

Using `make`:
```bash
make
```

Or compile directly via `g++`:
```bash
mkdir -p bin

# Build CLI
g++ -std=c++17 -Wall -Wextra -Iinclude src/main.cpp src/Item.cpp src/Tracker.cpp -o bin/tracker

# Build Web UI Server
g++ -std=c++17 -Wall -Wextra -Iinclude src/server.cpp src/Item.cpp src/Tracker.cpp -pthread -o bin/tracker_server
```

### 2. Run the Web UI Dashboard

```bash
# Linux / macOS
./bin/tracker_server

# Windows
.\bin\tracker_server.exe
```

Open **`http://localhost:8080`** in your browser. Press **`Control + C`** in the terminal to stop the server.

### 3. Run the CLI App

```bash
# Linux / macOS
./bin/tracker

# Windows
.\bin\tracker.exe
```

### 4. Clean Build Artifacts

```bash
make clean
```

---

## REST API Endpoints

When `./bin/tracker_server` is running on `http://localhost:8080`, it serves the following endpoints:

| Method | Endpoint | Description |
| :--- | :--- | :--- |
| `GET` | `/api/items` | Fetch all tasks and expenses as JSON |
| `POST` | `/api/items` | Create a new task or expense |
| `PUT` | `/api/items/:id/complete` | Mark an item as completed |
| `DELETE` | `/api/items/:id` | Delete an item by ID |
| `GET` | `/api/summary` | Get total expenses (`₹`) and category-wise breakdown |

---

## Storage Schema

Data persists automatically in `tracker_data.csv` using the following comma-separated structure:

| Column | Type | Description |
| :--- | :--- | :--- |
| `id` | Integer | Unique identifier generated on creation |
| `type` | String | `TASK` or `EXPENSE` |
| `title` | String | Description or item name |
| `category` | String | Grouping tag (e.g., `Work`, `Study`, `Food`) |
| `amount` | Float | Monetary value in `₹` (`0.00` for tasks) |
| `isCompleted` | Integer | `1` for completed/cleared, `0` for pending |
| `date` | String | Formatted date string (`YYYY-MM-DD`) |

---

## Development & Debugging

This project supports VS Code integration for building and debugging:

- **Build**: Press `Ctrl+Shift+B` (or `Cmd+Shift+B` on macOS) to run `make`.
- **Debug**: Press `F5` and choose either **Debug Web UI Server** (`bin/tracker_server`) or **Debug CLI Tracker** (`bin/tracker`) in `.vscode/launch.json`.

---

## License

Distributed under the [MIT License](https://www.google.com/search?q=LICENSE).