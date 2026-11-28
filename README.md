# Lasso-Vision

A minimal Fedora + KDE Plasma utility written in C (`0 MB` idle RAM):

> **Hotkey → Region Screenshot (`spectacle`) → Clipboard → Open AI URL (`xdg-open`) → `Ctrl+V`**

## Requirements

- Fedora (KDE Plasma)
- `gcc`, `make`
- `spectacle`
- `xdg-open` (`xdg-utils`)

## Build & Test

```bash
make
make test
```

## Install / Uninstall

```bash
make install     # installs to ~/.local/bin/lasso-vision
make uninstall
```

## KDE Plasma Shortcut Setup

1. Open **System Settings → Keyboard → Shortcuts**.
2. Click **Add New → Command or Script**.
3. Set the command to `~/.local/bin/lasso-vision` (or `lasso-vision` if `~/.local/bin` is on your `PATH`).
4. Assign your preferred shortcut (e.g., `Ctrl+Shift+F9`).
5. *(Optional)* To have your browser automatically come to the foreground when opened, set **System Settings → Window Management → Window Behavior → Focus → Focus stealing prevention** to **None**.

Pressing the shortcut launches `spectacle` in silent region-select mode (`-r -b -c -n`), verifies the capture wasn't cancelled with `Esc`, copies it to your clipboard, and opens your configured URL in your default browser.

## Usage

```bash
lasso-vision                           # capture region & open configured URL
lasso-vision --use https://chatgpt.com/ # set active AI URL
lasso-vision --show                    # print active AI URL
lasso-vision --version                 # print version
lasso-vision --help                    # show help
```

The active URL is stored in `~/.config/lasso-vision/url` (defaults to `https://gemini.google.com/app` if unset).
