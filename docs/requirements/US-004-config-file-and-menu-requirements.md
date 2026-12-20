# 📜 Bofur's Business Requirements Document — US-004 Config File & Navigation Menu

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 🗂️ User Story & Business Requirements

### US-004: Config File Persistence & Navigation Menu Window
* **BR-011 (Config File Auto-Load):** Tide must check for a configuration file named `config.conf` residing in the exact directory of the `tide` binary executable (e.g., `./bin/config.conf`). If present at application startup, Tide automatically parses and loads key-value settings.
* **BR-012 (Hamburger Icon, Separator & Alt+\ Menu Keymap):** The top header bar must render a hamburger icon (`☰`) and a vertical separator (`|`) preceding `🌊 T:IDE$`. Pressing the default keymap shortcut `Alt + \` toggles a vertical menu window anchored 1 line below the hamburger icon (Row 2, Col 1), overlaying the left sidebar pane.
* **BR-013 (File > Menu Entry & Default Highlight):** The vertical menu window contains an entry named `File >`. When the menu window is opened, `File >` is highlighted by default.
