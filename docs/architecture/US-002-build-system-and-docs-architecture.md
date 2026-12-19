# 🏛️ Brokkr's Functional Architecture Specification — US-002 Build System & Documentation

**Project:** Tide C/C++ Terminal IDE  
**Author:** Brokkr Keystone (Solutions Architect)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification |
| :--- | :--- | :--- |
| **`FR-007`** | `BR-007` | **`CMakeLists.txt` Specification:** CMake minimum version 3.16. Sets C++ standard to C++20 (`set(CMAKE_CXX_STANDARD 20)`). Defines main executable target `tide` from source files in `src/`. Defines test executable targets for unit tests and E2E harness in `tests/`. Both `Makefile` and `CMakeLists.txt` build artifacts to standard output locations. |
| **`FR-008`** | `BR-008` | **`README.md` Technical Architecture:** Structured documentation including: badges/header, project description, Generic IDE terminal layout diagram, prerequisites (`build-essential`, `cmake`, `g++`), Quickstart instructions for `make` and `cmake`, test execution instructions, and interactive keybinding reference (`Ctrl+B`, `Ctrl+S`, `Ctrl+Q`, Arrow navigation). |
