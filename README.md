# 🌊 Tide — Terminal C/C++ IDE

**Tide** (`T:IDE`) is an Integrated Development Environment designed for developing C and C++ applications directly inside a Linux terminal or terminal emulator. It features a JetBrains CLion-inspired 3-pane layout, real-time syntax highlighting, syntax error detection, and an integrated compilation output console.

---

## 📸 Layout Overview (CLion Terminal TUI)

```text
+------------------------------------------------------------------------------------+
| 🌊 Tide C/C++ IDE | [Ctrl+B] Build | [Ctrl+S] Save | [Ctrl+Q] Quit                 |
+----------------------+-------------------------------------------------------------+
| 📁 PROJECT           | 📑 main.cpp                                                 |
|  📄 main.cpp         |   1 │ #include <iostream>                                   |
|  📄 CMakeLists.txt   |   2 │ int main() {                                          |
|  📄 Makefile         |   3 │     std::cout << "Hello Tide!" << std::endl;          |
|  📄 README.md        |   4 │     return 0;                                         |
|                      |   5 │ }                                                     |
|                      +-------------------------------------------------------------+
|                      | 🔨 BUILD OUTPUT (CLion Terminal Block)                      |
|                      |   [Tide Build] Executing: g++ -std=c++20 main.cpp -o main   |
|                      |   [Tide Build] SUCCESS! Compilation finished.               |
+----------------------+-------------------------------------------------------------+
|  C++20 | Line: 1, Col: 1 | [SAVED] | Ready                                         |
+------------------------------------------------------------------------------------+
```

---

## 📦 Prerequisites

* **OS:** Linux (Ubuntu 22.04+, Debian 12+, Linux Mint, Fedora, Arch)
* **Compiler:** `g++` (supporting C++20 or later)
* **Build Tools:** `make` and/or `cmake` (version 3.16+)

On Debian/Ubuntu/Mint:
```bash
sudo apt update
sudo apt install -y build-essential cmake g++
```

---

## 🔨 How to Build

Tide supports building with either **Make** or **CMake**.

### Option A: Building with Make (Quickstart)

```bash
# Build the Tide executable (output lands in bin/tide)
make

# Run all unit tests and E2E verification harness
make test

# Clean build artifacts
make clean
```

### Option B: Building with CMake

```bash
# Configure the build directory
cmake -B build

# Compile the tide executable and test targets
cmake --build build

# Run automated tests via CTest
ctest --test-dir build
```

---

## 🚀 Running Tide

### Interactive TUI Mode
Launch Tide with an optional source file:
```bash
./bin/tide main.cpp
# OR if built with CMake:
./build/tide main.cpp
```

### Headless Verification Mode
Run Tide non-interactively to inspect syntax and execute test builds:
```bash
./bin/tide --test-run main.cpp
```

---

## ⌨️ Keyboard Shortcuts

| Shortcut | Action | Description |
| :--- | :--- | :--- |
| **`Ctrl + B`** | **Build Project** | Triggers in-IDE compilation (`g++` / `make`) and streams output to bottom console. |
| **`Ctrl + S`** | **Save File** | Saves current editor buffer to disk. |
| **`Ctrl + Q`** | **Quit IDE** | Safely restores terminal raw mode and exits Tide. |
| **`↑ / ↓ / ← / →`**| **Navigation** | Moves the cursor across code lines and columns. |

---

## 🧪 Testing & Verification

Tide is developed using **Traceability-Driven Development (TDD-RTM)** with 100% automated test coverage:

* `tests/unit/test_buffer_manager.cpp` — File I/O, line insertion, deletion, and buffer management.
* `tests/unit/test_syntax_highlighter.cpp` — C++20 keyword, type, comment, and string tokenization.
* `tests/unit/test_syntax_checker.cpp` — Bracket mismatch and syntax error detection.
* `tests/unit/test_build_engine.cpp` — Asynchronous compilation execution and log classification.
* `tests/e2e/test_tide_e2e_harness.cpp` — End-to-end verification across all business requirements.

See `docs/traceability/US-001-tide-ide-traceability-matrix.md` for full traceability details.
