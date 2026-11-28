# Implementation Plan — `v0.2.0` (Core Capture & Browser Launch)

## Goal
Implement the core workflow in `src/main.c`: trigger KDE's region screenshot (`spectacle -r -b -c`), abort cleanly if cancelled (`Esc`), and open the default AI URL (`https://gemini.google.com/app`) via `xdg-open` before exiting immediately (**0 MB idle RAM**).

---

## Phase 1: Core C Implementation (`src/main.c`)

1. **POSIX C11 Setup**
   - Define `#define _POSIX_C_SOURCE 200809L` before standard headers so `fork`, `execvp`, `waitpid`, and `_exit` compile cleanly under `-std=c11 -Wall -Wextra -Werror`.
2. **Process Helper (`run_command`)**
   - Implement `static int run_command(char *const argv[])`:
     - `fork()` child process; in child, call `execvp(argv[0], argv)` and `_exit(127)` on failure.
     - In parent, `waitpid(pid, &status, 0)` (retrying on `EINTR`) and return the child's exit status (`WIFEXITED(status) ? WEXITSTATUS(status) : 1`).
3. **Main Workflow**
   - Support `--version` (prints `lasso-vision v0.2.0` and exits `0`) for quick version checks.
   - Run `spectacle -r -b -c`:
     - If exit status `!= 0` (e.g., user pressed `Esc` to cancel), return `0` (clean cancel) without opening a browser tab.
   - Run `xdg-open https://gemini.google.com/app` and return its exit status.

---

## Phase 2: Build & Test Target (`Makefile`)

- Update `test` target in `Makefile` using `.ONESHELL:` to run:
  1. `--version` smoke check.
  2. Automated `PATH`-mocked integration tests (using temporary stub `spectacle` and `xdg-open` scripts in `/tmp`, cleaned up afterward) so the real `fork`/`execvp`/`waitpid` logic is tested without requiring interactive GUI clicks.

---

## Phase 3: Tests & Verification

| Test | How it runs | Expected Result |
| :--- | :--- | :--- |
| **1. Strict build** | `make clean && make` | Compiles with zero warnings under `-Wall -Wextra -Werror -std=c11` |
| **2. Version smoke test** | `./lasso-vision --version` | Prints `lasso-vision v0.2.0` and exits `0` |
| **3. Capture success (mocked)** | `make test` (stub `spectacle` exits `0`) | Stub `xdg-open` is called with `https://gemini.google.com/app`; exits `0` |
| **4. Capture cancel / `Esc` (mocked)** | `make test` (stub `spectacle` exits `1`) | Stub `xdg-open` is **not** called; exits `0` |
| **5. Live KDE check (manual)** | Run `./lasso-vision` on KDE Plasma | Select region → clipboard has image + Gemini tab opens; press `Esc` → no tab opens |
