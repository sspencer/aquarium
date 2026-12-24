---
name: verify
description: Use when a change to this aquarium repo needs checking before it is called done or committed - renderer, theme, sprite, creature, live display, screensaver, CLI option, Makefile or installer script changes, or refactors meant to change no pixels.
---

# Verify the aquarium

`make test` and `make live-test` only assert "no crash, finite coordinates". They pass with a lantern
hanging off no chain. **A visual change is verified when you have looked at the rendered pixels.**

Run everything from the repo root. `OUT` is a new directory in your scratchpad.

## 1. Tests (about 15 s)

```sh
make test && make live-test && make live-test THEME=christmas
```

Any compiler warning is a failure: the tree builds clean under `-Wall -Wextra -pedantic`.

## 2. Render and compare (about 20 s)

```sh
bash .claude/skills/verify/render.sh OUT HEAD    # HEAD = compare with the last commit
```

Uncommitted work: compare with `HEAD`. Already committed: compare with the commit before the work.
The base must be 236ea89 or later. Omit it to render only the working tree.

No window opens and `output/` is untouched. Seeds are fixed, so any difference comes from the code.

| Output | Contents |
|---|---|
| `OUT/new`, `OUT/base` `<theme>-export.png` | Video export, frames 0, 75, ... 825, left to right, 3 per row |
| `OUT/new`, `OUT/base` `<theme>-live-WxH.png` | Live tank at ticks 300, 1000, 1700, 2400, 2 per row |
| `OUT/diff/<same name>` | White where pixels changed. Only exists for changed sheets |
| stdout | `same` / `CHANGED` per sheet, and how many of the 900 export frames differ |

Narrow or extend it with environment variables:
`THEMES=default SIZES="960x270 1920x480" CREATURES=+8 bash .claude/skills/verify/render.sh OUT HEAD`

`SIZES` are canvas sizes, not display resolutions. Displays map to them by an integer scale: 1920x1080 is
640x360, 6016x3384 is 752x423, 3440x1440 is 860x360, 3840x1080 is 1280x360, 1080x1920 is 360x640
(`canvas_size` in `src/live.h`).

The sheets use the fixed layout. Real runs roll random scenery, so for any change to `scene.h`, `relics.h`,
`plants.h`, `quiet.h` or a theme, also render several rolled tanks: prefix the command with `SCENE_SEED=N`.

Layout branches on canvas width: `grep -rnE '\b[Ww] (<|>=?) [0-9]{3}' src themes` lists the thresholds. If
the change touches such a branch, add a size on each side of it to `SIZES`.

## 3. Read the result

1. Compare the `CHANGED` list with what the change should affect. A shared `src/` edit can reach both
   themes; a theme edit must leave the other theme `same`. A refactor must be `same` everywhere with 0
   frames differing. An intended change that shows `same` everywhere did not take effect.
   Exports are always 480x270, so a change for wide or narrow canvases only shows in the live sheets.
2. Open the `new` and `diff` image of each changed sheet with the Read tool, and `base` when unsure.
3. At each white area in `diff`, check `new`: is the thing drawn, attached to what holds it, in front of
   and behind the right things, and is nothing left over from the old version?
4. `diff` cannot show something that should have moved and did not. Grep for other code drawing the same
   object or using the same threshold (a lantern is in `theme.h`, its chain in `tank.h`) and find it in `new`.
5. A change to `pick()` calls or creature counts shifts the random sequence, so everything moves and
   `diff` is mostly white. Judge `new` by eye instead.

For one export frame at full size (N is 0-899):

```sh
SHARK_SEED=1157354372 OUT/new/default N | ffmpeg -loglevel error -y -f rawvideo -pixel_format rgb24 \
  -video_size 480x270 -i - -vf scale=1920:-1:flags=neighbor -frames:v 1 OUT/frame.png
```

## Other surfaces

| Changed | Check |
|---|---|
| Live CLI options | `make live-build`, then `SDL_VIDEODRIVER=dummy build/default-live --smoke-test <args>`; bad arguments must print usage and exit 2 |
| Video export | `make preview` in a scratch clone, then `ffprobe`: h264, 1920x1080, 30 fps, 900 frames |
| `scripts/omarchy-saver` | Run it with `HOME` set to a scratch directory holding a `.bash_profile`. `remove` needs GNU sed, so it fails on macOS |
| Fullscreen, F/F11, input dismissal, real monitors | Not covered here. Tell the user what to try with `make live` |

## Leave alone unless the user asks

- `make live` and `make screensaver` take over the user's screen.
- `make install-screensaver` and `remove-screensaver` edit the user's real `~/.bash_profile`.
- `make preview` and `make still` overwrite the user's exports in `output/`.

## Report

State PASS or FAIL, what you saw in which image, and what you did not check.
