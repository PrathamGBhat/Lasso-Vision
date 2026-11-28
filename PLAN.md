# Lasso-Vision — Project Pivot Plan (Fedora + C)

## Goal

Replace the Windows/Python/Docker/LiteLLM stack with a minimal, zero-idle-RAM **Fedora + C** utility:

> **Hotkey → Area Screenshot (copied to clipboard) → Open configured AI URL in browser → `Ctrl+V`**

---

## Phase 1: Repository Reset
- **Clean up old stack**: Remove the Windows/Python/Docker directories and files (`backend/`, `frontend/`, `deployment/`, `windows/`, `utils/`, `windows_requirements.txt`, `.env.example`, `logs/`). Old code remains accessible in git history if ever needed.
- **Minimal project structure**:
  - `src/` — C source code
  - `Makefile` — build and install targets
  - `README.md` — setup, usage, and shortcut instructions

## Phase 2: Environment & Tooling Alignment
- **Desktop Environment check**: Confirm the Fedora desktop/compositor in use (GNOME, KDE Plasma, or wlroots such as Sway/Hyprland) so screenshot and clipboard commands use native tools.
- **System dependencies**: Verify `gcc`, `make`, the DE's native area-screenshot + clipboard tools, and `xdg-open` are available.

## Phase 3: Core C Utility
- **Screenshot & clipboard capture**: Launch the native area-selection screenshot tool, copy the capture to the clipboard, and wait for exit status (aborting cleanly without opening a browser tab if cancelled via `Esc`).
- **URL target selection**: Persist the active target URL in a lightweight user config file (e.g., `~/.config/lasso-vision/url`) with a simple switching mechanism for presets (`gemini`, `chatgpt`, `claude`, or any custom URL).
- **Browser launch**: Open the configured URL in the default browser via `xdg-open`, ready for `Ctrl+V`.

## Phase 4: Build & System Integration
- **Build & install**: Compile via `make` and install the binary to `~/.local/bin/` (or `/usr/local/bin/`).
- **OS hotkey binding**: Bind the desired shortcut (e.g., `Ctrl+Shift+F9`) in Fedora's system keyboard settings directly to the binary—eliminating the need for a background daemon (**0 MB idle RAM**).

## Phase 5: Verification & Polish
- **End-to-end test**: Verify hotkey trigger → region capture → clipboard image → browser launch to configured AI → `Esc` cancellation → URL switching.
- **Documentation**: Update `README.md` with build, install, URL-switching, and Fedora keyboard shortcut instructions.
