# 📜 Bofur's Business Requirements Document — US-005 Localization & Sub-Menu Windows

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 🗂️ User Story & Business Requirements

### US-005: Localization Manager & Multi-Level Sub-Menu Windows
* **BR-014 (Translations.csv & UI Translation Engine):** All user-visible UI text strings (header titles, menu item labels, panel headers, and status messages) must be dynamic, loaded from `Translations.csv` located in the application binary directory using a translation lookup key. Default language is `en_GB`.
* **BR-015 (1st Sub-Level Menu Window for "File >"):** Pressing Enter or Right Arrow when `"File >"` is highlighted in the main menu opens the 1st sub-level menu window anchored adjacent to the main menu. Contains items: `"New >"`, `"📁 Open ..."`, `"Recent Projects >"`, `"Close Project"`, `"⚙️ Settings..."`, and `"Exit"`.
* **BR-016 (2nd Sub-Level Menu Window for "New >"):** Pressing Enter or Right Arrow when `"New >"` is selected in the 1st sub-level menu opens a 2nd sub-level menu window containing: `"Project..."`, `"File..."`, `"C/CPP File..."`, `"H File..."`, and `"Directory..."`.
* **BR-017 (Top Z-Order Overlay for All Sub-Menu Windows):** The top-level menu and all nested sub-menu windows must render with top Z-order priority (drawn last), overlaying both the left project sidebar and right editor panes without visual clipping.
* **BR-018 (UTF-8 Display-Width Menu Item Alignment):** Sub-menu padding calculations must use visual terminal column width rather than raw string byte size so that items containing multi-byte UTF-8 icons (`📁 Open ...`, `⚙️ Settings...`) match the exact visual width and border alignment of all other items in the sub-menu box.
