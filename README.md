# Micca Aquarium

A C11 pixel-art aquarium for a landscape display. The renderer runs on a
computer. Copy the resulting MP4 to a USB drive for the Micca and select
repeat-one playback.

## Build and test

Install a C11 compiler, Make and Bash. Video and still exports also need
FFmpeg with libx264. On a Mac with Command Line Tools and Homebrew, use
`brew install ffmpeg`.

```sh
make                         # Build the default renderer only
make THEME=christmas         # Build the Christmas renderer only
make test                    # Check both tanks in memory
make clean                   # Remove compiled binaries
```

## Export a preview

```sh
make preview                  # output/default.mp4
make preview THEME=christmas  # output/christmas.mp4
make still THEME=christmas FRAME=450
```

A preview is a silent 30-second H.264 MP4 at 1920×1080, 30 fps, YUV 4:2:0.
FFmpeg scales the 480×270 artwork by four with nearest-neighbor sampling.
Stills accept frame numbers 0–899 and write a PNG named for the theme.
Each export replaces that theme's previous output of the same type.
The current planner covers one 900-frame cycle.

## Themes

- **default** brings back the Sunken Vault, with lanterns, coral, a treasure
  chest and a shark behind the arches. Set `SHARK_SEED=1157354372` before
  running Make to reproduce the same visit.
- **christmas** includes the peppermint pillars, gift-opening crab and
  nine-fish sleigh team with a glowing red nose.

The shared renderer, swimming paths, separation, depth sorting and plants
live in `src/`. Make selects a theme at compile time and builds a separate
binary for each. To start another holiday, copy a theme directory under
`themes/`, give it a short name without spaces and use that name as
`THEME`. Keep the hooks in `theme.h`. Change the sprite grids and palettes
in `fish.h`, the environment in `tank.h` and the theme's decorations.
Run `make test` to include the new tank in the checks.

Build products and exports stay local in `build/` and `output/`.
