# 📜 Bofur's Business Requirements Document — US-002 Build System & Documentation

**Project:** Tide C/C++ Terminal IDE  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 🗂️ User Story & Business Requirements

### US-002: Build System & Repository Documentation
* **BR-007 (Complete Build System Files):** The repository must include both `Makefile` and `CMakeLists.txt` build configuration files to support both legacy `make` and modern `cmake` build environments on standard Linux distributions.
* **BR-008 (Comprehensive README Build Documentation):** The `README.md` file must be updated to clearly explain:
  1. System prerequisites and package requirements (`g++`, `make`, `cmake`).
  2. Step-by-step build instructions using both `make` and `cmake`.
  3. How to execute automated unit tests and the E2E verification harness.
  4. How to launch and operate the Tide TUI IDE (keybinding reference table).
