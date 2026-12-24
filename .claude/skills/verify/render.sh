#!/bin/bash
# Usage: render.sh OUT_DIR [BASE_REF]   (env: THEMES, SIZES, CREATURES)
# Renders every theme's export and live tank to PNG sheets without a window.
# With BASE_REF, renders that commit too and reports what changed.
set -euo pipefail
here=$(cd "$(dirname "$0")" && pwd)
root=$(git -C "$PWD" rev-parse --show-toplevel)
mkdir -p "$1"
out=$(cd "$1" && pwd)
base=${2:-}
sizes=${SIZES:-640x360 752x423 860x360 1280x360 360x640}
export SHARK_SEED=1157354372 # shark crosses at frames 108-555

raw() { ffmpeg -hide_banner -loglevel error -y -f rawvideo -pixel_format rgb24 -video_size "$1" -framerate 30 -i - "${@:2}"; }

render() { # SOURCE_ROOT DEST
    mkdir -p "$2"
    for theme in ${THEMES:-$(cd "$1/themes" && ls -d */ | tr -d /)}; do
        flags="-O3 -std=c11 -Wall -Wextra -pedantic -I$1/themes/$theme"
        cc $flags "$1/src/aquarium.c" -o "$2/$theme" -lm
        "$2/$theme" 2>/dev/null | raw 480x270 \
            -vf "select='not(mod(n,75))',tile=3x4" -fps_mode vfr -frames:v 1 "$2/$theme-export.png" \
            -f framemd5 "$2/$theme.md5"
        cc $flags -DLIVE -I"$1" $(pkg-config --cflags sdl3) "$here/live.c" -o "$2/$theme-live" $(pkg-config --libs sdl3) -lm
        for size in $sizes; do
            "$2/$theme-live" ${size/x/ } ${CREATURES:-} 2>/dev/null |
                raw "$size" -vf tile=2x2 -frames:v 1 "$2/$theme-live-$size.png"
        done
    done
}

render "$root" "$out/new"
[ -n "$base" ] || { ls "$out"/new/*.png; exit; }

rm -rf "$out/src-base" "$out/diff"
mkdir -p "$out/src-base" "$out/diff"
git -C "$root" archive "$base" | tar -x -C "$out/src-base"
render "$out/src-base" "$out/base"
for new in "$out"/new/*.png; do
    name=$(basename "$new")
    [ -f "$out/base/$name" ] || { echo "ADDED    $name"; continue; }
    if [ "$(ffmpeg -loglevel error -i "$new" -f md5 -)" = "$(ffmpeg -loglevel error -i "$out/base/$name" -f md5 -)" ]; then
        echo "same     $name"
    else
        ffmpeg -loglevel error -y -i "$out/base/$name" -i "$new" \
            -filter_complex "blend=all_mode=difference,format=gray,geq=lum='if(gt(lum(X,Y),2),255,0)'" "$out/diff/$name"
        echo "CHANGED  $name"
    fi
done
for new in "$out"/new/*.md5; do
    name=$(basename "$new" .md5)
    [ -f "$out/base/$name.md5" ] || continue
    changed=$(diff "$out/base/$name.md5" "$new" | grep -c '^>' || true)
    echo "$name export: $changed of 900 frames differ from $base"
done
