SHELL := /bin/bash
.SHELLFLAGS := -o pipefail -c
CFLAGS ?= -O3 -std=c11 -Wall -Wextra -pedantic
FFMPEG ?= ffmpeg
THEME ?= default
THEMES := $(notdir $(patsubst %/,%,$(dir $(wildcard themes/*/theme.h))))
ifeq ($(filter $(THEME),$(THEMES)),)
$(error Unknown theme. Choose $(THEMES))
endif
BIN := build/$(THEME)
HEADERS := $(wildcard src/*.h themes/$(THEME)/*.h)
VIDEO := output/$(THEME).mp4
INPUT := -hide_banner -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 480x270 -framerate 30 -i -
SCALE := -vf scale=1920:1080:flags=neighbor

.PHONY: all preview still clean
.DELETE_ON_ERROR:
all: $(BIN)

$(BIN): src/aquarium.c $(HEADERS) Makefile
	@mkdir -p build
	$(CC) $(CFLAGS) -Ithemes/$(THEME) $< -o $@ -lm

preview: $(BIN)
	@mkdir -p output
	$(BIN) | "$(FFMPEG)" $(INPUT) $(SCALE) -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -movflags +faststart output/$(THEME).part.mp4
	mv output/$(THEME).part.mp4 $(VIDEO)

FRAME ?= 450
still: $(BIN)
	@mkdir -p output
	$(BIN) $(FRAME) | "$(FFMPEG)" $(INPUT) $(SCALE) -frames:v 1 output/$(THEME).png

clean:
	rm -rf build

.PHONY: test
test:
	@mkdir -p build
	@set -e; for theme in $(THEMES); do \
		echo "Testing $$theme"; flags=""; \
		if [ "$$theme" = christmas ]; then flags=-DCHECK_PIERS; fi; \
		$(CC) $(CFLAGS) -UNDEBUG -DSCENE_TEST $$flags -Ithemes/$$theme tests/scene.c -o build/test-$$theme -lm; \
		SHARK_SEED=1157354372 build/test-$$theme; \
	done

.PHONY: live live-build live-test
live-build: $(BIN)-live

$(BIN)-live: src/aquarium.c $(HEADERS) Makefile
	@mkdir -p build
	@pkg-config --exists sdl3 || { echo "Install SDL3 and pkg-config to build live mode"; exit 1; }
	$(CC) $(CFLAGS) -DLIVE -Ithemes/$(THEME) $$(pkg-config --cflags sdl3) $< -o $@ $$(pkg-config --libs sdl3) -lm

live: live-build
	$(BIN)-live

live-test: live-build
	SDL_VIDEODRIVER=dummy $(BIN)-live --smoke-test
	SDL_VIDEODRIVER=dummy $(BIN)-live --screensaver --smoke-test
	$(CC) $(CFLAGS) -DLIVE -Ithemes/$(THEME) $$(pkg-config --cflags sdl3) tests/live.c -o $(BIN)-test-live $$(pkg-config --libs sdl3) -lm
	$(BIN)-test-live

.PHONY: screensaver
screensaver: live-build
	$(BIN)-live --screensaver

.PHONY: install-screensaver remove-screensaver
install-screensaver: live-build
	bash scripts/omarchy-saver $(BIN)-live

remove-screensaver:
	bash scripts/omarchy-saver remove
