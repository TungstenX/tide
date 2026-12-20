# 📜 Bofur's Business Requirements Document — US-006 Rendering & TTY Compatibility

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 🗂️ User Story & Business Requirements

### US-006: Rendering Performance, Uniform Sidebar Width & TTY Unicode Compatibility
* **BR-019 (Screen Flicker Elimination via Single Atomic Flush):** All terminal draw commands for screen frames, windows, and menu overlays must be batched into a single string buffer before flushing to stdout, eliminating visual flicker (especially on Linux console TTYs).
* **BR-020 (Uniform Sidebar Entry Width Alignment):** In the Project Window (Sidebar), every file entry row must compute display width via `getDisplayWidth()` and pad trailing spaces to `dims.sidebarWidth - 1`, ensuring all rows have identical visual width and perfectly aligned vertical right borders (`│`).
* **BR-021 (Real Linux Terminal TTY Detection & Unicode Fallbacks):** Tide must inspect `TERM` environment variables and terminal properties to detect real Linux console TTYs (`TERM=linux`). When running in a real Linux console TTY, non-supported full Unicode symbols (`🌊`, `📁`, `⚙️`, `🔨`, `📄`) must be automatically replaced with safe ASCII fallbacks (`~`, `+`, `*`, `[B]`, `-`). Full Unicode symbols are kept in graphical terminal emulators.
