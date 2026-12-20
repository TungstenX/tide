# 🛡️ Sindri's Requirement Traceability Matrix (RTM) — Tide IDE

**Project:** Tide C/C++ Terminal IDE  
**Lead:** Sindri Scale-Guard (QA & Traceability)  
**Status:** 100% VERIFIED  

---

## 📊 End-to-End Requirement Traceability Matrix

| Business Req (`BR-ID`) | Story | Functional Req (`FR-ID`) | Production Code File & Component | Automated Unit Test | E2E Verification Test | Verification Status |
| :--- | :--- | :--- | :--- | :--- | :--- | :---: |
| **`BR-001`** (Terminal C++ App) | `US-001` | **`FR-001`** (Raw Mode Lifecycle) | `src/Terminal.cpp`<br>`src/TideApp.cpp` | `src/Terminal.cpp` lifecycle | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-002`** (Generic IDE Layout) | `US-001` | **`FR-002`** (3-Pane WindowManager) | `src/WindowManager.cpp`<br>`include/WindowManager.hpp` | Layout calc assertion | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-003`** (C/C++ Syntax Highlighting) | `US-002` | **`FR-003`** (Lexical Tokenizer) | `src/SyntaxHighlighter.cpp`<br>`include/SyntaxHighlighter.hpp` | `tests/unit/test_syntax_highlighter.cpp` | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-004`** (Syntax Error Diagnostics) | `US-002` | **`FR-004`** (Bracket/Syntax Checker) | `src/SyntaxChecker.cpp`<br>`include/SyntaxChecker.hpp` | `tests/unit/test_syntax_checker.cpp` | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-005`** (In-IDE Compilation) | `US-003` | **`FR-005`** (Process Pipe Execution) | `src/BuildEngine.cpp`<br>`include/BuildEngine.hpp` | `tests/unit/test_build_engine.cpp` | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-006`** (Build Console Output) | `US-003` | **`FR-006`** (Real-Time Output Stream) | `src/BuildEngine.cpp`<br>`src/WindowManager.cpp` | `tests/unit/test_build_engine.cpp` | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-007`** (Build System Files) | `US-004` | **`FR-007`** (CMake & Make Config) | `CMakeLists.txt`<br>`Makefile` | CMake & Make targets | `ctest --test-dir build` | **PASSED ✓** |
| **`BR-008`** (Build Documentation) | `US-004` | **`FR-008`** (README Instructions) | `README.md` | Doc verification | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-009`** (Generic IDE Branding) | `US-005` | **`FR-009`** (Purge Proprietary Names) | Whole Repository | Clean search verify | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |
| **`BR-010`** (T:IDE$ Header Title) | `US-005` | **`FR-010`** (RenderHeader Update) | `src/WindowManager.cpp` | UI string assertion | `tests/e2e/test_tide_e2e_harness.cpp` | **PASSED ✓** |

---

## 🧪 Verification Commands

```bash
# Run complete test suite (all unit tests + E2E harness)
make test

# Run interactive Tide IDE
./bin/tide main.cpp

# Run headless automated verification
./bin/tide --test-run main.cpp
```
