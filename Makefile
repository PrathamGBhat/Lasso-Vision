CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -O2 -std=c11
TARGET  := lasso-vision
PREFIX  ?= $(HOME)/.local/bin

all: $(TARGET)

$(TARGET): src/main.c
	$(CC) $(CFLAGS) -o $@ $<

.ONESHELL:
SHELL := /bin/sh

test: $(TARGET)
	@set -e

	### Version & help smoke check
	ver=$$(./$(TARGET) --version)
	if [ "$$ver" != "lasso-vision v1.0.0" ]; then
		echo "FAIL: expected 'lasso-vision v1.0.0', got '$$ver'"
		exit 1
	fi
	./$(TARGET) --help >/dev/null

	### Setup mocked spectacle, xdg-open, and isolated XDG_CONFIG_HOME
	tmp=$$(mktemp -d)
	trap 'rm -rf "$$tmp"' EXIT
	export XDG_CONFIG_HOME="$$tmp/cfg"
	printf '#!/bin/sh\nout=""\nwhile [ $$# -gt 0 ]; do\n  if [ "$$1" = "-o" ]; then out="$$2"; shift 2; else shift; fi\ndone\nif [ "$${MOCK_CAPTURE_RC:-0}" -eq 0 ] && [ -n "$$out" ]; then\n  printf "PNG" > "$$out"\nfi\nexit "$${MOCK_EXIT_RC:-0}"\n' > "$$tmp/spectacle"
	printf '#!/bin/sh\nprintf "%%s\\n" "$$1" > "$$MOCK_OPEN_LOG"\n' > "$$tmp/xdg-open"
	chmod +x "$$tmp/spectacle" "$$tmp/xdg-open"

	### Default --show (no config file) -> falls back to Gemini
	show_default=$$(./$(TARGET) --show)
	if [ "$$show_default" != "https://gemini.google.com/app" ]; then
		echo "FAIL: expected default URL, got '$$show_default'"
		exit 1
	fi

	### --use full URL -> updates config and opens that URL
	./$(TARGET) --use https://chatgpt.com/ >/dev/null
	show_chatgpt=$$(./$(TARGET) --show)
	if [ "$$show_chatgpt" != "https://chatgpt.com/" ]; then
		echo "FAIL: expected ChatGPT URL, got '$$show_chatgpt'"
		exit 1
	fi
	MOCK_CAPTURE_RC=0 MOCK_OPEN_LOG="$$tmp/open1.log" PATH="$$tmp:$$PATH" ./$(TARGET)
	if [ "$$(cat "$$tmp/open1.log")" != "https://chatgpt.com/" ]; then
		echo "FAIL: xdg-open did not receive configured ChatGPT URL"
		exit 1
	fi

	### --use another URL -> overwrites config
	./$(TARGET) --use https://perplexity.ai >/dev/null
	show_custom=$$(./$(TARGET) --show)
	if [ "$$show_custom" != "https://perplexity.ai" ]; then
		echo "FAIL: expected custom URL, got '$$show_custom'"
		exit 1
	fi

	### Invalid --use and unknown flags -> exit non-zero without changing config
	if ./$(TARGET) --use not-a-url 2>/dev/null; then
		echo "FAIL: invalid --use argument should fail"
		exit 1
	fi
	if ./$(TARGET) --bogus 2>/dev/null; then
		echo "FAIL: unknown flag should fail"
		exit 1
	fi
	if [ "$$(./$(TARGET) --show)" != "https://perplexity.ai" ]; then
		echo "FAIL: config was modified by invalid invocation"
		exit 1
	fi

	### Capture cancelled (Esc) -> does not open browser
	MOCK_CAPTURE_RC=1 MOCK_OPEN_LOG="$$tmp/open2.log" PATH="$$tmp:$$PATH" ./$(TARGET)
	if [ -e "$$tmp/open2.log" ]; then
		echo "FAIL: xdg-open was called after cancelled capture"
		exit 1
	fi

	echo "PASS: all v1.0.0 tests"

install: $(TARGET)
	install -Dm755 $(TARGET) $(PREFIX)/$(TARGET)

uninstall:
	rm -f $(PREFIX)/$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test install uninstall clean
