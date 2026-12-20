# 🏛️ Brokkr's Functional Architecture Specification — US-003 Branding Cleanup

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Brokkr Keystone (Solutions Architect)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification |
| :--- | :--- | :--- |
| **`FR-009`** | `BR-009` | **Repository-Wide Nomenclature Purge:** Scan and sanitize `README.md`, `docs/requirements/`, `docs/architecture/`, `docs/traceability/`, `src/WindowManager.cpp`, and `tests/e2e/test_tide_e2e_harness.cpp`. Replace all instances of `JetBrains` and `CLion` with `Generic IDE` or `T:IDE$`. |
| **`FR-010`** | `BR-010` | **`WindowManager::renderHeader` Update:** Set header string to ` 🌊 T:IDE$ | [Ctrl+B] Build | [Ctrl+S] Save | [Ctrl+Q] Quit `. Set output panel title to ` 🔨 BUILD OUTPUT (Terminal Block) `. |
