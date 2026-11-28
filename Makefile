CC      := gcc
CFLAGS  := -Wall -Wextra -Werror -O2 -std=c11
TARGET  := lasso-vision
PREFIX  ?= $(HOME)/.local/bin

all: $(TARGET)

$(TARGET): src/main.c
	$(CC) $(CFLAGS) -o $@ $<

test: $(TARGET)
	@set -e; \
	ver=$$(./$(TARGET) --version); \
	if [ "$$ver" != "lasso-vision v0.2.0" ]; then \
		echo "FAIL: expected 'lasso-vision v0.2.0', got '$$ver'"; \
		exit 1; \
	fi; \
	tmp=$$(mktemp -d); \
	trap 'rm -rf "$$tmp"' EXIT; \
	printf '#!/bin/sh\nexit "$${MOCK_CAPTURE_RC:-0}"\n' > "$$tmp/spectacle"; \
	printf '#!/bin/sh\nprintf "%%s\\n" "$$1" > "$$MOCK_OPEN_LOG"\n' > "$$tmp/xdg-open"; \
	chmod +x "$$tmp/spectacle" "$$tmp/xdg-open"; \
	MOCK_CAPTURE_RC=0 MOCK_OPEN_LOG="$$tmp/open1.log" PATH="$$tmp:$$PATH" ./$(TARGET); \
	if [ "$$(cat "$$tmp/open1.log")" != "https://gemini.google.com/app" ]; then \
		echo "FAIL: xdg-open did not receive default URL"; \
		exit 1; \
	fi; \
	MOCK_CAPTURE_RC=1 MOCK_OPEN_LOG="$$tmp/open2.log" PATH="$$tmp:$$PATH" ./$(TARGET); \
	if [ -e "$$tmp/open2.log" ]; then \
		echo "FAIL: xdg-open was called after cancelled capture"; \
		exit 1; \
	fi; \
	echo "PASS: all v0.2.0 tests"

install: $(TARGET)
	install -Dm755 $(TARGET) $(PREFIX)/$(TARGET)

uninstall:
	rm -f $(PREFIX)/$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all test install uninstall clean
