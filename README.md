# Aquarium

A pixel-art aquarium written in C11. Run it fullscreen, use it as an Omarchy
screensaver, or export a 1080p video for a Micca media player.

```sh
git clone https://github.com/sspencer/aquarium.git
cd aquarium
```

![Christmas aquarium: crabs finish a waving snowman beside a snowy village while linked seahorses dance](docs/christmas.png)

![Sunken city aquarium: an octopus juggles pearls for an audience of fish](docs/default.png)

## What happens in there

Every few seconds the tank stages one of sixteen short stories. They're dealt
like cards, so nothing repeats until the deck has played. The resident fish
join in, and between stories they play tag, chat, form conga
lines, dance and nap. Now and then several of them gather into a mixed school and
swim the tank together, each one following its neighbors (the boids algorithm).

| `STORY=` | What you'll see |
| --- | --- |
| `waltz` | Two seahorses, tails braided together, cross the tank, kiss and lead home a chain of babies. This one comes around often. |
| `shark` | A shark bothers a small school, so the school becomes a much bigger fish |
| `picture` | Dozens of tiny fish draw a heart, a smiley or a fish (a tree, snowflake or gift at Christmas) |
| `juggler` | An octopus keeps adding things to juggle, then leaves in a cloud of ink |
| `feast` | Fish race for falling food, and one of them overdoes it |
| `hook` | A fish returns the angler's hook with something better on it |
| `diver` | A diver takes a group photo (scuba Santa parachutes presents in) |
| `whale` | A mother whale and her calf sing past in the distance |
| `lost` | A lost little fish finds its parent, with help |
| `race` | The turtle and the overconfident fish |
| `concert` | Five fish sing Ode to Joy (Jingle Bells, with lyrics) |
| `parade` | A tiny submarine tows a banner |
| `builders` | Two crabs build a sandcastle (a snowman) |
| `hoops` | Dolphins jump bubble rings (penguins, wreaths) and crabs hold up scores |
| `glass` | Somebody swims up to look at you |
| `lanterns` | The lights go down and glowing jellies drift in from above |

The default tank overlooks a drowned city with a wrecked galleon and a fallen
sea god. The Christmas tank sits under the ice beside a gingerbread village,
with northern lights, falling snow, a toy train, stockings and a nutcracker.

To open with a particular story:

```sh
make live STORY=concert THEME=christmas
make preview STORY=shark
```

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

## Generate a video for the Micca

From the project directory, run one of the preview commands below. Make
builds the selected C renderer and pipes its frames directly to FFmpeg.
Copy the resulting MP4 from `output/` onto the USB drive. The exporter
currently supports 30 seconds only.

```sh
make preview                  # output/default.mp4
make preview THEME=christmas  # output/christmas.mp4
make still THEME=christmas FRAME=450
```

A preview is a silent 30-second H.264 MP4 at 1920×1080, 30 fps, YUV 4:2:0.
FFmpeg scales the 480×270 artwork by four with nearest-neighbor sampling.
Stills accept frame numbers 0–899 and write a PNG named for the theme.
Each export replaces that theme's previous output of the same type.
Each 900-frame cycle includes a feeding at a random time. To match a still
to a video, reuse the printed `SCENE_SEED` and, in the default tank,
`SHARK_SEED` for both commands.

## App and screensaver

Run these from a graphical terminal in the project directory with SDL3 and pkg-config installed.
Omit `THEME=christmas` for the default tank.

```sh
make live THEME=christmas         # Fullscreen app, F/F11 toggles fullscreen, Escape to exit
make live CREATURES=+6            # Add 6 creatures above the screen-size default
make live CREATURES=-4            # Subtract 4 creatures from the screen-size default
make live CREATURES=35            # Set an explicit creature count
make screensaver THEME=christmas  # Try the saver manually
```

Keys in the live app (in the screensaver, any key exits):

| Key | What it does |
| --- | --- |
| Space | Drops a pinch of three flakes for the nearest fish. Press again for more; holding it down counts once |
| D | Dinner time: feeds everyone, like a scheduled feeding |
| S | Calls the big foreground shark. Half the time a small school chases it out, otherwise it scares everyone away |
| B | Gathers the fish in view into one school for 40 seconds (the boids algorithm) |
| F or F11 | Toggles fullscreen |
| Escape | Exits |

