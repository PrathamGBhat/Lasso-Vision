# Implementation Plan — `v0.3.0` (URL Config & CLI Switching)

## Goal
Add persistent URL configuration at `~/.config/lasso-vision/url` (respecting `XDG_CONFIG_HOME`) and CLI flags (`--use`, `--show`, `--help`) so the target AI URL can be switched anytime without recompiling.

> All existing comments in `src/main.c` and `Makefile` are preserved unchanged.

---

## Phase 1: Config Persistence & URL Validation (`src/main.c`)

1. **Version & Constants**
   - Bump `VERSION` to `"v0.3.0"`.
   - Keep `DEFAULT_URL` (`"https://gemini.google.com/app"`), `MAX_PATH_LEN` (`4096`), and `MAX_URL_LEN` (`2048`).
2. **Config Path & Directory Creation**
   - `ensure_dir`: Create directory with `mkdir(..., 0755)`, ignoring `EEXIST`.
   - `get_config_base`: Resolve `XDG_CONFIG_HOME` (if set and non-empty) or fall back to `$HOME/.config`.
   - `get_config_paths`: Ensure base config dir exists and build `~/.config/lasso-vision` and `~/.config/lasso-vision/url` paths.
3. **Read / Write / Validate Helpers**
   - `read_configured_url`: Reads the first line of the config file, strips trailing `\r`/`\n`/spaces, and falls back to `DEFAULT_URL` if missing or empty.
   - `is_valid_url`: Accepts full `http://` or `https://` URLs.
   - `write_configured_url`: Ensures config directory exists and writes the URL as a single line to the config file.

---

## Phase 2: CLI Flag Handling (`src/main.c`)

| Invocation | Behavior | Exit Code |
| :--- | :--- | :--- |
| `lasso-vision` (no args) | Read active URL → `spectacle -r -b -c` → if `0`, `xdg-open <url>` | `0` (or `xdg-open` code) |
| `lasso-vision --use <url>` | Validate & save URL to config, print confirmation, skip capture | `0` (or `1` if invalid/missing arg) |
| `lasso-vision --show` | Print active URL to `stdout` | `0` |
| `lasso-vision --help` / `-h` | Print usage | `0` |
| `lasso-vision --version` | Print `lasso-vision v0.3.0` | `0` |
| Unknown args | Print error + usage to `stderr` | `1` |

---

## Phase 3: Tests & Verification (`Makefile`)

`make test` uses `.ONESHELL:`, a temporary `XDG_CONFIG_HOME`, and mocked `spectacle`/`xdg-open` in `/tmp` so the user's real config is untouched:

| Test | Scenario | Expected Result |
| :--- | :--- | :--- |
| **1. Strict build** | `make clean && make` | Zero warnings under `-Wall -Wextra -Werror -std=c11` |
| **2. `--version` & `--help`** | Run both flags | Exits `0` with expected output |
| **3. Default `--show`** | No config file present | Prints `https://gemini.google.com/app` |
| **4. `--use https://chatgpt.com/`** | `--use` → `--show` → capture (`RC=0`) | Config updated; `xdg-open` receives `https://chatgpt.com/` |
| **5. `--use https://perplexity.ai`** | `--use` → `--show` | Overwrites config with `https://perplexity.ai` |
| **6. Invalid `--use` / unknown flag** | `--use not-a-url`, `--bogus` | Exits `1` without modifying config |
| **7. Cancelled capture (`Esc`)** | Capture (`RC=1`) | `xdg-open` is **not** called; exits `0` |
