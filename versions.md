# Lasso-Vision — Version Roadmap (Fedora + C)

## `v0.1.0` — Repo Reset & Build Skeleton
- Remove the old Windows/Python/Docker stack (`backend/`, `frontend/`, `deployment/`, `windows/`, `utils/`, `assets/`, `logs/`, `windows_requirements.txt`, `.env.example`).
- Set up the minimal project layout: `src/main.c`, `Makefile`, `.gitignore`, and a placeholder `README.md`.
- Verify `make` compiles a clean hello/stub binary with zero warnings (`-Wall -Wextra`).

## `v0.2.0` — Core Capture & Browser Launch
- Implement `spectacle -r -b -c` execution via `fork` + `execvp` + `waitpid` to trigger KDE region capture and copy directly to the clipboard.
- Handle `Esc` / cancelled captures (non-zero exit code) cleanly without opening a browser tab.
- Launch a hardcoded default AI URL (`https://gemini.google.com/app`) via `xdg-open` and exit immediately (**0 MB idle RAM**).

## `v0.3.0` — URL Config & CLI Switching
- Read the active target URL from `~/.config/lasso-vision/url` (falling back to the default if missing).
- Add preset lookup (`gemini`, `chatgpt`, `claude`) and custom `http://`/`https://` URL support.
- Add CLI flags:
  - `--use <preset|url>` — update `~/.config/lasso-vision/url` and exit
  - `--show` — print the currently configured URL
  - `--help` — print usage and available presets

## `v1.0.0` — System Integration & Release
- Finalize `Makefile` `install` / `uninstall` targets (`~/.local/bin/lasso-vision`).
- Document and verify KDE Plasma shortcut binding (*System Settings → Keyboard → Shortcuts → Command or Script*).
- Run full end-to-end verification (hotkey trigger, region capture, clipboard paste, `Esc` cancel, `--use` switching).
- Finalize `README.md` with build, install, CLI usage, and KDE shortcut setup instructions.
