# 📜 Bofur's Business Requirements Document — US-003 Branding & Naming Cleanup

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 🗂️ User Story & Business Requirements

### US-003: Branding & Naming Cleanup
* **BR-009 (Generic IDE Branding):** Remove all references to proprietary third-party product names (`JetBrains`, `CLion`) across the entire repository (documentation, specifications, test harnesses, and code comments), replacing them with `Generic IDE` or `T:IDE$`.
* **BR-010 (TUI Header Title Specification):** The TUI header bar in `WindowManager.cpp` must keep the wave emoji (`🌊`), display the exact application name `T:IDE$`, and omit `(CLion TUI)`.
