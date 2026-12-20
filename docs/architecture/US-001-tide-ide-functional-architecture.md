# 🏛️ Brokkr's Functional Architecture Specification — Tide C/C++ Terminal IDE

**Project:** Tide  
**Author:** Brokkr Keystone (Solutions Architect)  
**Status:** Approved  

---

## 🏗️ System Architecture & Component Mapping

```text
+-----------------------------------------------------------------------------------+
|                                  TideApp (Main)                                   |
+------------------------------------------+----------------------------------------+
                                           |
             +-----------------------------+-----------------------------+
             |                                                           |
  [WindowManager (ncurses)]                                      [EditorEngine]
  ├── SidebarWin (Files)                                         ├── BufferManager
  ├── EditorWin (Source Code)                                    ├── SyntaxHighlighter (C/C++)
  ├── OutputWin (Build Console)                                  └── SyntaxChecker (Error Marking)
  └── StatusWin (Keybinds & State)                                       |
                                                                         v
                                                                 [BuildEngine] (g++/make)
```

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification & C++ Component |
| :--- | :--- | :--- |
| **`FR-001`** | `BR-001` | **`TideApp` NCurses Lifecycle:** Initialize `initscr()`, `raw()`, `noecho()`, `keypad()`, `start_color()`, and define 8 color pairs. Handle graceful exit and terminal cleanup. |
| **`FR-002`** | `BR-002` | **`WindowManager` Layout Manager:** Calculates terminal dimensions (`getmaxyx`) and allocates 3 distinct `WINDOW*` panes + status bar following a Generic IDE structure: Sidebar (20% W), Editor (80% W, 70% H), Output Panel (80% W, 30% H). |
| **`FR-003`** | `BR-003` | **`SyntaxHighlighter` Tokenizer:** Lexical analyzer for C/C++ supporting keywords (`if`, `else`, `for`, `while`, `return`, `class`, `struct`), types (`int`, `char`, `void`, `double`, `bool`, `auto`, `std::string`), strings, comments (`//`, `/* */`), and preprocessor directives (`#include`, `#define`). |
| **`FR-004`** | `BR-004` | **`SyntaxChecker` Error Diagnostics:** Inspects active editor buffer for bracket mismatch `()`, `[]`, `{}`, unclosed string literals, and missing semicolons, marking error lines with red attributes. |
| **`FR-005`** | `BR-005` | **`BuildEngine` Process Execution:** Spawns build pipeline via `popen("g++ -Wall ...")` or `make`, capturing stdout/stderr without blocking TUI event loop. |
| **`FR-006`** | `BR-006` | **`OutputConsole` Stream Renderer:** Renders compiler outputs in `OutputWin`, highlighting compiler warnings in yellow and errors in bold red, with cursor scrolling support. |
