# 📜 Bofur's Business Requirements Document — Tide C/C++ Terminal IDE

**Project:** Tide  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Status:** Approved  

---

## 📖 Overview
Tide is a C++ terminal-based Integrated Development Environment (`T:IDE$`) tailored for C and C++ developers running on Linux terminal environments. It provides a Generic IDE 3-pane layout, real-time syntax highlighting, syntax error detection, and integrated compilation output.

---

## 🗂️ User Stories & Business Requirements

### US-001: Terminal TUI Environment & Generic IDE Layout
* **BR-001 (Terminal Application):** The application must be written in C++ and run exclusively within a Linux terminal or terminal emulator using `ncurses` (no GUI window dependencies).
* **BR-002 (Generic IDE 3-Pane Layout):** The TUI interface must adopt a Generic IDE 3-pane layout consisting of:
  1. **Left Panel:** Project Tree / File Explorer.
  2. **Main Panel:** Code Editor View with line numbers.
  3. **Bottom Panel:** Build & Output Console.
  4. **Status Line:** File info, cursor position, active mode, and keybind hints.

### US-002: C/C++ Code Editor & Syntax Analysis
* **BR-003 (Syntax Highlighting):** The editor must perform real-time syntax highlighting for C and C++ source files (keywords, types, string literals, numbers, comments, and `#include` preprocessor directives).
* **BR-004 (Syntax Error Marking):** The editor must mark and highlight syntax errors inline or in the status/error gutter when invalid C/C++ code is detected.

### US-003: Integrated Compilation & Output Console
* **BR-005 (In-IDE Compilation):** The IDE must provide a shortcut key (e.g. `Ctrl+B` or `F9`) to invoke the compiler (`g++`/`gcc`/`make`) directly from within the application.
* **BR-006 (Build Console Output):** Compilation stdout/stderr must stream in real time into the bottom output panel, highlighting errors (`error:`) and warnings (`warning:`).
