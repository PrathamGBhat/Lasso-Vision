# Implementation Plan — `v1.0.0` (System Integration & Release)

## Goal
Finalize **Lasso-Vision** for daily use on Fedora + KDE Plasma: bump to `v1.0.0`, verify `make install` / `make uninstall` to `~/.local/bin/lasso-vision`, complete `README.md` with KDE shortcut setup instructions, and run full verification.

> All existing comments in `src/main.c` and `Makefile` must be preserved unchanged.

---

## Phase 1: Version Bump & Final Documentation

1. **`src/main.c`**
   - Bump `VERSION` from `"v0.3.0"` to `"v1.0.0"`.
2. **`Makefile`**
   - Update `--version` expectation in `make test` to `lasso-vision v1.0.0`.
3. **`README.md`**
   - Document:
     - Requirements (`gcc`, `make`, `spectacle`, `xdg-open` on Fedora KDE Plasma)
     - Build, test, and install commands (`make`, `make test`, `make install`, `make uninstall`)
     - CLI usage (`--use <url>`, `--show`, `--version`, `--help`)
     - KDE Plasma shortcut binding (*System Settings → Keyboard → Shortcuts → Add New → Command or Script* → `~/.local/bin/lasso-vision`)
     - Config file location (`~/.config/lasso-vision/url`)

---

## Phase 2: Install & System Integration

1. Run `make install` to install the binary to `~/.local/bin/lasso-vision`.
2. Verify `~/.local/bin/lasso-vision --version` executes cleanly and is runnable.

---

## Phase 3: Tests & Verification

| Test | Command / Action | Expected Result |
| :--- | :--- | :--- |
| **1. Strict build** | `make clean && make` | Zero warnings under `-Wall -Wextra -Werror -std=c11` |
| **2. Automated suite** | `make test` | `PASS: all v1.0.0 tests` |
| **3. Install & run** | `make install && ~/.local/bin/lasso-vision --version` | Prints `lasso-vision v1.0.0` |
| **4. Uninstall test** | `make uninstall` (then `make install` to keep installed) | Removes and cleanly reinstalls binary |
| **5. Live KDE shortcut (manual)** | Bind hotkey in KDE Shortcuts → press hotkey → capture region → `Ctrl+V` in browser | Screenshot copied, browser opens configured URL; `Esc` cancels cleanly |