S cuts a running story short, but lets the fish finish a meal first. Fish that
are acting in a story ignore food and the school. Space, D, S and B do
nothing while the shark is around.

The live app and screensaver adapt their pixel-art canvas and creature
population to fill the display's resolution and aspect ratio (including
ultrawide, wide-short, 16:10, and portrait screens) with crisp nearest-neighbor
scaling and no letterboxing, and re-adapt automatically if the window is resized
or moved to another monitor. Larger canvases get more fish, jellyfish and plants.

Each run and export gets a new layout. Look for ruined terraces behind
the vaults or a distant forest behind the Christmas reef. Fish swim on
both sides of the pillars, plants and foreground decorations. The colors,
spacing and heights change between runs. Wider tanks (620 pixels or more)
also have room for sunken relics. Resizing keeps the same scene seed.
To revisit a layout, use the `SCENE_SEED` printed at startup.

```sh
SCENE_SEED=1234 make live
```

Pass `--creatures +N`, `--creatures -N`, or `--creatures N` (or `-c`) directly
to the live binary to adjust the population.
Video and still exports remain fixed at 480×270 scaled to 1920×1080.

Both modes use the local clock to shift from pale dawn through turquoise
midday and amber dusk to moonlit blue. Stills and videos keep fixed lighting.
Live scenery runs at half the pace of the videos. The current reverses over
a minute, carrying jellyfish and particles with it. A whale, a manta ray or a
distant shoal drifts by far behind the tank every few minutes, and a colony of
garden eels sways in the sand until the big foreground shark sends it into hiding.
That shark first appears 3–6 minutes in, then every 6–12 minutes. Sometimes a small school
doubles back to chase it out. Other times the fish stay hidden until the
shark clears the screen.

Watch for glowing plankton behind fish tails, schools splitting around
a background shark, a pair of linked seahorses dancing above the plants, and
a hermit crab trading shells on the sand.

The first feeding usually starts 10–30 seconds into a live run. Watch the
fish race up to catch drifting flakes, then slow down as they digest and
gradually regain their cruising speed. After they regroup, the next drop
comes 50–120 seconds later. Feedings wait for foreground shark visits to end.

The app requests idle inhibition while running. This can delay automatic
locking, so quit before leaving the computer. The screensaver allows idle
locking and exits on a keypress, mouse motion, click, wheel, touch or
window focus loss. Mouse motion is ignored during the first 300 ms to
filter startup events. The screensaver itself does not lock the computer.

Both modes render at a target of 30 fps. Independent cruising speeds and
changing turn distances let fish circle back or leave the tank. When a
visitor clears the edge, a new species and palette can swim in. The
shark or sleigh pauses for a random interval between visits.
In the Christmas tank, the crab waits for the sleigh's parcel to land
before opening it. Scenery animations still cycle. Live simulation
does not restart at the end of the 30-second export timeline.

### Automatic startup on Omarchy

```sh
make install-screensaver THEME=christmas
make install-screensaver THEME=default  # Switch to Sunken Vault
make remove-screensaver                 # Restore the Omarchy saver
```

Omarchy Shell controls the idle and lock timers. Installation copies the selected binary to
`~/.local/lib/aquarium/screensaver` and adds a marked block to
`~/.bash_profile` for Omarchy Shell's idle launch command only. The first
install backs up the profile in `~/.local/lib/aquarium/bash_profile.original`.
The integration relies on Omarchy using its current Bash login command.
It respects the screensaver-off toggle and leaves the manual Omarchy
launcher, lock service and timers alone. Reinstall after changing the code.

### Build and sync

The Omarchy packages are `gcc make pkgconf sdl3`. Use `make live-build`
to compile only or `make live-test` to check both SDL modes headlessly
and simulate 20 minutes of fish changes. Add the theme argument as above.

### Working across machines

Run `git pull --ff-only` before editing. After testing, review your changes,
stage the files you want to share, then commit and push.

```sh
git status
git add -p
git commit -m "Describe the change"
git push
```

Use `git add <path>` for new files. On the other machine, run
`git pull --ff-only` and rebuild. Run `make install-screensaver THEME=christmas`
again to update the installed Christmas screensaver.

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
