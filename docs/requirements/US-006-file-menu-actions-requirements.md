# 📜 Bofur's Business Requirements Document — US-006 File Menu Interactive Actions

**Project:** Tide C/C++ Terminal IDE (`T:IDE$`)  
**Author:** Bofur Quill-Scribe (Business Analyst)  
**Model:** DeepSeek (`deepseek/deepseek-chat`)  
**Status:** Approved  

---

## 🗂️ User Story & Business Requirements

### US-006: File Menu Interactive Actions & Modal File Dialogs
* **BR-022 (`File -> New >` Sub-Menu Dialogs & Extension Auto-Append):** Selecting an entry under `File -> New >` (`Project...`, `File...`, `C/CPP File...`, `H File...`, `Directory...`) displays an interactive modal dialog requesting target directory and file name. For `C/CPP File...`, auto-append `.cpp` if missing; for `H File...`, auto-append `.h` if missing. Create the file and open an empty buffer in the editor.
* **BR-023 (`File -> Open ...` File Dialog):** Selecting `File -> Open ...` opens a modal dialog prompting for file path. Loads the selected file into `BufferManager` and updates the active editor buffer.
* **BR-024 (`File -> Exit`, `Close Project`, `Settings...` Actions):**
  * `Exit`: Quits the application loop immediately.
  * `Close Project`: Resets active buffer to an empty untitled editor state.
  * `Settings...`: Displays current configuration settings in a modal dialog.
