# Implementation Plan — `v0.1.0` (Repo Reset & Build Skeleton)

## Goal
Reset the repository from the Windows/Python/Docker stack to a minimal Fedora + C project layout, organized into clear phases with automated build and smoke tests.

> All removed files remain preserved in git history.

---

## Phase 1: Legacy Stack Removal
Remove the Windows/Python/Docker directories and files from the working tree:
- Directories: `assets/`, `backend/`, `deployment/`, `frontend/`, `logs/`, `utils/`, `windows/`
- Files: `.env.example`, `windows_requirements.txt`

Retain:
- `.git/`
- `PLAN.md`
- `versions.md`

**Gate:** Confirm none of the legacy directories/files remain in the working tree.

---

## Phase 2: C Project Skeleton & Build System

### `src/main.c`
Minimal C11 entry point that prints `lasso-vision v0.1.0` to `stdout` and returns `0`.

### `Makefile`
- Compiler: `gcc` with `-Wall -Wextra -Werror -O2 -std=c11`
- Targets:
  - `all` (default): compiles `src/main.c` → `./lasso-vision`
  - `test`: builds `./lasso-vision` and runs smoke assertions (exit code `0` and expected stdout output)
  - `install`: installs binary to `$(PREFIX)/lasso-vision` (`PREFIX ?= $(HOME)/.local/bin`)
  - `uninstall`: removes `$(PREFIX)/lasso-vision`
  - `clean`: removes `./lasso-vision`

### `.gitignore`
Ignore C build outputs (`lasso-vision`, `*.o`, `*.out`).

### `README.md`
Minimal Fedora + C overview with `make`, `make test`, `make install`, and `make clean` commands.

---

## Phase 3: Tests & Verification

| Test | Command | Expected Result |
| :--- | :--- | :--- |
| **1. Legacy cleanup check** | `ls -A` | No `backend`, `frontend`, `deployment`, `windows`, `utils`, `assets`, `logs`, `.env.example`, or `windows_requirements.txt` |
| **2. Clean build (strict warnings)** | `make clean && make` | Exits `0` with zero warnings (`-Wall -Wextra -Werror`) |
| **3. Smoke test target** | `make test` | Runs `./lasso-vision`, verifies exit code `0` and output `lasso-vision v0.1.0` |
| **4. Clean target** | `make clean` | Removes `./lasso-vision` binary |
| **5. Git status check** | `git status --short` | Cleanly shows only expected deletions, updates, and new files |
