# 🏛️ Brokkr's Functional Architecture Specification — US-005 Localization & Sub-Menus

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Brokkr Keystone (Solutions Architect)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 📋 Functional Requirements Mapping (`FR-xxx` -> `BR-xxx`)

| Functional Requirement (`FR-ID`) | Parent Business Requirement | Technical Specification |
| :--- | :--- | :--- |
| **`FR-014`** | `BR-014` | **`TranslationManager` Class (`TranslationManager.hpp/.cpp`):** Parses `Translations.csv` in binary directory. Implements `t(std::string key, std::string fallback)` string resolver for `en_GB`. Generates default `Translations.csv` if missing. |
| **`FR-015`** | `BR-015` | **1st Sub-Level Menu State & Rendering:** Implements `menuLevel 1` inside `WindowManager`. When `File >` is active and `Enter` or `Right Arrow` is pressed, opens sub-menu window at Col 18 with 6 menu options (`New >`, `📁 Open ...`, `Recent Projects >`, `Close Project`, `⚙️ Settings...`, `Exit`). |
| **`FR-016`** | `BR-016` | **2nd Sub-Level Menu State & Rendering:** Implements `menuLevel 2` inside `WindowManager`. When `New >` is selected in sub-menu 1 and `Enter` or `Right Arrow` is pressed, opens 2nd sub-menu window at Col 36 with 5 items (`Project...`, `File...`, `C/CPP File...`, `H File...`, `Directory...`). |
| **`FR-017`** | `BR-017` | **Top Z-Order Menu Overlay Pass:** Reorders `WindowManager::render()` pipeline so that `renderMenuOverlay(...)` executes as the final pass after sidebar, editor, build console, and status bar rendering, ensuring sub-menus overlay editor text cleanly. |
| **`FR-018`** | `BR-018` | **UTF-8 Column Width Padding Engine:** Implements `getDisplayWidth()` helper in `WindowManager` to accurately calculate display column width for strings containing multi-byte UTF-8 emoji (`📁`, `⚙️`). Pads menu items using display columns rather than byte size to guarantee consistent menu box widths. |
