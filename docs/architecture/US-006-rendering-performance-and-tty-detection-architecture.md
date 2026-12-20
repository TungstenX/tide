# 🏛️ Brokkr's Functional Architecture Specification — US-006 Rendering & TTY Detection

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Brokkr Keystone (Solutions Architect)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification |
| :--- | :--- | :--- |
| **`FR-019`** | `BR-019` | **Single-Flush Atomic Frame Buffer Engine:** Replaces direct `std::cout` stream flushes during rendering in `WindowManager` with a unified `std::ostringstream frameBuffer`. Writes full screen buffer in one atomic operation, completely eliminating screen flickering on Linux TTY consoles. |
| **`FR-020`** | `BR-020` | **Sidebar Display-Width Padding:** Updates `renderSidebar()` to use `getDisplayWidth()` on file entry strings (`" 📄 " + filename`), padding spaces up to `width - 1` columns before printing right border `│`. |
| **`FR-021`** | `BR-021` | **Linux Console TTY Detector & Symbol Sanitizer:** Implements `Terminal::isRealTTYConsole()` inspecting `TERM` env var (`"linux"`, `"console"`). Exposes `Terminal::getIcon(symbol, asciiFallback)` to substitute `🌊` -> `~`, `📁` -> `+`, `⚙️` -> `*`, `🔨` -> `[B]`, `📄` -> `-` on real console TTYs. |
