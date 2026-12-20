# 🏛️ Brokkr's Functional Architecture Specification — US-004 Config & Menu Window

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Brokkr Keystone (Solutions Architect)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification |
| :--- | :--- | :--- |
| **`FR-011`** | `BR-011` | **`ConfigManager` Class (`ConfigManager.hpp/.cpp`):** Detects binary directory using `/proc/self/exe` (or `argv[0]` path resolution). Checks if `config.conf` exists in the binary directory. Parses key-value pairs (e.g. `build_command=make`, `tab_size=4`) into an internal map and exposes getter methods. |
| **`FR-012`** | `BR-012` | **Header Hamburger Icon & `Alt+\` Overlay Menu:** Updates `WindowManager::renderHeader` to render ` ☰ | 🌊 T:IDE$ ... `. Extends `Terminal::readKey()` to recognize `Alt + \` (ASCII 27 followed by 92 `\`). Toggles boolean `isMenuOpen` in `WindowManager` to render a vertical menu box at (Row 2, Col 1, Width 16, Height 6) overlaying the left sidebar. |
| **`FR-013`** | `BR-013` | **`File >` Menu Item & Default Highlight:** Initializes vertical menu list with `File >` as the primary entry (`selectedIdx = 0`). Renders `File >` with an active highlight style (gold background, dark text) when the menu window is open. |
