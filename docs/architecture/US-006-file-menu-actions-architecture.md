# 🏛️ Brokkr's Functional Architecture Specification — US-006 File Menu Actions

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Brokkr Keystone (Solutions Architect)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification |
| :--- | :--- | :--- |
| **`FR-022`** | `BR-022` | **Modal Input Dialog & File Creation:** Implements `showInputDialog()` in `WindowManager`. In `TideApp::handleMenuSelection()`, handles `New >` sub-menu items (`Project...`, `File...`, `C/CPP File...`, `H File...`, `Directory...`). Auto-appends `.cpp` or `.h` if missing, creates target file on disk, clears editor buffer (`buffer.newFile(path)`), and updates editor display. |
| **`FR-023`** | `BR-023` | **`File -> Open ...` Action:** Prompts for target file path via `showInputDialog()`. Loads specified file into `BufferManager` and updates editor line count and syntax highlighting. |
| **`FR-024`** | `BR-024` | **`File -> Exit`, `Close Project`, `Settings...` Handlers:** Implements action triggers in `TideApp::handleMenuSelection()`. `Exit` sets `running = false`; `Close Project` resets buffer state; `Settings...` displays modal message box with current `ConfigManager` key-value pairs. |
