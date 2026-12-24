SHELL := /bin/bash
.SHELLFLAGS := -o pipefail -c
ifeq ($(filter -j%,$(MAKEFLAGS)),)
NPROCS := $(shell nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)
MAKEFLAGS += -j$(NPROCS)
endif
CFLAGS ?= -O2 -std=c11 -Wall -Wextra -pedantic
FFMPEG ?= ffmpeg
THEME ?= default
THEMES := $(notdir $(patsubst %/,%,$(dir $(wildcard themes/*/theme.h))))
ifeq ($(filter $(THEME),$(THEMES)),)
$(error Unknown theme. Choose $(THEMES))
endif
BIN := build/$(THEME)
OBJ := build/obj
CORE_SRCS := aquarium canvas world actors stories reef
EXPORT_CORE_OBJS := $(addprefix $(OBJ)/export/,$(addsuffix .o,$(CORE_SRCS)))
LIVE_CORE_OBJS := $(addprefix $(OBJ)/live/,$(addsuffix .o,$(CORE_SRCS)))
SPLIT_FLAGS := -DAQUARIUM_SPLIT -MMD -MP
VIDEO := output/$(THEME).mp4
INPUT := -hide_banner -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size 480x270 -framerate 30 -i -
SCALE := -vf scale=1920:1080:flags=neighbor

.PHONY: all preview still clean
.DELETE_ON_ERROR:
.SECONDARY:
.SUFFIXES:
all: $(BIN)

$(OBJ)/export/%.o: src/%.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -c $< -o $@

$(addprefix $(OBJ)/export/theme-,$(addsuffix .o,$(THEMES))): $(OBJ)/export/theme-%.o: src/theme.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -Ithemes/$* -c $< -o $@

$(BIN): $(EXPORT_CORE_OBJS) $(OBJ)/export/export.o $(OBJ)/export/theme-$(THEME).o
	@mkdir -p build
	$(CC) $(CFLAGS) $^ -o $@ -lm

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
TEST_BINS := $(addprefix build/test-,$(THEMES))

$(addprefix $(OBJ)/export/test-,$(addsuffix .o,$(THEMES))): $(OBJ)/export/test-%.o: tests/scene.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -UNDEBUG -DSCENE_TEST $(if $(filter christmas,$*),-DCHECK_PARCEL) -c $< -o $@

$(TEST_BINS): build/test-%: $(EXPORT_CORE_OBJS) $(OBJ)/export/theme-%.o $(OBJ)/export/test-%.o
	@mkdir -p build
	$(CC) $(CFLAGS) $^ -o $@ -lm

test: $(TEST_BINS)
	@set -e; for theme in $(THEMES); do \
		echo "Testing $$theme"; \
		SHARK_SEED=1157354372 build/test-$$theme; \
	done

.PHONY: live live-build live-test
CREATURES ?=
export STORY
LIVE_ARGS := $(if $(CREATURES),--creatures $(CREATURES))
live-build: $(BIN)-live

$(OBJ)/live/live.o: src/live.c Makefile
	@mkdir -p $(dir $@)
	@pkg-config --exists sdl3 || { echo "Install SDL3 and pkg-config to build live mode"; exit 1; }
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -DLIVE $$(pkg-config --cflags sdl3) -c $< -o $@

$(OBJ)/live/%.o: src/%.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -DLIVE -c $< -o $@

$(addprefix $(OBJ)/live/theme-,$(addsuffix .o,$(THEMES))): $(OBJ)/live/theme-%.o: src/theme.c Makefile
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -DLIVE -Ithemes/$* -c $< -o $@

$(BIN)-live: $(LIVE_CORE_OBJS) $(OBJ)/live/live.o $(OBJ)/live/live_main.o $(OBJ)/live/theme-$(THEME).o
	@mkdir -p build
	@pkg-config --exists sdl3 || { echo "Install SDL3 and pkg-config to build live mode"; exit 1; }
	$(CC) $(CFLAGS) $^ -o $@ $$(pkg-config --libs sdl3) -lm

live: live-build
	$(BIN)-live $(LIVE_ARGS)

$(OBJ)/live/test-live.o: tests/live.c Makefile
	@mkdir -p $(dir $@)
	@pkg-config --exists sdl3 || { echo "Install SDL3 and pkg-config to build live mode"; exit 1; }
	$(CC) $(CFLAGS) $(SPLIT_FLAGS) -DLIVE -UNDEBUG $$(pkg-config --cflags sdl3) -c $< -o $@

$(BIN)-test-live: $(LIVE_CORE_OBJS) $(OBJ)/live/live.o $(OBJ)/live/theme-$(THEME).o $(OBJ)/live/test-live.o
	@mkdir -p build
	@pkg-config --exists sdl3 || { echo "Install SDL3 and pkg-config to build live mode"; exit 1; }
	$(CC) $(CFLAGS) $^ -o $@ $$(pkg-config --libs sdl3) -lm

live-test: live-build $(BIN)-test-live
	SDL_VIDEODRIVER=dummy $(BIN)-live --smoke-test
	SDL_VIDEODRIVER=dummy $(BIN)-live --screensaver --smoke-test
	SDL_VIDEODRIVER=dummy $(BIN)-live --smoke-test --creatures +6
	SDL_VIDEODRIVER=dummy $(BIN)-live --smoke-test --creatures -4
	SDL_VIDEODRIVER=dummy $(BIN)-live --smoke-test --creatures=12
	$(BIN)-test-live

.PHONY: screensaver
screensaver: live-build
	$(BIN)-live --screensaver $(LIVE_ARGS)

.PHONY: install-screensaver remove-screensaver help
install-screensaver: live-build
	bash scripts/omarchy-saver $(BIN)-live

remove-screensaver:
	bash scripts/omarchy-saver remove

help:
	@printf '%s\n' \
		'Aquarium targets:' \
		'  make                      Build the 1080p frame renderer (build/<theme>)' \
		'  make live                 Build and run fullscreen live app (F/F11 fullscreen, Esc exits)' \
		'                            Keys: Space pinch of food, D dinner for everyone, S shark, B school' \
		'  make live-build           Build the SDL3 live binary only (build/<theme>-live)' \
		'  make screensaver          Build and run in screensaver mode (exit on input/focus loss)' \
		'  make install-screensaver  Install selected theme as the Omarchy idle screensaver' \
		'  make remove-screensaver   Restore the stock Omarchy screensaver' \
		'  make preview              Export 30-second 1080p MP4 to output/<theme>.mp4' \
		'  make still                Export a 1080p PNG still to output/<theme>.png' \
		'  make test                 Run in-memory renderer tests for all themes' \
		'  make live-test            Run headless SDL smoke tests and live simulation tests' \
		'  make clean                Remove compiled binaries in build/' \
		'  make help                 Show this help message' \
		'' \
		'Options:' \
		'  THEME=<name>              Select theme (default: default; available: $(THEMES))' \
		'  CREATURES=<N|+N|-N>       Set live creature count, or bump/subtract from screen default' \
		'  FRAME=<0-899>             Frame number for make still (default: 450)' \
		'  STORY=<name>              Open with one story: picture shark juggler feast hook diver' \
		'                            whale lost race concert parade builders hoops glass lanterns waltz' \
		'  SCENE_SEED=<seed>         Repeat scenery in live mode or exports (printed at startup)' \
		'  SHARK_SEED=<seed>         Reproducible shark timing for default theme' \
		'' \
		'Examples:' \
		'  make live                                 Run normal (default) tank fullscreen' \
		'  make live THEME=christmas                 Run Christmas tank fullscreen' \
		'  make live CREATURES=+6                    Add 6 creatures above display default' \
		'  make live THEME=christmas CREATURES=-4    Christmas tank with 4 fewer creatures' \
		'  make live STORY=concert                   Start with the concert' \
		'  make install-screensaver THEME=christmas  Install Christmas screensaver' \
		'  make preview THEME=christmas              Export output/christmas.mp4' \
		'  make still THEME=christmas FRAME=450      Export frame 450 to output/christmas.png'

$(OBJ)/export/%.d $(OBJ)/live/%.d: ;
-include $(wildcard $(OBJ)/export/*.d $(OBJ)/live/*.d)
